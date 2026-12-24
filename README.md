# Katerial Apps Reskin

A Material 3 Expressive look for the KDE and Qt apps you already have, in the colours of your wallpaper.

**Version 0.6.1** · **6 of 14 apps done**

![System Settings with the skin](screenshots/system-settings/desktop-effects.png)

- **Your apps stay as they are.** The skin is loaded only when you open an app with its script here. KDE's files, your settings and your default apps are never changed.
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
| 7 | Dolphin | Next | | `dolphin` |
| 8 | Easy Effects | Planned | | `easyeffects` |
| 9 | Discover | Planned | | `plasma-discover` |
| 10 | Ark | Planned | | `ark` |
| 11 | Info Center | Planned | | `kinfocenter` |
| 12 | Spectacle | Planned | | `spectacle` |
| 13 | Haruna | Planned | | `haruna` |
| 14 | Konsole | Planned | | `konsole` |

GTK, GNOME and Electron apps cannot be skinned this way.

## What you need

- The app you want to skin, from KDE Plasma 6. Tested on Arch with Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12. Other distros and set-ups are in [compatibility](Docs/compatibility.md).
- CMake and a C++20 compiler, with the development files of Qt 6, Kirigami, KIconThemes and KConfig. On Arch the development files come with the normal packages.
- [Matugen](https://github.com/InioX/matugen), only if you want colours from your wallpaper. If illogical-impulse already made them, those are used. Without Matugen you get the built-in palettes.

The fonts are included and only loaded inside the skinned apps.

## Use it

Download this repository, then run an app's script from its folder:

```sh
src/skins/system-settings/run.sh
```

The first start takes longer, because it builds the skin into `~/.cache/katerial-reskin/`. It only builds again after an update of Qt, KDE Frameworks, Plasma or the skin. Extra arguments go to the app, for example `src/skins/volume-control/run.sh --tab 3`.

To use it from a menu or a key, point your own shortcut to the script. To remove it, delete the project folder and `~/.cache/katerial-reskin/`.

## Known limits

- An update of KDE or Qt can make parts look wrong. What is protected and what is not is in [compatibility](Docs/compatibility.md#what-is-protected-and-what-is-not).
- In languages other than English, some tabs get a general icon.
- In System Monitor, a chart colour you pick by hand is saved but not shown.

All known problems are in the [bug tracker](BUG%20TRACKER.md).

## How it works

[`launch.sh`](src/shared/launch.sh) opens the app with a few environment variables that load the skin into that one app.

| Folder | What is in it |
|---|---|
| `src/skins/` | One folder per app: the script that opens it, and its own rules if it needs any |
| `src/shared/style/` | Qt style plugin for classic (Widgets) windows, plus the wallpaper palette |
| `src/shared/controls/Katerial/` | The same look for Qt Quick (QML) pages |
| `src/shared/kirigami/` | Restyled parts of KDE's Kirigami, such as cards |
| `src/shared/icons/` | KDE icon names mapped to Material Symbols |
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
