// SPDX-License-Identifier: GPL-3.0-or-later
// The wallpaper colours, shared by the Widgets style and the Qt Quick controls.
#pragma once
#include <KConfig>
#include <KConfigGroup>
#include <QApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>
#include <QFile>
#include <QFontInfo>
#include <QFileSystemWatcher>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPalette>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QStyleHints>
#include <QTemporaryFile>
#include <QTimer>
#include <memory>
#include <utility>

/// KDE's animation speed: 1 is normal, 0 is off.
inline qreal animationFactor() {
    static const qreal factor = KConfig("kdeglobals").group("KDE").readEntry("AnimationDurationFactor", 1.0);
    return factor;
}

inline QColor mix(const QColor &a, const QColor &b, qreal amountOfB) {
    const qreal t = qBound(0.0, amountOfB, 1.0);
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * t, a.greenF() + (b.greenF() - a.greenF()) * t,
                            a.blueF() + (b.blueF() - a.blueF()) * t, a.alphaF() + (b.alphaF() - a.alphaF()) * t);
}


/// The colours in use. The shell's wallpaper colours come first. Without them it is dark.json or light.json
/// in KATERIAL_PALETTES, whichever fits the system. Follows changes while the app is open.
class Theme : public QObject {
    Q_OBJECT
public:
    Theme() : QObject(qApp), path(qEnvironmentVariable("KATERIAL_COLORS")),
              palettes(qEnvironmentVariable("KATERIAL_PALETTES") + "/"), builtIn(qEnvironmentVariable("KATERIAL_SHARED") + "/palettes/"), sheets(qEnvironmentVariable("KATERIAL_QSS").split(':')) {
        load();
        reload.setSingleShot(true);
        reload.setInterval(100); // the generator may still be writing
        connect(&reload, &QTimer::timeout, this, &Theme::refresh);
        connect(&watcher, &QFileSystemWatcher::fileChanged, &reload, qOverload<>(&QTimer::start));
        connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, &reload, qOverload<>(&QTimer::start));
        QDBusConnection::sessionBus().connect(portal, portalPath, portalSettings, "SettingChanged", &reload, SLOT(start()));
        watch();
    }

    const QHash<QString, QColor> &roles() const { return current; }

    QColor operator()(const char *role) const {
        return current.value(QString::fromLatin1(role));
    }

    /// Gives KDE's own drawing code the same colours, then styles the widgets.
    void apply() {
        writeScheme();
        qApp->setPalette(palette());
        QString sheet;
        for (const QString &name : sheets) {
            QFile file(name);
            if (!file.open(QIODevice::ReadOnly)) qWarning("katerial: cannot read %s", qPrintable(name));
            else sheet += QString::fromUtf8(file.readAll());
        }
        for (auto it = current.begin(); it != current.end(); ++it) sheet.replace('@' + it.key() + '@', it.value().name());
        qApp->setStyleSheet(withUserSize(sheet));
    }

signals:
    void aboutToChange(); // the old colours are still on screen
    void changed();

private:
    static constexpr auto portal = "org.freedesktop.portal.Desktop", portalPath = "/org/freedesktop/portal/desktop",
                          portalSettings = "org.freedesktop.portal.Settings";
    static constexpr int portalTime = 500; // ms to wait for its answer

    /// Empty when the file is missing or half-written.
    static QHash<QString, QColor> read(const QString &path) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return {};
        const QJsonObject json = QJsonDocument::fromJson(file.readAll()).object();
        QHash<QString, QColor> found;
        for (auto it = json.begin(); it != json.end(); ++it)
            if (const QColor color(it.value().toString()); color.isValid()) found[it.key()] = color;
        return found.contains("primary") && found.contains("background") ? found : QHash<QString, QColor>();
    }

    void load() {
        auto next = read(path);
        if (next.isEmpty() && fromShell) return; // it is being written: keep the last good colours
        fromShell = !next.isEmpty();
        if (!fromShell) next = read(palettes + (systemIsDark() ? "dark.json" : "light.json"));
        const bool dark = next.isEmpty() ? systemIsDark() : isDark(next.value("background"));
        current = read(builtIn + (dark ? "dark.json" : "light.json")); // for colours that are missing
        current.insert(next);
    }

    static bool isDark(const QColor &background) { return background.lightnessF() < 0.5; }

    /// KDE's settings are read directly: Qt would report this skin's own colours, see writeScheme.
    /// Other desktops, such as GNOME, tell it through the desktop portal: 1 is dark, 2 is light.
    static bool systemIsDark() {
        const QColor window = KConfig("kdeglobals").group("Colors:Window").readEntry("BackgroundNormal", QColor());
        if (window.isValid()) return isDark(window);
        auto question = QDBusMessage::createMethodCall(portal, portalPath, portalSettings, "Read");
        question << "org.freedesktop.appearance" << "color-scheme";
        QVariant answer = QDBusConnection::sessionBus().call(question, QDBus::Block, portalTime).arguments().value(0);
        while (answer.canConvert<QDBusVariant>()) answer = answer.value<QDBusVariant>().variant();
        if (const uint scheme = answer.toUInt(); scheme == 1 || scheme == 2) return scheme == 1;
        return QGuiApplication::styleHints()->colorScheme() != Qt::ColorScheme::Light;
    }

    void watch() { // a replaced file drops out of the watcher
        for (const QString &file : { path, QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/kdeglobals" })
            if (QFile::exists(file)) watcher.addPath(file);
    }

    /// The stylesheets are written for a font size of 11 in KDE's settings.
    static QString withUserSize(const QString &sheet) {
        static const QRegularExpression size("((?:font-size|min-width|max-width): )(\\d+)px");
        const qreal scale = QFontInfo(QApplication::font()).pointSizeF() / 11;
        QString scaled;
        qsizetype end = 0;
        for (const auto &match : size.globalMatch(sheet)) {
            scaled += sheet.mid(end, match.capturedStart() - end) + match.captured(1) + QString::number(qRound(match.captured(2).toInt() * scale)) + "px";
            end = match.capturedEnd();
        }
        return scaled + sheet.mid(end);
    }

    void refresh() {
        watch();
        const auto old = current;
        load();
        if (old == current) return;
        const auto next = std::exchange(current, old);
        emit aboutToChange();
        current = next;
        apply();
        emit changed();
    }

    QPalette palette() const {
        const Theme &role = *this;
        QPalette palette(role("on_surface"), role("surface_container_highest"), role("surface_bright"), role("surface_dim"),
                         role("outline_variant"), role("on_surface"), role("on_surface"), role("background"), role("background"));
        palette.setColor(QPalette::AlternateBase, role("surface_container_low"));
        palette.setColor(QPalette::Highlight, role(highlight));
        palette.setColor(QPalette::HighlightedText, role("on_secondary_container"));
        palette.setColor(QPalette::Accent, role("primary"));
        palette.setColor(QPalette::Link, role("primary"));
        palette.setColor(QPalette::LinkVisited, role("tertiary"));
        palette.setColor(QPalette::PlaceholderText, role("on_surface_variant"));
        palette.setColor(QPalette::ToolTipBase, role("inverse_surface"));
        palette.setColor(QPalette::ToolTipText, role("inverse_on_surface"));
        for (const auto text : { QPalette::WindowText, QPalette::Text, QPalette::ButtonText })
            palette.setColor(QPalette::Disabled, text, role("outline"));
        return palette;
    }

    /// Kirigami and KDE widgets take their colours from a scheme file. Each change
    /// needs a new file name, because KDE caches schemes by path.
    void writeScheme() {
        const auto rgb = [this](const char *role) {
            const QColor c = (*this)(role);
            return QString("%1,%2,%3").arg(c.red()).arg(c.green()).arg(c.blue());
        };
        const auto set = [&rgb](const char *name, const char *background, const char *alternate, const char *text, const char *faint) {
            QString out = QString("[Colors:%1]\n").arg(name);
            const std::pair<const char *, const char *> entries[] {
                { "BackgroundNormal", background }, { "BackgroundAlternate", alternate }, { "DecorationFocus", "primary" },
                { "DecorationHover", "primary" }, { "ForegroundNormal", text }, { "ForegroundActive", "primary" },
                { "ForegroundInactive", faint }, { "ForegroundLink", "primary" }, { "ForegroundVisited", "tertiary" },
                { "ForegroundNegative", "error" }, { "ForegroundNeutral", "tertiary" }, { "ForegroundPositive", "primary" } };
            for (const auto &[key, role] : entries) out += QString("%1=%2\n").arg(key, rgb(role));
            return out + '\n';
        };
        auto next = std::make_unique<QTemporaryFile>(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) + "/katerial-XXXXXX.colors");
        if (!next->open()) return qWarning("katerial: cannot write the colour scheme");
        const QString text = "[General]\nName=Katerial Reskin\n\n"
            + set("Window", "background", "surface_container_low", "on_surface", "on_surface_variant")
            + set("View", "background", "surface_container_low", "on_surface", "on_surface_variant")
            + set("Header", "background", "background", "on_surface", "on_surface_variant")
            + set("Button", "surface_container_highest", "surface_container_high", "on_surface", "on_surface_variant")
            + set("Selection", highlight, highlight, "on_secondary_container", "on_secondary_container")
            + set("Tooltip", "inverse_surface", "inverse_surface", "inverse_on_surface", "inverse_on_surface")
            + set("Complementary", "surface_container", "surface_container_high", "on_surface", "on_surface_variant");
        next->write(text.toUtf8());
        next->flush();
        qApp->setProperty("KDE_COLOR_SCHEME_PATH", next->fileName());
        scheme = std::move(next);
    }

    // KDE also draws charts in the highlight colour, so an app with charts sets KATERIAL_HIGHLIGHT=primary in
    // its run.sh. Text keeps its colour: selected rows are painted by our controls, on secondary_container.
    const char *const highlight = qEnvironmentVariable("KATERIAL_HIGHLIGHT") == "primary" ? "primary" : "secondary_container";

    const QString path, palettes, builtIn;
    const QStringList sheets;
    bool fromShell = false;
    std::unique_ptr<QTemporaryFile> scheme;
    QHash<QString, QColor> current;
    QFileSystemWatcher watcher;
    QTimer reload;
};
/// The one palette of this process. It goes away with the app.
inline Theme *theme() {
    static Theme *shared = new Theme;
    return shared;
}
