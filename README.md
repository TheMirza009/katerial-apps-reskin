# Material Reskin for KDE

A Material 3 Expressive look for the KDE and Qt apps you already have, in the colours of your wallpaper.

This is an unofficial project, not made or endorsed by KDE. In System Settings, its page is called **Material Reskin**.

![Version](https://img.shields.io/badge/dynamic/regex?url=https%3A%2F%2Fraw.githubusercontent.com%2FTheMirza009%2Fmaterial-reskin-for-kde%2Fmain%2Fsrc%2Fshared%2Fversion.txt&search=%5B0-9.%5D%2B&label=version) **12 of 16 apps done**

![System Settings with the skin](screenshots/system-settings/desktop-effects.png)

- **Your apps stay as they are.** The skin is loaded only into the apps you open with it. KDE's files and your settings are never changed, and which apps open with it is your choice.
- **Colours follow the wallpaper**, or use the built-in dark blue and light palettes. Dark and light follow your system, also while an app is open.
- **A broken skin never stops an app.** If the skin cannot be built or loaded, or crashes at the start, the normal app opens and a message says why.
- **Made to match** the [illogical-impulse](https://github.com/end-4/dots-hyprland) shell for Hyprland.

## Screenshots

### Bluetooth

![A mouse on the Bluetooth page](screenshots/bluetooth/device.png)

![The list of Bluetooth devices](screenshots/bluetooth/devices.png)

### System Monitor

![System Monitor](screenshots/system-monitor/history.png)

### Wi-Fi & Ethernet

![Wi-Fi and Ethernet](screenshots/wifi-ethernet/status.png)

### Volume Control

![Volume Control](screenshots/volume-control/output-devices.png)

### Users

![Users](screenshots/users/account.png)

### Light mode

![Wi-Fi and Ethernet in light mode](screenshots/wifi-ethernet/light-mode.png)

More are in [screenshots](screenshots). The networks, Bluetooth devices, user and some app names shown there are made up.

## Apps

| # | App | Status | Open with | Command it wraps |
|---|---|---|---|---|
| 1 | Volume Control | Done | `src/skins/volume-control/run.sh` | `pavucontrol-qt` |
| 2 | Wi-Fi & Ethernet | Done | `src/skins/wifi-ethernet/run.sh` | `kcmshell6 kcm_networkmanagement` |
| 3 | Bluetooth | Done | `src/skins/bluetooth/run.sh` | `kcmshell6 kcm_bluetooth` |
| 4 | Users | Done | `src/skins/users/run.sh` | `kcmshell6 kcm_users` |
| 5 | System Settings | Done | `src/skins/system-settings/run.sh` | `systemsettings` |
| 6 | System Monitor | Done | `src/skins/system-monitor/run.sh` | `plasma-systemmonitor` |
| 7 | Dolphin | Done | `src/skins/dolphin/run.sh` | `dolphin` |
| 8 | Ark | Done | `src/skins/ark/run.sh` | `ark` |
| 9 | Konsole | Done | `src/skins/konsole/run.sh` | `konsole` |
| 10 | File Dialog | Done | `src/skins/file-dialog/run.sh` | `kdialog`, and KDE's desktop portal |
| 11 | Discover | Planned | | `plasma-discover` |
| 12 | Info Center | Done | `src/skins/info-center/run.sh` | `kinfocenter` |
| 13 | Spectacle | Planned | | `spectacle` |
| 14 | Haruna | Done | `src/skins/haruna/run.sh` | `haruna` |
| 15 | Easy Effects | Later, not a KDE app | | `easyeffects` |
| 16 | Firewall | Later, needs a GTK theme | | `firewall-config` |

The **File Dialog** is KDE's open and save window, the one browsers and other apps show when your desktop uses KDE's dialogs. KDE apps without a skin have it built in, and there it keeps its normal look, as it does everywhere on the Plasma desktop. To see it, run `src/skins/file-dialog/run.sh`.

**Dolphin** shares its settings with your normal Dolphin, such as the view and the panels you choose. Files you open from it open in apps with their usual look. The same is true for **Ark**.

**Konsole** gets a new look around the terminal: its toolbar, tabs, menus and settings. The terminal itself keeps the font, colours and cursor of your Konsole profile, and programs you start in it keep their usual look.

**Info Center** has the same sidebar as System Settings. Its pages show the same information as before, on cards, and copying and filtering work as usual.

**Haruna** plays as before, and the video itself is not changed. Its own "Colour scheme" and "GUI style" settings are still saved, but only show in the normal Haruna.

If you installed the skins earlier, switch on what is new, such as Haruna (0.12.0), Info Center (0.11.0), Konsole (0.10.0), Ark (0.9.0), Dolphin and the File Dialog (both 0.8.2), under [Settings](#settings). Applying it closes the file dialogs that browsers have open.

**Basic look:** until they get a skin of their own, KDE's other apps can have the same colours and rounder shapes, without any change to their layout, except in KDE's message boxes and language window: Discover, Spectacle, Menu Editor, Emoji Selector, Welcome Center and Crashed Processes Viewer. It is off until you switch it on under [Settings](#settings). It is a small change: if your KDE apps already use the colours of your wallpaper, you mostly see rounder fields, tabs and selections.

GTK, GNOME and Electron apps cannot be skinned this way.

## What you need

- The app you want to skin, from KDE Plasma 6. Tested on Arch with Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12. Other distros and set-ups are in [compatibility](Docs/compatibility.md).
- CMake and a C++20 compiler, with the development files of Qt 6, Kirigami, KIconThemes, KConfig and KCMUtils. On Arch the development files come with the normal packages.
- [Matugen](https://github.com/InioX/matugen), only if you want colours from your wallpaper. If illogical-impulse already made them, those are used. Without Matugen you get the built-in palettes.

The fonts are included and only loaded inside the skinned apps.

## Install

```sh
git clone https://github.com/TheMirza009/material-reskin-for-kde.git
cd material-reskin-for-kde
./install.sh
```

This installs for your user only and needs no password. It asks whether the apps above should open with the skin by default; Enter means yes. Then it builds the skin, which can take a minute. `./install.sh --yes` and `./install.sh --no` answer the question beforehand.

If the build says that something is missing, install these packages and run it again. Only the Arch list has been tried so far.

| Distro | Command |
|---|---|
| Arch | `sudo pacman -S --needed cmake gcc make qt6-declarative kirigami kiconthemes kcmutils` |
| Fedora | `sudo dnf install cmake gcc-c++ make qt6-qtdeclarative-devel kf6-kirigami-devel kf6-kiconthemes-devel kf6-kconfig-devel kf6-kcmutils-devel` |
| openSUSE Tumbleweed | `sudo zypper install cmake gcc-c++ make qt6-declarative-devel kf6-kirigami-devel kf6-kiconthemes-devel kf6-kconfig-devel kf6-kcmutils-devel` |
| Debian, Kubuntu | `sudo apt install cmake g++ make qt6-declarative-dev libkirigami-dev libkf6iconthemes-dev libkf6config-dev libkf6kcmutils-dev` |

**Update:** run `git pull` and `./install.sh` again. It keeps your choices. If this version is already installed and nothing has to be built, it asks before it installs again. After an update of Qt or KDE the skin builds itself again.

**Remove:** run `./uninstall.sh`. It takes away everything the skin has made, including its settings, and your apps open as they did before.

## Settings

After installing, System Settings has a Material Reskin page under Colours & Themes, with and without the skin.

![The Material Reskin page](screenshots/system-settings/katerial-reskin.png)

- **Colours:** light, dark or the same as your system, and made from your wallpaper or from a main colour you pick. Open apps change right away.
- **File icons:** Material icons for files and folders in the skinned apps, or the ones of your own icon theme. Their colours come from the theme, are KDE's own for each file type, or are one colour. Apps change the next time you open them.
- **Default apps:** choose which apps open with the skin from your normal menu entries, buttons and shortcuts. Turn the switch off to get all normal apps back. System Settings then has KDE's own look, and keeps only this page. An app from the list that you install later gets its skin by itself, once you open this page or another app with a skin. Apps you switched off stay off.
- **Other KDE apps:** switch on the basic look, for all of them or only for some.
- **About:** the installed version, and a link to this project.

An app opened in another way, for example by a program that starts it directly, has its normal look. Which file manager a browser opens with "Show in folder" stays as it was.

For the normal app just once, right-click its menu entry and choose "Open Without the Skin".

Your buttons and shortcuts only open the skinned apps when `~/.local/bin` comes first in your `PATH`. The page tells you if it does not. Menu entries and commands that you made yourself are left alone.

You can also run an app's script without installing, such as `src/skins/system-settings/run.sh`, or `src/shared/launch.sh --basic kmenuedit` for the basic look. Extra arguments go to the app.

## Known limits

- An update of KDE or Qt can make parts look wrong. What is protected and what is not is in [compatibility](Docs/compatibility.md#what-is-protected-and-what-is-not).
- In languages other than English, some tabs get a general icon.
- In System Monitor, a chart colour you pick by hand is saved but not shown.

All known problems are in the [bug tracker](BUG%20TRACKER.md).

## How it works

[`launch.sh`](src/shared/launch.sh) opens the app with a few environment variables that load the skin into that one app. [`menu.sh`](src/shared/menu.sh) makes the menu entries, and the stand-in commands in `~/.local/bin`, for apps that open with the skin or the basic look by default. System Settings always has them, because its [`normal.sh`](src/skins/system-settings/normal.sh) adds the Material Reskin page.

| Folder | What is in it |
|---|---|
| `src/skins/` | One folder per app: the script that opens it, and its own rules or Qt Quick parts if it needs any |
| `src/shared/style/` | Qt style plugin for classic (Widgets) windows, the basic look (`basic.h`), and the wallpaper palette |
| `src/shared/basic.txt` | The apps that can get the basic look |
| `src/shared/controls/Katerial/` | The same look for Qt Quick (QML) pages |
| `src/shared/kirigami/` | Restyled parts of KDE's Kirigami, such as cards |
| `src/shared/icons/` | KDE icon names mapped to Material Symbols, and file types with their colours |
| `src/shared/settings/` | The Material Reskin page in System Settings |
| `src/shared/palettes/` | The built-in colours, and the script that makes colours from the wallpaper |
| `src/shared/fonts/` | The included fonts and their licences |
| `src/shared/config/` | KDE settings that only skinned apps see |
| `src/tests/` | Opens the apps in many set-ups in an invisible window and takes pictures |

To add an app or fix something, read [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits and licence

- The look follows [illogical-impulse](https://github.com/end-4/dots-hyprland) and Google's [Material 3](https://m3.material.io).
- Icons are drawn from Google's [Material Symbols](https://github.com/google/material-design-icons), included as a small cut-down copy under the [Apache License 2.0](src/shared/fonts/KaterialSymbols-LICENSE.txt).
- The text font is Google Sans Flex, included under the [SIL Open Font License](src/shared/fonts/GoogleSansFlex-LICENSE.txt).

This project is not connected to KDE, Google or the [Katerial](https://github.com/jmawet/katerial) theme for Plasma.

Licensed under the [GPL 3.0 or later](LICENSE).
