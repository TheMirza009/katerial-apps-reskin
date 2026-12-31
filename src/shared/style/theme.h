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
#include <cmath>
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

/// A colour in Oklab, where a new hue keeps the lightness that the eye sees, so text stays readable.
struct Oklab {
    float lightness, a, b;

    static Oklab from(const QColor &color) {
        const auto linear = [](float c) { return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f); };
        const float r = linear(color.redF()), g = linear(color.greenF()), b = linear(color.blueF());
        const float l = std::cbrt(0.4122214708f * r + 0.5363325363f * g + 0.0514459929f * b);
        const float m = std::cbrt(0.2119034982f * r + 0.6806995451f * g + 0.1073969566f * b);
        const float s = std::cbrt(0.0883024619f * r + 0.2817188376f * g + 0.6299787005f * b);
        return { 0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s, 1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s,
                 0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s };
    }

    QColor toColor() const {
        const auto cube = [](float x) { return x * x * x; };
        const float l = cube(lightness + 0.3963377774f * a + 0.2158037573f * b);
        const float m = cube(lightness - 0.1055613458f * a - 0.0638541728f * b);
        const float s = cube(lightness - 0.0894841775f * a - 1.2914855480f * b);
        const auto screen = [](float c) { return qBound(0.0f, c <= 0.0031308f ? 12.92f * c : 1.055f * std::pow(c, 1 / 2.4f) - 0.055f, 1.0f); };
        return QColor::fromRgbF(screen(4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s),
                                screen(-1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s),
                                screen(-0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s));
    }

    float strength() const { return std::hypot(a, b); }
    float hue() const { return std::atan2(b, a); }
};

/// The same palette around another main colour. Errors stay red.
inline QHash<QString, QColor> tinted(QHash<QString, QColor> palette, const QColor &main) {
    if (!main.isValid()) return palette;
    const Oklab from = Oklab::from(palette.value("primary")), to = Oklab::from(main);
    const float turn = to.hue() - from.hue(), strength = std::min(1.0f, to.strength() / from.strength());
    for (auto it = palette.begin(); it != palette.end(); ++it) {
        if (it.key().contains("error")) continue;
        const Oklab old = Oklab::from(it.value());
        it.value() = Oklab { old.lightness, strength * (old.a * std::cos(turn) - old.b * std::sin(turn)),
                             strength * (old.a * std::sin(turn) + old.b * std::cos(turn)) }.toColor();
    }
    return palette;
}

/// The colours in use, as chosen on the Material Reskin page. By default the shell's wallpaper colours come
/// first. Without them it is dark.json or light.json in KATERIAL_PALETTES, whichever fits the system.
/// Follows changes while the app is open.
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
        connect(&watcher, &QFileSystemWatcher::directoryChanged, this, [this] { if (watch()) reload.start(); });
        watcher.addPath(configFolder); // for settings files that do not exist yet
        connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, &reload, qOverload<>(&QTimer::start));
        connect(qApp, &QCoreApplication::aboutToQuit, this, [this] { scheme.reset(); }); // kcmshell6 never deletes us, so the file would stay
        QDBusConnection::sessionBus().connect(portal, portalPath, portalSettings, "SettingChanged", &reload, SLOT(start()));
        watch();
    }

    const QHash<QString, QColor> &roles() const { return current; }

    QColor operator()(const char *role) const {
        return current.value(QString::fromLatin1(role));
    }

    /// Gives KDE's own drawing code the same colours, then styles the widgets.
    void apply() {
        applyColours();
        if (!isBasic) applySheet();
    }

    /// The skin does this before the app makes any text: links in it keep the colour that they get then. Always
    /// both, because Kirigami reads the scheme when the palette changes.
    void applyColours() {
        writeScheme();
        qApp->setPalette(palette());
    }

    void applySheet() {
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
        const KConfig file(settingsFile, KConfig::SimpleConfig);
        const KConfigGroup settings = file.group("Colours");
        const QString mode = settings.readEntry("Mode", "system");
        const bool fromWallpaper = settings.readEntry("Source", "wallpaper") == "wallpaper";
        QColor mainColour = fromWallpaper ? QColor() : QColor(settings.readEntry("MainColour"));

        auto next = fromWallpaper ? read(path) : QHash<QString, QColor>();
        if (next.isEmpty() && fromShell && fromWallpaper) return; // it is being written: keep the last good colours
        fromShell = !next.isEmpty();
        const bool dark = mode == "dark" || (mode == "system" && (fromShell ? isDark(next.value("background")) : systemIsDark()));
        if (fromShell && dark != isDark(next.value("background"))) { // the shell only makes one of the two
            mainColour = next.value("primary");
            next.clear();
        } else if (!fromShell && fromWallpaper) {
            next = read(palettes + (dark ? "dark.json" : "light.json"));
        }
        current = tinted(read(builtIn + (dark ? "dark.json" : "light.json")), mainColour); // also for colours that are missing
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

    /// True when there was a file to add: a new one, or one that was replaced and so dropped out.
    bool watch() {
        bool added = false;
        for (const QString &file : { path, configFolder + "/kdeglobals", configFolder + '/' + settingsFile })
            if (QFile::exists(file) && watcher.addPath(file)) added = true;
        return added;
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
                         role("outline_variant"), role("on_surface"), role("on_surface"), role(view.constData()), role(window));
        palette.setColor(QPalette::AlternateBase, role(ownView ? view.constData() : "surface_container_low"));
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
        const QString text = "[General]\nName=Material Reskin\n\n"
            + set("Window", window, "surface_container_low", "on_surface", "on_surface_variant")
            + set("View", view.constData(), ownView ? view.constData() : "surface_container_low", "on_surface", "on_surface_variant")
            + set("Header", window, window, "on_surface", "on_surface_variant")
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

    // An app whose lists have their own colour names its role in KATERIAL_VIEW in its run.sh. They are not striped then.
    const bool ownView = qEnvironmentVariableIsSet("KATERIAL_VIEW");
    const QByteArray view = qEnvironmentVariable("KATERIAL_VIEW", "background").toLatin1();

    // The basic look has no cards, so there bars and sidebars stand out from the contents, as in KDE.
    const bool isBasic = qEnvironmentVariable("QT_STYLE_OVERRIDE") == "KaterialBasic";
    const char *const window = isBasic ? "surface_container" : "background";

    static constexpr auto settingsFile = "katerialreskinrc";
    const QString configFolder = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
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

/// Tells launch.sh that the app has started: it did not crash before this.
inline void watchStart(QObject *style) {
    static constexpr int startTime = 5000; // ms after which an app has survived its start
    const auto started = [file = qEnvironmentVariable("KATERIAL_STARTING")] { QFile::remove(file); };
    QTimer::singleShot(startTime, style, started);
    QObject::connect(qApp, &QCoreApplication::aboutToQuit, style, started);
}
