# Plan: Material 3 skin for KDE's file dialog

Status: **done. Since 0.8.2 (2026-12-29) the installer and the settings page offer it, as the user asked.** What this plan says about not making it a default is history. Written 2026-12-28 for Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12.

The code is already written and was tried on a copy of the project. It is in [file-dialog.patch](file-dialog.patch). Your job is to apply it, make the symbol font, test it, and update the docs. Do not redesign it.

## Rules

- Read [AGENTS.md](../../AGENTS.md) and [CONTRIBUTING.md](../../CONTRIBUTING.md) first.
- **Do not make it a default.** No `app.desktop`, no portal or systemd files, no change in the user's home folder, and do not run `install.sh` on the real system.
- Only the look changes. Every button, menu, shortcut and setting keeps working as in KDE.
- Do not run git commands that change anything. The user commits.
- Do not touch the other skins.

## What it is

The dialog is `KFileWidget`, from KDE's KIO library. It is not an app:

| Who opens it | How |
|---|---|
| Browsers, Electron, Flatpak and GTK apps that ask the desktop portal | The background service `xdg-desktop-portal-kde` |
| KDE and Qt apps | Inside the app itself |
| `kdialog --getopenfilename` and similar | Inside `kdialog` |

All three show the same widget. The skin is tried through `kdialog`, because that opens it on demand and affects nothing else.

## The look

Taken from two references by the user: the wallpaper picker of illogical-impulse, and Wayfinder's file manager. After seeing the first version the user asked for three changes, which are in the patch: smaller Material icons in the sidebar, no background behind the toolbar buttons (the user tried a faint pill and dropped it), and balanced sizes and spacing.

| Reference | In the dialog |
|---|---|
| Path as connected chips, the open folder filled (illogical-impulse) | Yes. The small arrows stay, because they open KDE's list of subfolders |
| Pencil that switches to a text field (illogical-impulse) | Yes, KDE has it. It shows on hover |
| Pill behind the chosen place, Material icons (both) | Yes |
| View buttons in one pill, the chosen one a filled circle (Wayfinder) | **No pill.** The buttons have no background; the chosen ones have a faint rounded square and an icon in the main colour |
| Tiles with 16px corners, outline around the chosen one (Wayfinder) | Yes, but with no fill at rest (the user found filled tiles looked hovered). The name is inside the tile; KDE's zoom slider sets the size |
| Darker file area beside a lighter sidebar (Wayfinder) | Yes |
| Preview at the side (Wayfinder's Details) | KDE's own preview panel (F11): only the picture, no file details |
| Pictures cropped to fill their tile | No. KDE draws them whole, and changing that means replacing its code |
| Everything in one top row (Wayfinder) | No. The buttons need about 700px, which leaves too little for the path in a dialog. KDE's two rows stay |
| Floating bar with search, tabs, tags, cloud drives | No. KDE's dialog does not have them |

Sizes, so that everything lines up:

| Part | Size |
|---|---|
| Around the dialog, between sidebar and files, above and below the path | 8px |
| Between the files, the name and type, and the buttons | 12px |
| Left and right edges | The same for the path, files, name, type and Open |
| Toolbar | 40px buttons, 20px icons, 2px apart, 12px between groups. The three view buttons (Icons, Details, Tree) are a connected group as in Material 3 Expressive: the chosen one is a full circle with the faint fill, the others are round at the outer ends and squarer between them, so the shapes change with the choice |
| Path bar | 40px high, 32px chips with 12px corners |
| Sidebar | 36px rows, 20px icons in line with the headings, 8px between icon and name. Rows have a 12px corner at rest and under the mouse; the chosen one fades in and its corners grow to a full pill |

## Steps

### 1. Apply the patch

From the project folder:

```sh
patch -p1 --dry-run < Docs/plans/file-dialog.patch   # must list 6 files and no errors
patch -p1 < Docs/plans/file-dialog.patch
chmod +x src/skins/file-dialog/run.sh                # patch does not keep this
```

If a part does not apply, the file has changed since. Put that part in by hand; do not rewrite the file.

| File | What changes |
|---|---|
| `src/skins/file-dialog/run.sh` | New. Opens the dialog through `kdialog`; arguments go to `kdialog` |
| `src/shared/style/katerial.cpp` | Painting and arranging, see below |
| `src/shared/theme.qss.in` | New last section "FILE DIALOG": sizes and colours |
| `src/shared/icons/icons.txt` | New last section "FILE DIALOG": Material icons for folders, drives and views |
| `src/shared/menu.sh` | Skips skins without an `app.desktop` |
| `src/tests/compat.sh` | Adds `file-dialog` to the tested apps, except in `default-apps` |

The rules are in the shared stylesheet, not in the skin's own `theme.qss.in`, because other skinned apps can open this dialog too. All of them start with a class that only the dialog has.

### 2. Make the symbol font

`icons.txt` now uses new symbols, so the font has to be cut again. `fontTools` goes into a throwaway folder:

```sh
tools="$(mktemp -d)"
python3 -m venv "$tools" && "$tools/bin/pip" -q install fonttools
"$tools/bin/python" src/shared/fonts/cut_symbols.py "/usr/share/fonts/ttf-material-symbols-variable/MaterialSymbolsRounded[FILL,GRAD,opsz,wght].ttf"
rm -r "$tools"
```

Expected: `264 symbols`, and `KaterialSymbols.ttf` of about 99 KB. Without this step the new icons stay empty.

### 3. Build and look

```sh
APPS=file-dialog src/tests/compat.sh normal shell-colours light switch
```

The first run builds the skin (about 20 seconds). If the skin fails to build, the normal dialog opens and the reason is in `src/build/cache/katerial-reskin/build.log`.

Then the states that need clicks. Use a throwaway home folder, because the pictures show file names:

```sh
export HOME="$(mktemp -d)"; mkdir -p "$HOME"/{Projects/{one/deeper,two,a-long-folder-name},Pictures,Desktop}; echo text > "$HOME/Projects/readme.txt"
export XDG_DATA_HOME="$HOME/.local/share" XDG_STATE_HOME="$HOME/.local/state" KATERIAL_TEST_CONFIG="$HOME/.config" XDG_CACHE_HOME="$PWD/src/build/cache"
mkdir -p "$KATERIAL_TEST_CONFIG"
run=src/skins/file-dialog/run.sh
src/tests/drive.sh "wait 3000;click 350 58;wait 700;click 246 190;wait 400;shot /tmp/tiles.png;quit" $run --getopenfilename "$HOME/Projects"
src/tests/drive.sh "wait 3000;click 300 220;wait 200;key Right;wait 900;click 300 220;wait 300;move 300 252;wait 400;shot /tmp/tree.png;quit" $run --getopenfilename "$HOME/Projects"
src/tests/drive.sh "wait 3000;click 1206 58;wait 1200;shot /tmp/new-folder.png;quit" $run --getsavefilename "$HOME/Projects/readme.txt"
src/tests/drive.sh "wait 3000;key Return;wait 1200;shot /tmp/overwrite.png;quit" $run --getsavefilename "$HOME/Projects/readme.txt"
KATERIAL_TEST_PLATFORM=xcb src/tests/drive.sh "wait 3000;click 506 28;wait 900;shot /tmp/menu.png;quit" $run --getopenfilename "$HOME/Projects"
```

- They are independent, so run them at the same time.
- With a new home folder the dialog opens in the tree view. The first command switches to icons at 350,58. Clicking the tree button while the tree is on switches the fold arrows off.
- Menus only open with `KATERIAL_TEST_PLATFORM=xcb` (tracker row 24). The window is then 640x480, which also tests a small window. There the menu lands in the corner of the screen; that is the test window, not the skin.
- The width of the sidebar follows the names of the drives. If a click misses, read the right position from the picture.
- Run this in a shell of its own, because it changes `HOME`.

Check in the pictures:

- [ ] No divider lines, and nothing is cut off, also at 640x480.
- [ ] Path bar: 40px high pill, a little lighter than the window. As chips: the last one is filled, with readable text.
- [ ] The path, files, name, type and Open end at the same right edge, and the bottom of Open is level with the bottom of the sidebar.
- [ ] Toolbar: no background behind the buttons. Icons, Details and Tree are a connected group: the chosen one is a circle, the others squarer where they meet; other chosen buttons have a faint rounded square. At 640x480 there are three dots at its end, which open a menu with the rest.
- [ ] Tiles: a long name takes two lines and is not shortened to "a-l...name".
- [ ] The chosen tile has a 2px outline. The chosen row in the tree is one shape, without a gap or block at its start, and an open folder keeps its fold arrow while chosen.
- [ ] Sidebar: changing the place fades the old pill out and the new one in, and the corners of the new one grow from 12px to round. A pill behind the open place, 20px Material icons in line with the headings, also on drives. A small minus marks a drive that is not mounted.
- [ ] The path, while it is text (pencil, or Ctrl+L), is the same kind of field with the label "Location" (English only for now) and the folder icon. While it is text the bar is 8px taller.
- [ ] Name and File type work like the connection name in Wi-Fi: the label sits in a gap in the outline and drops inside while the field is empty and not focused; blue and 2px while focused.
- [ ] Open or Save is at the far right and filled once something is chosen; Cancel is left of it.
- [ ] Overwrite question: small icon, headline, Overwrite filled at the right. Enter still means Cancel.
- [ ] `switch`: every colour changes while the dialog is open, also in the chips.

### 4. Check that it still works

By hand or with `drive.sh`. The path you choose must be printed, and the exit status is 0 (Cancel or Escape gives 1):

- [ ] Open a file by double click, and by typing its name.
- [ ] `--getopenfilename "$HOME/Projects" --multiple`: choose two files with Ctrl.
- [ ] Back, up, the arrow between two chips, and the pencil.
- [ ] Icons, compact and tree view; the zoom slider; sorting; hidden files in the options menu.
- [ ] The file type list filters: `--getopenfilename "$HOME" "Text (*.txt)"`.
- [ ] The splitter beside the sidebar can still be dragged.
- [ ] Tab reaches every control and shows where it is.
- [ ] Right click on the sidebar, Icon Size: a size chosen there is used. Do this with the throwaway home folder, because KDE saves it.
- [ ] The eject button reacts over its whole icon. Test this on a drive the user does not need, or ask them.

### 5. Check the other apps

`katerial.cpp`, `theme.qss.in` and the icons are shared.

```sh
src/tests/compat.sh normal shell-colours
APPS=file-dialog src/tests/compat.sh large-fonts german arabic no-animations scale-1.5 x11 crash
src/tests/install_test.sh
```

`install_test.sh` must give the same results as before, without a "File Dialog" anywhere. That proves it did not become a default.

### 6. Update the docs

- [BUG TRACKER.md](../../BUG%20TRACKER.md): set row 113 to Fixed and name the tests. New problems get their own row.
- [README.md](../../README.md): add row 16, `File Dialog | Done | src/skins/file-dialog/run.sh | kdialog, for now`, change the count to 7 of 16 and the version to 0.7.0. Say that it is not a default yet and only opens with its script.
- [CONTRIBUTING.md](../../CONTRIBUTING.md), "Adding an app": a skin without an `app.desktop` only opens with its `run.sh`.
- [compatibility](../compatibility.md): only what you looked at.
- No screenshots for the README without the user's OK: the sidebar shows the names of real drives.

### 7. Hand over

Give the user this to try, and stop there:

```sh
src/skins/file-dialog/run.sh
src/skins/file-dialog/run.sh --getsavefilename ~/test.txt
```

It uses their real dialog settings, so it opens in the view they used last. If they see a text field instead of chips, the tick at its end switches.

## Why the code is as it is

Keep these; each one fixes something that went wrong while trying it out.

| Do not | Because |
|---|---|
| Add an `app.desktop` with `Exec=kdialog` | It would appear on the Material Reskin page, be switched on by new installs, and send every script's `kdialog` call to this skin |
| Remove the check in `menu.sh` | Without an `app.desktop` the script stops halfway, and the skinned apps lose their menu entries and commands |
| Give the path buttons the normal button painting | `KUrlNavigatorButton` draws its own name and arrow. `paintCrumb` only paints behind them |
| Remove the fixed height of `KUrlNavigator` | KDE fixes it at 27px before the stylesheet is loaded, so the bar would be cut off |
| Add a margin above or below the tiles, or a thicker border | KDE leaves 2.5 lines for the name. With less, long names are shortened instead of wrapped |
| Fill the chosen tile with the main colour | Folder icons already have that colour and would disappear |
| Style the places with `::item:selected` | That list paints without naming its widget, so the stylesheet does not reach it. `drawPrimitive` does |
| Call `arrangeMessage` for the overwrite question in `polish` | The box is still empty then. KDE names it `warningYesNo`, although its function is called `warningContinueCancel` |
| Remove `joinTreeRow` | The stylesheet draws the space before a name as a separate rounded piece, which leaves a gap in the row |
| Give `QTreeView::branch` a rule | Any rule there replaces KDE's fold arrows, so they disappear |
| Call `setIconSize` on the list of places | KDE saves the size to the user's settings, so their normal dialogs would change too. `sizeFromContents` and `pixelMetric` give the size without saving |
| Remove the `const_cast` and `translate` in `drawPrimitive` | KDE has 4px fixed around the icons, the name and the eject button, which is too tight in a pill. Do not shift the eject button further: its clickable part does not move with it |
| Use full pills for the chips in the path | KDE leaves 5px beside the name, so rounder corners look too tight |
| Set the width of the splitter in the stylesheet | It has no effect there. `arrangeFileDialog` sets it |
| Make the toolbar's last button wider without `PM_ToolBarExtensionExtent` | Qt keeps too little space for it and cuts it off |
| Arrange the dialog only once | KDE makes the layout again when an app adds its own options |

## Tested so far

On the copy, in the invisible window, after the user's changes: open, save, new folder and overwrite dialogs, icon, compact and tree view, chips and text path, the menu of the toolbar's last button, 640x480, light and dark, Arabic, font size 16, a sidebar icon size chosen by hand, and a skinned portal on a private bus with an app's own options. No icon size was saved to the settings.

`compat.sh` for the file dialog: `normal`, `shell-colours`, `switch`, `arabic` and `crash`. The six other apps: `normal`, and Wi-Fi also in `shell-colours`. Opening a file by typing its name printed the path with status 0.

Only on the version before those changes: large thumbnails, the preview panel, German, and Escape (status 1).

Not tested: the rest of step 4, `install_test.sh`, the other cases of `compat.sh`, other distros, and other versions of KDE.

## Later: making it the default

**Done on 2026-12-29**, with a D-Bus service file in the home folder (`service.sh`, `menu.sh`) and not with the systemd drop-in below. After an update of Qt or KDE the normal portal starts while the skin is built. The other dialogs of the portal, such as the app chooser and screen sharing, have not been looked at.

- For apps that use the portal: a systemd user drop-in for `plasma-xdg-desktop-portal-kde.service` that starts `launch.sh` with the file dialog's folder and the portal's program. This already worked on a private bus. The user's `hyprland-portals.conf` already sends file dialogs to KDE.
- To try it for a while first: `launch.sh <folder> /usr/lib/xdg-desktop-portal-kde --replace`. Restarting the service undoes it. It affects every running app, so ask first.
- The portal also shows screen sharing, app chooser and permission dialogs. They would get the skin too and need a look.
- It stays running, so programs it starts would inherit the skin (tracker row 111), and its answers about the system's colours must stay the user's own. Both need solving first.
- The program is in another folder on other distros, such as `/usr/libexec`.
- KDE and Qt apps open the dialog inside themselves, so the portal does not change those. Skinned apps get the new look from this patch.
