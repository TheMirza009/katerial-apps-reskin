# Compatibility

What Material Reskin was tried on, what protects your apps when something changes, and how to help test.

- **Works**: it ran and someone looked at the pictures.
- **Works with limits**: it runs, with the flaw that is named.
- **Normal app**: the skin cannot work there, so the normal app opens and a message says why.
- **Not tested**: nobody has tried it, whatever we expect.

Last full test: 2026-12-24, on Arch Linux with Qt 6.12.1, KDE Frameworks 6.32 and Plasma 6.8.3, with the six apps that were finished then. Dolphin was tested on 2026-12-29 with colours, fonts, icons, scales, X11, German, Arabic, Urdu, GNOME, no KDE theme, the first build and a crash: all work, and after the crash the normal app opened. Its Properties and settings windows were tested the same day in light, dark and Arabic, and Properties also with a large font and at 150 % and 200 %. Ark was tested on 2026-12-29 in the set-ups below, except the missing app, with a zip archive open: all work, and the normal Ark opens where the table says so. Without the `plasma-integration` package its folder icons are hard to see in dark colours. Konsole was tested on 2026-12-30 in the set-ups below, except the missing app and our page alone, with one tab open: all work, and the normal Konsole opens where the table says so. Its tabs, split views, settings and profile editor were tested the same day in fewer set-ups, see [its plan](plans/konsole.md). Info Center was tested on 2026-12-30 in the set-ups below, except the missing app and our page alone, on About this System: all work, and the normal Info Center opens where the table says so. Its 23 pages were looked at in dark and light, and nine of them also in Arabic and with a large font. Haruna 1.9.1 was tested on 2026-12-31 in the set-ups below, except the missing app and our page alone, with an empty window: all work, and the normal Haruna opens where the table says so. Playing, its menus, playlist and settings were tested the same day in fewer set-ups, see [its plan](plans/haruna.md).

## Distros

The [Compatibility workflow](../.github/workflows/compatibility.yml) tests these in containers on every push and every Monday. It has not run yet, so only Arch has a result.

| Distro | Processor | Result |
|---|---|---|
| Arch | x86-64 | Works (real computer) |
| Fedora | x86-64, ARM | Not tested, in the workflow |
| openSUSE Tumbleweed | x86-64 | Not tested, in the workflow |
| Debian stable (Qt 6.8, Frameworks 6.13, Plasma 6.3) | x86-64 | Not tested, in the workflow |
| Kubuntu, newest and LTS | x86-64 | Not tested, in the workflow |
| KDE neon, user and unstable | x86-64 | Not tested, in the workflow. A failure of unstable does not fail the run |
| NixOS | | Not tested, not in the workflow. Expect the normal app: the skin needs Qt, Kirigami and their development files in one shared place, and NixOS keeps each package in its own folder. It would need its own Nix package |
| Fedora Kinoite and other atomic Fedoras | | Not tested. The system is read-only, but development packages can be added with `rpm-ostree install` and a restart. A build made in a toolbox does not count: its libraries can differ from the system's |
| SteamOS | | Not tested. Expect the normal app: the system is read-only and [comes without the development files](https://planet.kde.org/noah-davis-2023-07-04-steam-deck-kde-development-environment-attempt-1-dont-use-system-libraries). They can be added in developer mode, but the next system update removes them |

**Oldest versions:** the skin refuses to build below Qt 6.8 and KDE Frameworks 6.13, and opens the normal app. These are the versions in Debian stable. They are an estimate until the workflow has run there.

## Set-ups

All of these were tried on the Arch computer, in an invisible window with a throwaway home folder. The name in brackets is the case in `src/tests/compat.sh`.

| Area | Set-up | Result |
|---|---|---|
| Colours | illogical-impulse's colour file (`shell-colours`) | Works |
| | No colour file and no Matugen (`normal`) | Works, built-in colours |
| | Half-written file, or a file with missing colours (`broken-colours`, `missing-colours`) | Works, built-in colours fill the gaps |
| | Matugen with Plasma's wallpaper, or without a wallpaper (`wallpaper`, `no-wallpaper`) | Works |
| | Light, dark, and switching while an app is open (`light`, `dark`, `switch`) | Works |
| | A main colour (`main-colour`), or light chosen while the shell made dark colours (`other-mode`) | Works |
| Fonts and icons | Google Sans Flex and Material Symbols not installed | Works, both are included |
| | Font size 16 (`large-fonts`) | Works with limits: the closing bracket after the frequency is cut off in the Wi-Fi details |
| | Another icon theme, or none set (`other-icons`, `normal`) | Works |
| | Material file icons in KDE's colours, in one colour, or turned off (`kde-file-colours`, `single-file-colour`, `no-file-icons`) | Works |
| Settings | New home folder without `kdeglobals` (`normal`) | Works |
| | Animations turned off (`no-animations`) | Works |
| | `QT_STYLE_OVERRIDE=kvantum`, `QT_QPA_PLATFORMTHEME=qt6ct` (`kvantum`, `qt6ct`) | Works. Only the variables were set; Kvantum and qt6ct were not installed |
| Desktops | Plasma, Hyprland, GNOME (`plasma`, `no-platform-theme`, `gnome`) | Works. Only the desktop's variables were set, except for Hyprland, which is used daily |
| | GNOME switching from light to dark (`gnome-switch`) | Works with a pretend desktop portal; not tested in real GNOME |
| | Without the `plasma-integration` package (`no-kde-theme`) | Works with limits: some icons stay KDE's and small text is larger |
| Installed | The normal commands open the skins (`default-apps`) | Works |
| | System Settings in KDE's normal style with our page added, light and dark (`page-only`) | Works |
| | Turning the skins off and on from the page in both styles, updating and uninstalling (`install_test.sh`) | Works |
| | Our page is missing, cannot be built or crashes (`install_test.sh`) | System Settings opens without it |
| Basic look | KDE's six apps without a skin, dark and light (`basic`, `basic-light`) | Works. Spectacle only showed its message that it needs KWin, so its own windows were not seen. Menus and dropdowns were only seen in a test window |
| | Switching it on and off from the page in both styles, and programs opened from an app with the basic look, or from Konsole with its skin (`install_test.sh`) | Works, those programs keep their normal look |
| | It crashes at the start (`basic-crash`) | Normal app |
| Folders | Spaces, quotes and non-English letters (`odd-path`) | Works |
| | Read-only project folder (`read-only-project`) | Works |
| | Cache that cannot be written, full disk (`no-cache`, `full-disk`) | Normal app |
| Display | Scale 1, 1.25, 1.5 and 2 (`scale-…`) | Works. The larger scales also stand for small windows |
| | Wayland and X11 (`x11`) | Works |
| Languages | German, Japanese (`german`, `japanese`) | Works |
| | Arabic (`arabic`) | Works with limits: a few arrows and values are on the wrong side, and rows in System Monitor's tables are one block |
| | Urdu (`urdu`) | Works, but KDE itself is hardly translated, so the apps stay in English and left to right |
| Missing | CMake, a compiler or development packages (`no-cmake`, `no-compiler`, `no-dev-files`) | Normal app |
| | The app itself (`no-app`) | A message says that it is not installed |
| Updates | Another Plasma version (`update`) | Works, the skin builds itself again |
| | The skin does not build, does not load, or crashes at the start (`build-fails`, `part-fails`, `crash`) | Normal app |
| | One of the parts that only Haruna has does not load (`own-part-fails`) | Normal Haruna, the other apps keep their skin |

## Speed

Start time until the window appears, and memory with the window open. Middle of three rounds, on the same computer (`src/tests/speed.sh`).

| App | Start, normal | Start, skin | Memory, normal | Memory, skin |
|---|---|---|---|---|
| Volume Control | 111 ms | 137 ms | 60 MB | 61 MB |
| Wi-Fi & Ethernet | 720 ms | 724 ms | 252 MB | 259 MB |
| Bluetooth | 516 ms | 521 ms | 208 MB | 213 MB |
| Users | 665 ms | 649 ms | 242 MB | 244 MB |
| System Settings | 769 ms | 781 ms | 258 MB | 260 MB |
| System Monitor | 672 ms | 652 ms | 257 MB | 266 MB |
| Dolphin (2026-12-29) | 288 ms | 291 ms | 66 MB | 69 MB |
| Dolphin, basic look | 216 ms | 232 ms | 51 MB | 52 MB |
| Konsole (2026-12-30, nine rounds) | 210 ms | 304 ms | 54 MB | 56 MB |
| Info Center (2026-12-30, five rounds) | 866 ms | 1016 ms | 222 MB | 228 MB |
| Haruna (2026-12-31, five rounds, empty window) | 1112 ms | 1246 ms | 297 MB | 314 MB |
| Konsole, basic look | 187 ms | 210 ms | 52 MB | 52 MB |

Building the skin takes about 12 seconds here. It happens at the first start and after an update of Qt, KDE Frameworks, Plasma or the skin.

## What is protected, and what is not

An update of Qt or KDE can still break the skin. These things keep the app usable when that happens:

- **The skin cannot be built or loaded.** After each build, a small program loads the style and each restyled part once. If one fails, the normal app opens. Haruna's own parts are checked the same way when Haruna first opens after a change.
- **The app crashes while starting.** The normal app opens. The next start tries the skin again.
- **The Material Reskin page crashes** in System Settings without the skin. System Settings opens again without the page.
- **A failed build** is not repeated at every start. It is tried again after an update, after something was installed, or the next day.

These things are not protected:

- **It looks wrong.** The checks notice parts that do not load, not parts that look bad. An update can move a card, cut a text or leave one part in KDE's own look.
- **A crash later on**, more than 5 seconds after the start, or a freeze. Open the normal app from your menu then.
- **The skin's folder was deleted by hand.** The menu entries and commands that lead to it stop working, always including System Settings. Run `install.sh` or `uninstall.sh` from the project folder to repair it.
- **An update while an app is open.** Close and open the app after updating.

## Where the skin depends on the inside of Qt and KDE

These are not promised to stay the same, so look here first after an update that breaks something.

| What | Where | If it changes |
|---|---|---|
| Kirigami loads restyled parts from `styles/<style name>/` in its own folder. We build a folder of links to KDE's Kirigami and add ours | `style/CMakeLists.txt`, `kirigami/` | The check after building fails: normal app |
| Kirigami picks its platform plugin by the style's name. Ours is a link to KDE's `org.kde.desktop.so` | `style/CMakeLists.txt` | The build stops: normal app |
| Kirigami uses `QT_STYLE_OVERRIDE` as the name of the Qt Quick style | `launch.sh` | The check after building fails: normal app |
| Names of KDE's and pavucontrol-qt's classic widgets, such as `ConnectionStatusWidget`, `DeviceWidget` and `gridLayout_5` | `style/katerial.cpp` | That part keeps a plainer look |
| The order of items inside Kirigami's `FormLayout`, and `buddies` | `controls/Katerial/FormCards.qml` | Settings pages lose their cards, or look wrong |
| Private names in System Settings: `searchMode`, `headerHeight`, `drawerCollapsed`, `tAction`, `__textLabelWidth` | `TextField.qml`, `RowSurface.qml`, `kirigami/AbstractCard.qml` | Sidebar width, group cards or label widths go back to KDE's |
| System Monitor's faces, legends and table cells: `rowHovered`, `maximumValueWidth` | `ScrollView.qml`, `kirigami/AbstractCard.qml` | Tables and charts keep a plainer look |
| How Haruna's window is built, and that it applies its own colour scheme and style after the start | `src/skins/haruna/controls/`, `LookKeeper` in `style/katerial.cpp` | That part keeps a plainer look, or Haruna's saved colours win |
| `KIconTheme::forceThemeForTests`, which sets the icon theme for one app | `style/katerial.cpp` | The skin does not build: normal app |
| `KDE_COLOR_SCHEME_PATH`, which gives one app its own colours | `style/theme.h` | Some colours in Qt Quick pages stay KDE's |
| Where System Settings looks for pages, and its category "themes" | `settings/` | The Material Reskin page is missing |
| System Settings loads extra pages from `QT_PLUGIN_PATH` | `normal.sh`, `launch.sh` | The Material Reskin page is missing |
| KDE's Breeze style paints the parts that the basic look leaves alone, and Qt Quick controls are painted with the Widgets style | `style/basic.h` | Some controls get Breeze's own look |
| `KDE_KIRIGAMI_FORMS_STYLE=cards` | `launch.sh` | New KDE forms get KDE's own look |

Reduced so far: folders come from Qt's own settings instead of fixed Arch paths, the icon and symbol fonts are included, and KDE's platform theme is always loaded, so apps get the same parts on each desktop.

## What cannot be tested here

- Real NVIDIA and AMD graphics. The invisible window draws without the graphics card's own driver.
- Touchscreens, pens and screen readers.
- Several monitors, above all with different scales.
- Real Plasma and GNOME sessions, with their own panels and window borders.
- Saving settings with Apply, OK or Reset. The tests only press Apply on our own page, in a throwaway home folder.
- The app menus of Plasma and other desktops, and KRunner. The tests check the menu entries, but do not click them.

### Checklist for volunteers

Copy this into an issue and fill it in. Do not include your real name, networks or devices in pictures.

1. Distro, desktop, Wayland or X11, graphics card and display scale.
2. Versions of Plasma, KDE Frameworks and Qt, from System Settings → About this System.
3. Install, and open each app with a skin from your menu. Does it open with the skin, and is any message shown?
4. Scroll one long page, open a dropdown and a dialog, and make the window narrow. Is anything cut off, flickering or unreadable?
5. Change between light and dark while an app is open. Do the colours follow?
6. With several monitors, move the window to each one. Does the text stay sharp?
7. With a touchscreen, try scrolling, a slider and a switch.
8. If something looks wrong, open the normal app. Is it wrong there too?
