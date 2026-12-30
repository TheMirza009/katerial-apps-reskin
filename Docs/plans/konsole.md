# Konsole skin

Status: **done on 2026-12-30**, in version 0.10.0, with Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12.

Only the look around the terminal changes. The terminal's font, colours, transparency and cursor belong to the user's Konsole profile.

## What it does

| Part | Look | Where |
|---|---|---|
| Toolbar | No lines, and no background on a button unless it is hovered, pressed or switched on. Symbols of Material | `isMainToolbar`, `theme.qss.in` |
| Tabs | Pills, on all four sides of the window. Konsole still paints the colours that people give to tabs | `isTerminalTabs`, `theme.qss.in` |
| Split views and search bar | Flat buttons, and a card for the search bar | `theme.qss.in` |
| Menus, settings, profile editor | As in Ark and Dolphin | `hasCardMenus` |
| Terminal | Untouched. The rule `*` of the shared stylesheet would change its font, so the profile's font is put back, also in Dolphin's panel (F4) | `keepFont` |
| Programs started in the terminal | They do not get the skin | `KATERIAL_OPENS_APPS` in `run.sh`, `leaveAppsAlone` |

The functions are in `src/shared/style/katerial.cpp`, the stylesheet is `src/skins/konsole/theme.qss.in`.

## What changed in other apps

The user asked for these along the way:

- KDE's message boxes have the newer style in all skins, not only in the basic look (`dialogs.h`).
- Dolphin's settings open wide enough for the names of all tabs, with the name of the open tab as a heading above its page.
- On a screen lower than 800px, the pages with tabs in these settings scroll.

## Compared with the normal Konsole

Typing, selecting, copy and paste, scrolling, new tabs and windows, splitting, `-e`, `--new-tab`, and closing with a running program work the same.

## Not tested

- Opening links, and the right-click menu on a link.
- Submenus and the toolbar's menus on Wayland, and open dropdown lists: they do not open in the invisible window.
- Some tabs inside the settings and the profile editor, such as Cursor and Badge Overlay.
- Dragging tabs out of the window, a transparent background, plugins such as the SSH manager, and file transfer with ZModem.
- The newer message boxes in skins other than Dolphin and Konsole, and the file dialog's question before it overwrites a file.
- Other distros, and real Plasma and GNOME sessions.

## Left to do

- Dolphin still passes `XDG_CONFIG_DIRS` on to the apps it opens (row 191 in the [bug tracker](../../BUG%20TRACKER.md)).
- Colour buttons only show their colour in Konsole (row 192).
