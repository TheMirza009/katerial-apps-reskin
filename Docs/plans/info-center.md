# Info Center skin

Status: **done on 2026-12-30**, in version 0.11.0, with Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12.

Info Center is System Settings under another name: `kinfocenter` is a link to `systemsettings`. So its window, sidebar and search already have the look of our System Settings skin. Only its pages are new.

## What changes

| Part | Look | Where |
|---|---|---|
| Sidebar | The same as in System Settings | |
| Icons | Symbols of Material for the pages that still had KDE's icon | `icons.txt` |
| 16 pages that show the text of a command, and Memory | The text is on a card, clear of the sidebar and in line with the title | `InfoPage.qml` |
| Energy | A card for each group of values, and a chart in the theme's colours | `InfoPage.qml`, `FormCards.qml` |
| Samba | A card for each list, with its title above it | `InfoPage.qml` |
| USB Devices | The only classic (Widgets) page: two equal cards | `theme.qss.in` |
| About this System | What the shared controls already do | |
| SMART Status | Each disk's card has a smaller icon and title, more space, and buttons in line with the text | `AbstractCard.qml` |

`InfoPage.qml` is in `src/shared/controls/Katerial/`. It only does something when the app is called `kinfocenter`.

## Shared with System Settings

Everything else: launcher, colours, controls, cards, header, menus and message bars. About this System is the same page in both.

## Risks

- `InfoPage.qml` finds KDE's items by what they are. After an update of KDE it may find nothing: the page then has the plain shared look.
- `AbstractCard.qml`, `ScrollView.qml`, `FormCards.qml` and `icons.txt` are used by all skins, so those need a before and after comparison.
- Some pages depend on the computer: SMART Status without disks, Firmware Security without `fwupdmgr`, Window Manager without KWin.

## What changed in other apps

A copy of the project that is not the installed one builds the skin in its own folder, `build-project`. Before, the two replaced each other's build, and an open app could lose its symbols.

## Tried

- All 23 pages in dark and light. In Arabic and with a large font: About this System, CPU, Energy, Firmware Security, Memory, Network Interfaces, Samba, Sensors, USB Devices, and SMART Status with pretend disks.
- Search, the filter, the sidebar, the three-dots menu (X11), the serial number, "Copy to Clipboard" and "Copy Details".
- `compat.sh` and `install_test.sh`, and pictures of the other skins before and after.

## Not tested

- The other 13 pages in Arabic and with a large font.
- Copying while the filter is on.
- Real SMART disks, Samba with shares, Energy with history or several batteries, Firmware Security with `fwupdmgr`, and Window Manager with KWin.
- Other distros (no containers on this computer), and real Plasma and GNOME sessions.

## Left to do

With a large font, the titles of sections are smaller than the text, also in System Settings (row 202 in the [bug tracker](../../BUG%20TRACKER.md)).
