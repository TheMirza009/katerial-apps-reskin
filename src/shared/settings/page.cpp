// SPDX-License-Identifier: GPL-3.0-or-later
// The Material Reskin page in System Settings, with the skin and in KDE's normal style. What it saves is
// read by style/theme.h, style/katerial.cpp, menu.sh and command.sh.
#include "settings.h"
#include <KConfigGroup>
#include <KPluginFactory>
#include <KQuickManagedConfigModule>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>
#include <QTimer>

class Page : public KQuickManagedConfigModule {
    Q_OBJECT
    Q_PROPERTY(Settings *settings MEMBER settings CONSTANT)
    Q_PROPERTY(QVariantList apps MEMBER apps CONSTANT)
    Q_PROPERTY(QVariantList basicApps READ basicApps CONSTANT)
    Q_PROPERTY(QString noWallpaper MEMBER noWallpaper CONSTANT)
    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(bool installed READ installed CONSTANT)
    Q_PROPERTY(bool commandsAreUsed READ commandsAreUsed CONSTANT)
public:
    Page(QObject *parent, const KPluginMetaData &data) : KQuickManagedConfigModule(parent, data), settings(new Settings(this)) {
        registerSettings(settings);
        setButtons(Apply | Default);

        // Tells normal.sh that a crash in the next moments is the page's.
        QFile opening(qEnvironmentVariable("KATERIAL_PAGE_OPENING"));
        if (opening.fileName().isEmpty()) return;
        opening.open(QFile::WriteOnly);
        QTimer::singleShot(3000, this, [name = opening.fileName()] { QFile::remove(name); });
    }

    void save() override {
        KQuickManagedConfigModule::save();
        // Which apps were left out on purpose: menu.sh gives others their skin when they are installed later.
        KConfigGroup choice(settings->sharedConfig(), "Default");
        QStringList off = choice.readEntry("Off", QStringList());
        for (const QVariant &app : apps) {
            const QString id = app.toMap()["id"].toString();
            off.removeAll(id);
            if (!settings->apps().contains(id)) off.append(id);
        }
        choice.writeEntry("Off", off);
        choice.sync();
        if (installed()) QProcess::execute("bash", { installedMenu });
    }

    /// The installed apps that have a skin: { id, name, icon }.
    QVariantList findApps() const {
        QVariantList found;
        const QDir skins(shared + "/../skins");
        for (const QString &id : skins.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
            const KConfig file(skins.filePath(id + "/app.desktop"), KConfig::SimpleConfig);
            const KConfigGroup entry = file.group("Desktop Entry");
            const QString command = entry.readEntry("Exec").section(' ', 0, 0), service = entry.readEntry("X-Katerial-DBus");
            const bool isInstalled = command.isEmpty() ? !service.isEmpty() && !QStandardPaths::locate(QStandardPaths::GenericDataLocation, "dbus-1/services/" + service + ".service").isEmpty()
                                                       : !QStandardPaths::findExecutable(command).isEmpty();
            if (!isInstalled) continue;
            found.append(QVariantMap { { "id", id }, { "name", entry.readEntry("Name") }, { "icon", entry.readEntry("Icon") } });
        }
        return found;
    }

    /// The installed apps that can get the basic look: { id, name }.
    QVariantList basicApps() const {
        QVariantList found;
        QFile list(shared + "/basic.txt");
        if (!list.open(QFile::ReadOnly)) return found;
        for (const QString &line : QString::fromUtf8(list.readAll()).split('\n')) {
            const QStringList words = line.split(' ', Qt::SkipEmptyParts); // command, menu entry
            if (words.size() != 2 || QStandardPaths::findExecutable(words[0]).isEmpty()) continue;
            const KConfig file(QStandardPaths::locate(QStandardPaths::ApplicationsLocation, words[1] + ".desktop"), KConfig::SimpleConfig);
            found.append(QVariantMap { { "id", words[0] }, { "name", file.group("Desktop Entry").readEntry("Name", words[0]) } });
        }
        return found;
    }

    /// The version of this skin, from the one file that has it.
    QString version() const {
        QFile file(shared + "/version.txt");
        return file.open(QFile::ReadOnly) ? QString::fromUtf8(file.readAll()).trimmed() : QString();
    }

    /// Only install.sh makes the apps open with the skin by default, not a skin that is tried out from its folder.
    bool installed() const { return QFile::exists(installedMenu); }

    /// Shell buttons and shortcuts find the commands of menu.sh only when their folder comes first.
    bool commandsAreUsed() const {
        const QStringList folders = qEnvironmentVariable("PATH").split(':');
        const auto ours = folders.indexOf(QDir::homePath() + "/.local/bin"), system = folders.indexOf("/usr/bin");
        return ours >= 0 && (system < 0 || ours < system);
    }

private:
    /// Why there are no wallpaper colours. Empty when there are.
    QString findWallpaper() const {
        const auto folder = [](QStandardPaths::StandardLocation place) { return QStandardPaths::writableLocation(place); };
        if (QFile::exists(folder(QStandardPaths::GenericStateLocation) + "/quickshell/user/generated/colors.json")) return {};
        if (QStandardPaths::findExecutable("matugen").isEmpty()) return "Install Matugen to use the colours of your wallpaper, then open this page again.";
        const QStringList make { shared + "/palettes/wallpaper.sh", folder(QStandardPaths::GenericCacheLocation) + "/katerial-reskin/wallpaper" };
        return QProcess::execute("bash", make) == 0 ? QString() : "No wallpaper was found, so the built-in colours are used.";
    }

    const QString shared = qEnvironmentVariable("KATERIAL_SHARED");
    const QString installedMenu = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + "/katerial-reskin/shared/menu.sh";
    const QString noWallpaper = findWallpaper();
    const int newApps = installed() ? QProcess::execute("bash", { installedMenu, "--if-new" }) : 0; // before the choice is read
    const QVariantList apps = findApps();
    Settings *const settings;
};

K_PLUGIN_CLASS_WITH_JSON(Page, "kcm_katerialreskin.json")

#include "page.moc"
