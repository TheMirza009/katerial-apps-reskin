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
- Pages of these settings whose cards touched the list of pages have a margin, and the heading over each page starts where its text does.
- On a screen lower than 800px, the pages with tabs in these settings scroll.

## Compared with the normal Konsole

Typing, selecting, copy and paste, scrolling, new tabs and windows, splitting, `-e`, `--new-tab`, and closing with a running program work the same.

## Tried later the same day

- Right-click on a link, and "Open Link": the address reaches the browser (a stand-in one), which gets none of the skin's style settings.
- The toolbar's popups, the three-dots menu and the submenus, on X11. SSH Manager and Quick Commands.
- Every page and inner tab of the profile editor, and its windows for the colour scheme, key bindings and environment.
- Detaching a tab from the menu, and a see-through background, which looks as in the normal Konsole.
- Ark's delete question and settings, and the file dialog's question before it overwrites a file.

## Not tested

- Menus and dropdown lists on Wayland: they do not open in the invisible window. Open dropdown lists on X11 too.
- Opening a link with Ctrl+click, and dragging tabs with the mouse.
- File transfer with ZModem: its tools are not installed.
- Other distros (no containers on this computer), and real Plasma, GNOME and Hyprland sessions.

## Left to do

- Dolphin still passes `XDG_CONFIG_DIRS` on to the apps it opens (row 191 in the [bug tracker](../../BUG%20TRACKER.md)).
- Colour buttons only show their colour in Konsole (row 192).
