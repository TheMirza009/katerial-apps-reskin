# Plan: Material 3 skin for Dolphin

Status: **done on 2026-12-29.** Later that day the user asked for it in the installer and on the settings page, so it is offered like the other skins now; what this plan says about not making it a default is history. Boxes without a tick in steps 4 to 12 say what was not tested. Written 2026-12-28 for Dolphin 26.08.3, Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12.

The design and the places to hook into were worked out from Dolphin's source code and from pictures of Dolphin with today's skin. **No code was tried.** The commands of step 1 were, with today's skin. The snippets below have not been compiled, and [Try these first](#3-try-these-first) lists the points that are only expected to work, how to test each, and when it counts as passed. This is different from the [file dialog plan](file-dialog.md), which came with a tested patch.

## Rules

- Read [AGENTS.md](../../AGENTS.md) and [CONTRIBUTING.md](../../CONTRIBUTING.md) first.
- **Do not make it a default.** No `app.desktop`, Dolphin stays in `src/shared/basic.txt`, no change in the user's home folder, and do not run `install.sh` on the real system. It only opens with its `run.sh` until the user approves it.
- Only the look changes. Every button, menu, shortcut, drag and setting keeps working as in KDE.
- Never open the skinned Dolphin with the user's real home folder yourself. Both Dolphins share `dolphinrc`, the remembered tabs and the panel sizes.
- The skin must not make Dolphin save a setting that the user did not change. What Dolphin saves by itself, such as its window size and tabs, is normal.
- Lines you add only to find something out, such as `qWarning`, are gone before a step is done.
- Do not run git commands that change anything. The user commits.
- Do not change how the other skins look. `katerial.cpp` and `theme.qss.in` are shared.
- If a point here turns out to be wrong, use its fallback. If there is none, or the fallback fails too, stop and ask; do not redesign.
- Follow the steps in order. Do not start one while a criterion of the one before it fails.

## The look

Three sources, in this order when they disagree: what the user said about the file dialog, then the two references, then the Material 3 Expressive specs.

**Decided by the user for the file dialog, so also here:**

- No background pills behind toolbar buttons.
- Files have no fill at rest, because filled ones looked hovered.
- Choices that belong together are a connected group whose shapes change with the active one, in faint colours.
- Sidebar: 20px plain Material icons. Rows have 12px corners, and the open one grows into a full pill.
- Text fields behave like the connection name in Wi-Fi.
- Sizes and spacing must be balanced.

**From the references:**

| Reference | In Dolphin |
|---|---|
| File area is its own rounded card, darker than the window (Wayfinder `FileList.kt`: 16dp, `surfaceContainerLowest`) | Yes |
| Sidebar is an inset card (illogical-impulse wallpaper picker) | Yes, as in the file dialog |
| Details panel is a card with a rounded picture (Wayfinder `PreviewPane.kt`: 16dp card, 16dp padding) | Card yes. The picture keeps its corners, because Dolphin draws it |
| Path as connected chips, open folder filled (illogical-impulse) | Yes, already works |
| Rows with a rounded selection, column titles without a bar (Wayfinder) | Yes |
| Tabs with the folder's icon and a round close button (Wayfinder `TitleBar.kt`) | Yes, but as a connected group under the toolbar. They cannot go in the title bar |
| Status line with items and selection (Wayfinder) | Yes, as a small floating pill, where Dolphin has it |
| Short hover: 60ms in, 110ms out (Wayfinder `Motion.kt`) | No. Dolphin fades files itself, and the rest uses the skin's own motion |
| Pictures cropped to fill their tile, floating toolbar, cloud drives, command palette | No. Dolphin does not have them |

Wayfinder is written in Kotlin with Compose, so its code cannot be used here, only its sizes and behaviour. It is in `~/Projects/wayfinder-desktop/app/src/main/kotlin/com/droid/wayfinder/ui`.

**Sizes.** "M3" is a value from the [official specs](https://m3.material.io), read from the tokens in Google's `androidx.compose.material3`.

| Part | Size and colour | From |
|---|---|---|
| Between toolbar, sidebar, files and panels, and at the window's edges | 8px | File dialog |
| File area | 16px corners, 8px padding, `surface_container_lowest` | Wayfinder; M3 list container 16 |
| Sidebar and side panels | 17px corners as other lists have, `surface_container_low` | File dialog |
| Toolbar buttons | 40px high, 20px icons, 2px apart, no fill | M3 small button; file dialog |
| Path bar | 40px high pill, 32px chips | File dialog |
| File, hovered | 12px corners, `surface_container_high` | M3 list item, hovered |
| File, selected | 8px corners (12px until the user found them too round), as when hovered (the user asked for corners that do not change), `secondary_container`, text `on_secondary_container` | M3 list item, selected |
| Between two rows | 2px | M3 list gap |
| Column titles | 36px high, `on_surface_variant`; the sorted one has an arrow in `primary` | Wayfinder |
| Tabs | 36px high, 2px apart, 6px inner corners, active one a full pill in `secondary_container` | M3 connected group; `innerRadius` |
| Tab close button | 16px icon in a 24px circle | Wayfinder |
| Status pill | As high as its text plus 4px, `surface_container_high`, 8px from the corner of the file area | Dolphin decides the height |
| Search filters | 32px high, 8px corners | M3 filter chip |

Files never have corners above half their height.

## What is already right

With today's skin and nothing else, these need no work: path chips, the sidebar's moving pill, file icons in all three colour choices (except coloured folders), menus' shape, the search and filter text fields, and light and dark. Do not touch them. The small filter chips below the search field are not right yet (step 11).

## What is wrong today

| Part | Problem | Step |
|---|---|---|
| Toolbar | Grey pills behind the buttons, a square arrow beside the view button, a line above and below | 4 |
| Sidebar | Blue 22px folder icons instead of plain 20px ones | 5 |
| File area | Same colour as the window, no card, dots between it and the sidebar | 6 |
| Files | Square selection, no visible hover, a grey "+" to select | 7 |
| Rows | Striped | 2 |
| Column titles | Flat grey bar with lines between the columns | 8 |
| Tabs | The "tune" icon instead of the folder's, square close button, long names not shortened | 9 |
| Status text | Shortened to "4 folders, 3…files" although there is room, no shape of its own | 10 |
| Information panel | No card, a line under the name | 11 |
| Selection mode | Two flat coloured bars, misaligned buttons at the bottom | 11 |
| Coloured folders | All look like normal folders | 11 |
| Settings window | "Folders & Tabs" loses its "&", one radio button is overlapped, a cut-off list at the bottom | 12 |

## Steps

Do one step at a time, and look at the pictures after each. Names in the snippets, such as `roundedRect`, `drawSymbol`, `drawIcon`, `mirrored`, `mix`, `Animator` and `theme()`, already exist in `src/shared/style/`.

### 1. A way to look at it, and pictures from before

Dolphin shows file names and drives, and it remembers its tabs, view and panels. So each run gets a home folder of its own; else the tabs of one picture turn up in the next. In a shell of its own, from the project folder:

```sh
export XDG_CACHE_HOME="$PWD/src/build/cache"; homes="$(mktemp -d)"; pictures="$homes/pictures"; mkdir "$pictures"
app=src/skins/dolphin/run.sh
fresh() { # a new home folder with files
    HOME="$(mktemp -d "$homes/XXXXXX")"; export HOME XDG_DATA_HOME="$HOME/.local/share" XDG_STATE_HOME="$HOME/.local/state" KATERIAL_TEST_CONFIG="$HOME/.config"
    mkdir -p "$KATERIAL_TEST_CONFIG" "$HOME"/{Files/{Documents,Music,Projects/deeper,a-long-folder-name-that-needs-two-lines},Pictures}
    touch "$HOME"/Files/{notes.txt,report.pdf,song.mp3,movie.mkv,backup.zip,main.cpp,sheet.xlsx,letter.docx}
}
again() { src/tests/drive.sh "wait 5000;$2;wait 300;shot $pictures/$1.png;quit" $app "$HOME/Files"; } # with the same home folder
look() (fresh; again "$@") # the round brackets keep its HOME to itself, so several can run at once with &
look icons "click 420 200;wait 400;move 570 200"
look details "key Ctrl+3;wait 900;click 420 200;wait 300;move 420 300"
look tabs "key Ctrl+T;wait 900;key Ctrl+T;wait 600"
look split "key F3;wait 900;key F11;wait 600"
look selection "key Space;wait 900;click 420 200;wait 300"
KATERIAL_TEST_PLATFORM=xcb look menu "right 1200 140;wait 600"
```

- Positions are guesses until you have seen the first picture. The mouse must really be on a file for hover.
- `tree` as a step prints every widget with its class, position and size to the terminal. Use it to measure and to find things.
- Menus only open with `KATERIAL_TEST_PLATFORM=xcb` (tracker row 24), and always in the top left corner of that window. Right click to the right of where the menu will be, as above: else letting go of the button chooses an entry, and "Move to Wastebin" is one of them. In that window there is no title bar, so everything is about 30px higher.
- A program that opens from Dolphin replays the same steps, because it inherits the test variables. If a picture shows another app, that is why.
- For a small window put `QT_SCALE_FACTOR=1.8` in front: it leaves about 711x400. This is what "small window" means below.
- For the normal Dolphin set `app="dolphin --new-window"`.
- If a build fails, the normal Dolphin opens and the terminal says so. **A picture only counts if that line is not there.** The reason is in `src/build/cache/katerial-reskin/build.log`; delete `failed` in that folder to try again.

**Before you change anything in `src/shared/`,** make pictures to compare with later, and keep them until the end:

```sh
PICTURES="$PWD/src/build/before" src/tests/compat.sh normal light arabic
PICTURES="$PWD/src/build/before" src/tests/compat.sh basic
src/tests/install_test.sh | tee src/build/before/install.txt
src/tests/speed.sh | tee src/build/before/speed.txt
```

Until step 2 is done, `app="src/shared/launch.sh $(mktemp -d) dolphin --new-window"` opens Dolphin with today's skin, to try the helpers.

**Passed when:** the six pictures show what they should, and `src/build/before/` has the pictures, `install.txt` and `speed.txt`. Failures that are already there are not yours; write them down.

**Done:** all `ok`. Already there: System Settings starts about 22 s late in `speed.sh` (tracker row 122).

### 2. A script that only opens it by hand

`src/skins/dolphin/run.sh`, executable, and nothing else in that folder:

```sh
#!/usr/bin/env bash
# KDE's file manager. Always a window of its own: else a Dolphin that is already open without the skin may take over.
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_VIEW=surface_container_lowest # the file area is darker than the window
export KATERIAL_OPENS_APPS=yes # files open in other apps, which must not get the skin
exec "$here/../../shared/launch.sh" "$here" dolphin --new-window "$@"
```

**`KATERIAL_VIEW`**, in `style/theme.h`, beside `KATERIAL_HIGHLIGHT`:

- Add a member `view`: the variable's value, or `background` when it is not set.
- `palette()`: use `view` for the Base colour, which is `role("background")` now. When the variable is set, use it for `AlternateBase` too.
- `writeScheme()`: use `view` as the background of `View`, and as its alternate when the variable is set.

This also removes the striped rows. Dolphin always paints them, but now in the same colour.

**`KATERIAL_OPENS_APPS`** (tracker row 111). A file manager opens other apps all day, and today they would inherit the skin:

- `launch.sh`, in `skin()`: when it is set, save the old values of `QT_PLUGIN_PATH`, `QT_STYLE_OVERRIDE`, `QT_QPA_PLATFORMTHEME`, `QT_QUICK_CONTROLS_STYLE`, `QML_IMPORT_PATH`, `KDE_KIRIGAMI_FORMS_STYLE`, `XDG_CONFIG_DIRS` and `XDG_DATA_DIRS` as `KATERIAL_OLD_<name>`, the way the basic look does for three of them.
- `KaterialStyle::polish(QApplication *)`: when it is set, put the first six back **inside the `QTimer::singleShot(0, …)` that is already there**, not directly. Dolphin calls `KStyleManager::initStyle()` after its app object exists, which may choose another style once `QT_STYLE_OVERRIDE` is gone; the timer runs after that. The loop itself is the one in `style/basic.h:21`: share it, do not copy it, and leave the basic look's own timing alone.
- **Do not put the two `XDG_` ones back inside Dolphin**: it reads them again later for icons and settings. An app that is opened then still sees our extra folders, which gives it thinner divider lines, and a normal Dolphin opened that way sizes its sidebar icons automatically. Neither is saved. Write that in tracker row 111.
- Also unset `KATERIAL_VIEW`, `KATERIAL_HIGHLIGHT` and `KATERIAL_OPENS_APPS` then, after `theme()` has read them. Else another skinned app that is opened from Dolphin gets Dolphin's colours.
- **Known limit:** Dolphin opens a new window (Ctrl+N) by running `dolphin --new-window`, so that window is the normal Dolphin until the skin is installed for it; after that, our command in `~/.local/bin` opens the skin. Do not work around it with `PATH`, which every terminal opened from Dolphin would inherit. Tell the user in step 13.
- Do it only for skins that set the variable. System Settings and others load Qt Quick pages later and need theirs.

**`compat.sh`:** Dolphin opens the home folder, which is empty in these tests, so a picture would prove nothing about files. (The file dialog shows it too, so its pictures will differ from "before" by these files.) In `prepare`, make `Documents`, `Music` and `Projects` and an empty `notes.txt`, `report.pdf`, `song.mp3` and `backup.zip` in `$home`. Then add `dolphin` to `all_apps` just before `file-dialog`, and in `case_default-apps` change `% file-dialog` to `% dolphin file-dialog`. Neither may count as an installed skin.

**Other tests:**

- `speed.sh`: add `dolphin` to its list of apps.
- `distro.sh`: every distro needs the packages for `dolphin` and `kdialog` in its list. `kdialog` is missing there since 0.7.0, so the file dialog cannot open in those tests (tracker row 120). Look the names up for each distro.
- `driver.cpp` cannot drag: its `move` never holds a button. Add `drag X1 Y1 X2 Y2`: press, five moves with `Qt::LeftButton` held, 30ms apart, then release. Add it to the list at the top of the file. It is for edges, columns, tabs and the selection rectangle.

**Passed when:**

- [x] `run.sh` opens Dolphin with today's skin, and `compat.sh`'s picture shows the files.
- [x] No stripes in Details, with the window active and not.
- [x] `APPS=dolphin src/tests/compat.sh no-kde-theme no-platform-theme` still shows the skin.
- [x] In the terminal panel (F4), `env | grep -E '^(QT_STYLE_OVERRIDE|QT_PLUGIN_PATH|QT_QPA_PLATFORMTHEME|QT_QUICK_CONTROLS_STYLE|QML_IMPORT_PATH|KDE_KIRIGAMI_FORMS_STYLE)='` prints what the shell that started it had, and nothing with `katerial-reskin` in it. (`drive.sh` sets `QT_PLUGIN_PATH` to its own folder, which is fine.) If Konsole's part is not installed, open a script that writes `env` to a file.
- [x] `drag` on the edge beside the sidebar changes its width.

### 3. Try these first

These decide how the later steps are done. Try each with the smallest possible change, and take it out again. Write what you saw in the last column, with "passed", "fallback" or "failed". **Go on when every row is passed or its fallback is. Stop and ask at the first one that failed.**

| # | Expected | Passed when | If not | Result |
|---|---|---|---|---|
| A | A file is drawn by `drawPrimitive(PE_PanelItemViewItem)` with a plain widget whose **parent** is `KItemListContainerViewport` | A `qWarning` in `drawPrimitive` prints exactly that for a selected and for a hovered file, in icons, compact and details | Test for the class higher up, at most three parents. Failed if there is no widget at all || **Passed.** Selected and hovered files are a `QWidget` whose parent is `KItemListContainerViewport`, in icons, compact and details. Other items come with no widget |
| B | Column titles reach `drawControl(CE_Header)`. The widget is the same as in A, but is **null while a title is dragged** | Printed for each column in Details, and once more without a widget during `drag` on a title | If only `CE_HeaderSection` and `CE_HeaderLabel` arrive, paint in those || **Passed.** `CE_Header` (also `CE_HeaderSection`, `CE_HeaderLabel`) for every column with that widget, and with no widget during `drag` |
| C | `DolphinView` shows a stylesheet background with 16px corners once it has `Qt::WA_StyledBackground` and an 8px layout margin | With a red background, the picture shows 8px of red on all four sides of the files, with round corners, in icons and details and in both halves of a split view | Install the event filter on it, fill a `roundedRect` at `QEvent::Paint` and return false. Same criterion || **Passed.** 8px of red with round corners on all four sides: icons, details, split view. The half not in use lets the card colour show through its files |
| D | A `dolphinrc` in `src/shared/config/` with `IconSize=-1` gives 20px sidebar icons and does not touch the normal Dolphin | All of the four checks in step 5 | Remove the file, leave the icons at 22px, and tell the user. **Never use another value** || **Passed.** 20px, one colour; `IconSize` stays out of the user's file and the normal Dolphin looks the same; a chosen 32 is kept; 32 in the file is used; nothing cut off in a small window |
| E | The status text gets its room from `PM_SplitterWidth` = 1, and a shape painted behind it is visible | "4 folders, 8 files" is complete, and a red pill filled at `QEvent::Paint` is visible around the text | Text: go on without and add a tracker row. Pill: check with `tree` what covers it; failed if it stays covered || **Passed.** Text is complete. The red pill was covered by the scroll area's viewport and its child; it shows with `DolphinStatusBar QScrollArea > QWidget` and `... > QWidget > QWidget` transparent too |
| F | A `DolphinTabPageSplitter` and the splitter in the toolbar stay aligned with `setHandleWidth(8)` | In a split view, the left edge of each path bar is at most 2px from the left edge of the card below it, by `tree` | Leave the toolbar's splitter as it is, and set only the one between the files || **Passed, after the scope was extended (user, 2026-12-28).** The splitters alone were not enough: KDE puts 9px (its layout margin) between the two path bars, and wide toolbar buttons push the left one. Fixed by setting that margin to 0 on the two halves (`isPathHalf`) and by the narrower buttons of step 4. By `tree` both path bars start at the edge of their card, 0px off, also at the default sidebar width and after closing and opening the split. The path bar follows the card, not the files 8px inside it |

Two helpers for `katerial.cpp`. Dolphin asks for some sizes without naming a widget, so the app itself has to be known:

```cpp
// ── Dolphin ──────────────────────────────────────────────────────────────────

/// Dolphin asks for some sizes and shapes without telling which widget they are for.
inline bool inDolphin() {
    static const bool is = QFileInfo(QCoreApplication::applicationFilePath()).fileName() == "dolphin";
    return is;
}

/// The files and the column titles are not widgets. They are drawn on the one that is in this class.
inline bool isFileArea(const QWidget *widget) {
    return widget && widget->parentWidget() && widget->parentWidget()->inherits("KItemListContainerViewport");
}
```

### 4. Toolbar

- `paintButton`: also use `paintToolbarButton` for tool buttons in a `QToolBar` when `inDolphin()`.
- `paintToolbarButton` only knows square icon buttons. Add two kinds, without changing the square one:
  - **With text**, such as Split, when `toolButtonStyle()` is not `Qt::ToolButtonIconOnly`: the shape is the whole button; icon 12px from the start, text 8px after it, 16px at the end. Draw it with `Qt::TextHideMnemonic`, and use `mirrored()` for right to left. Take the spacing from `paintPushButton`.
  - **With an arrow**, when `popupMode()` is `QToolButton::MenuButtonPopup`: the shape is the whole button; the icon is centred in the part before the arrow and `keyboard_arrow_down` at 18px in the arrow's part. Get the arrow's part from `subControlRect(CC_ToolButton, &option, SC_ToolButtonMenu, button)`, so that what is drawn matches what can be clicked. A button can have both text and arrow (Split, while the view is split).
- At rest there is no fill. Hover, press and keyboard focus stay as they are.
- `pixelMetric(PM_ToolBarExtensionExtent)`: also `moreButton` when `inDolphin()`.
- Stylesheet, in a new last section "DOLPHIN" of `theme.qss.in`:

```css
/* DOLPHIN: files, column titles, tabs, status and toolbar buttons are painted by style/katerial.cpp */
DolphinMainWindow > QToolBar { background: transparent; border: none; padding: 8px 0; spacing: 2px; }
DolphinMainWindow > QToolBar::separator { background: transparent; width: 12px; }
DolphinMainWindow > QToolBar > QToolButton { background: transparent; min-height: 24px; max-height: 24px; padding: 8px 10px; }
DolphinMainWindow > QToolBar #qt_toolbar_ext_button { min-width: 24px; max-width: 24px; padding: 0; }
DolphinMainWindow QSplitter::handle { background: transparent; image: none; }
DolphinMainWindow::separator { background: transparent; width: 8px; height: 8px; }
```

- In `polish`, `setHandleWidth(8)` for the `QSplitter` in the toolbar, as far as F passed. The stylesheet has no effect on that width.

**Passed when:**

- [x] By `tree`: every button is 40px high, and one with only an icon is 40 to 42px wide. If not, change the padding, not the painting.
- [x] No fill at rest and no lines. Hover, press, keyboard focus and disabled can all be told apart.
- [x] A click on the view button's arrow opens its menu, and one on its icon does what it does in the normal Dolphin. The same for Split while the view is split.
- [x] "Empty Trash" in the wastebin, beside the path, is a flat button and not cut off.
- [x] The toolbar of the file dialog is the same as before.
 The section goes in the shared file and not in the skin's folder, because `run.sh` sets no rules of its own and Dolphin's parts (`KUrlNavigator`, places) are shared already.

### 5. Sidebar icons

`src/shared/config/dolphinrc`:

```ini
# Read by the skinned Dolphin only; see launch.sh. -1 is "automatic", which the skin makes 20px.
# Do not write another value: Dolphin would save -1 to the user's own settings, and their normal Dolphin would change too.
[PlacesPanel]
IconSize=-1
```

Why this is safe on paper: Dolphin saves the size every time it sets it, and turns 0 into -1 while saving (`placespanel.cpp:60`). KDE only writes values that differ from the one it loaded, so -1 stays out of the user's file and 0 would not. A size the user chose themselves is in their own file, which wins.

KDE's list of places also saves its own "resize automatically" switch in that file. The normal Dolphin sets that one again each time it starts, so a difference there is harmless.

**Passed when,** with one home folder from `fresh` for each line:

- [x] Open the normal Dolphin, then the skinned one, then the normal one again. `IconSize` is not in `[PlacesPanel]` of `$HOME/.config/dolphinrc`, and the two pictures of the normal one have the same sidebar.
- [x] The icons are 20px, one colour, and in line with the headings. No row is cut off or covered by the scrollbar, also in a small window.
- [x] Right click on the sidebar, Icon Size: a chosen size is used, and is still there after opening it again.
- [x] With `IconSize=32` in the user's file, the icons are 32px.

While there is a list of places, the skin also gives 20 to every other part that asks for a small icon size without naming its widget. In Dolphin that is the media buttons in the information panel and a menu with zoom buttons. Look at both; 20px is fine, a cut-off icon is not.

### 6. Cards and space

In `polish(QWidget *)`:

- `DolphinMainWindow`: `setContentsMargins(8, 0, 8, 8)`.
- `DolphinView`: `setAttribute(Qt::WA_StyledBackground)`, and `layout()->setContentsMargins(8, 8, 8, 8)`. If C needed its fallback, use that.
- `DolphinTabPageSplitter`: `setHandleWidth(8)`.

```css
DolphinView { background: @surface_container_lowest@; border: none; border-radius: 16px; }
DolphinTabWidget::pane { padding-top: 0; }
```

The margin is there so that the square area with the files stays clear of the round corners. Scrollbars land inside the card too.

Dolphin also uses this list in its Folders panel. That one is not in a `DolphinView`, so it keeps the panel's colour.

**Passed when:**

- [x] Icons, compact, details, split view, and each of the panels: every card has round corners, 8px apart, with the same top and bottom edges.
- [x] The spaces beside the sidebar and between split views can still be dragged, and a double click between split views makes them equal.
- [x] In a split view the half in use can be told from the other by its path chips, which KDE dims.
- [x] With the menu bar shown (Ctrl+M) and with the path bar above the files instead of in the toolbar (Settings, Location bar), nothing touches an edge.
- [x] No lines and no dots between parts.

### 7. Files

In `drawPrimitive`, before the part for the file dialog's places:

```cpp
if (element == PE_PanelItemViewItem && isFileArea(widget)) return paintFile(option, painter);
if (element == PE_FrameFocusRect && isFileArea(widget)) return paintFileFocus(option, painter);
```

```cpp
/// 1px above and below leaves 2px between two rows. Never rounder than a pill.
static QPainterPath fileShape(const QStyleOption *option, qreal inset = 0) {
    const QRectF rect = QRectF(option->rect).adjusted(inset, 1 + inset, -inset, -1 - inset);
    const qreal radius = 8; // the user asked for the same corners when hovered and selected
    return roundedRect(rect, qMin(radius, rect.height() / 2));
}

// Dolphin: it draws a selected file first, and then the hover on top of it, which it fades itself.
static void paintFile(const QStyleOption *option, QPainter *painter) {
    const bool selected = option->state.testFlag(State_Selected), hovered = option->state.testFlag(State_MouseOver);
    if (!selected && !hovered) return; // only the current file: see paintFileFocus
    QColor fill = (*theme())(!hovered ? "secondary_container" : selected ? "on_secondary_container" : "surface_container_high");
    if (hovered && selected) fill.setAlphaF(0.08);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->fillPath(fileShape(option), fill);
    painter->restore();
}

// The current file, which the arrow keys start from. A faint line unless it is also selected.
static void paintFileFocus(const QStyleOption *option, QPainter *painter) {
    const bool selected = option->state.testFlag(State_Selected);
    const qreal width = selected ? 2 : 1;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->strokePath(fileShape(option, width / 2), QPen((*theme())(selected ? "primary" : "outline_variant"), width));
    painter->restore();
}
```

Also:

- **Arrow of a folder in Details**: `PE_IndicatorBranch` with no widget, when `inDolphin()`. Draw nothing without `State_Children`; else `keyboard_arrow_down` when `State_Open`, `chevron_right` or, right to left, `chevron_left` when not, at 18px in `on_surface_variant`.
- **Selection rectangle**: override `drawControl` for `CE_RubberBand` when `inDolphin()`: 4px corners, `primary` at 12%, and a 1px `primary` line.
- **The "+" and "−" on a hovered file**: in `icons.txt`, `emblem-added = add_circle` and `emblem-remove = do_not_disturb_on`.
- The new symbols of this step and of steps 8 and 11 stay empty until the font is cut again; see step 11 for how. Do it now and once more at the end.
- **Renaming in place**: `KItemListRoleEditor` is a text box that is exactly as large as the name, so our normal padding cuts it off. Give it `padding: 0; border: none; border-radius: 4px;`, also with `:focus`.

- **Groups** (View, Show in Groups): Dolphin draws the names and a very faint line itself and asks the style for nothing. Leave them; the line is the one exception to "no lines".

**Passed when,** in icons, compact and details, light and dark:

- [x] Nothing has a fill at rest.
- [x] Selected and in use: `secondary_container` with a 2px outline. Selected with others: the same without outline. The current one, not selected: only a 1px faint outline. Measured with a colour picker on the picture, not by eye.
- [ ] Hover fades in and out. Hover on a selected file is slightly different from selected. *(Hover and hover on a selected file were seen; the fade itself was not.)*
- [x] Three selected rows below each other are three shapes with 2px between.
- [x] After selecting, unselecting and scrolling, no traces of old shapes are left.
- [x] Renaming shows the whole name, also a long one in two lines.
- [x] A picture as a file at the largest zoom does not stick out of the round corners. If it does, use 8px for both radii there and tell the user.
- [x] `scale-1.5` and `scale-2`: Dolphin keeps the hover as a small picture without the display's scale, so its edge may be soft. That is Dolphin's, not ours.

### 8. Column titles

In the new `drawControl`, for `CE_Header` when `isFileArea(widget)`, and also when `inDolphin()` and there is no widget: that is the picture of a title while it is dragged. The option is a `QStyleOptionHeader`:

1. Fill the whole rect with `surface_container_lowest`. Files scroll behind it, so it cannot be transparent.
2. An empty text is only the space beside the columns: stop there.
3. Hovered or pressed: `on_surface` at 8% or 12% behind the text, 8px corners, 2px inside the rect.
4. Text in `on_surface_variant`, weight 500, shortened with "…", starting 6px into the column. Dolphin starts the text of the cells there too (half of `columnPadding`).
5. `sortIndicator` other than `None`: `arrow_upward` or `arrow_downward` at 16px in `primary`, 4px after the text. Compare with Dolphin without the skin which one means ascending; Dolphin sets `SortDown` for ascending.
6. Only while hovered: a 1px line, 16px high, in `outline_variant` at the end, where the column can be resized.

`mirrored()` turns around the whole widget, not one column. Use `QStyle::visualRect(option->direction, option->rect, …)` here instead.

When `inDolphin()` and there is no widget: `sizeFromContents(CT_HeaderSection)` returns a height of 36, and `pixelMetric(PM_HeaderMargin)` returns 14. Dolphin makes a column as wide as its title plus twice that, which leaves room for the arrow.

**Passed when:**

- [x] Every title is whole at its automatic width, also the sorted one with its arrow, also in German.
- [x] The titles start above the text of their column, and files scroll behind them without showing through.

- [x] In Arabic all of it is mirrored.
- [x] Click sorts, a second click turns it around, dragging a title moves the column and it looks the same meanwhile, dragging its edge resizes it, right click chooses columns.

### 9. Tabs

`paintTabs` stays as it is for all other bars. For `bar->inherits("DolphinTabBar")`:

- Icon: `bar->tabIcon(index)` with `drawIcon`, 18px, instead of a symbol by name.
- Colours: `surface_container` at rest with `on_surface_variant`, and `secondary_container` with `on_secondary_container` for the active one. Shapes and motion as they are.
- Text: from 8px after the icon to 4px before `bar->tabButton(index, …)`, and shortened with `elidedText` and `bar->elideMode()`.
- `fitTabs`: return at once for `DolphinTabWidget`. Its tabs shrink and scroll by themselves, and icons without names would all look alike.
- Close button: `PE_IndicatorTabClose` when `inDolphin()`: `close` at 16px in `on_surface_variant`; hovered, a 24px circle in `on_surface` at 8%. `PM_TabCloseIndicatorWidth` and `PM_TabCloseIndicatorHeight` are 24 there.

```css
DolphinTabWidget::tab-bar { alignment: left; }
DolphinTabBar::tab { padding: 9px 12px; }
```

**Passed when:**

- [x] By `tree`, the bar's tabs are 36px high, give or take 2.
- [x] One, three and fifteen tabs; long names; active, hovered, and a tab next to the active one.
- [x] Close with the button and the middle mouse button, move by dragging, double click beside the tabs. While a tab is being dragged, Qt draws it itself and it may look plainer.
- [x] All three tab styles in Dolphin's settings.
- [x] The tabs of System Settings, Wi-Fi and Volume Control have not changed.

### 10. Status text

Dolphin has a small one that floats over the files (the default) and a full one below them.

- **Shortened text**: Dolphin adds three times a margin but only makes room for two, and that margin grows with the style's splitter. `pixelMetric(PM_SplitterWidth)` for a `DolphinStatusBar` returns 1, which makes the margin 4px and the text fit. Only for that class: the file dialog's splitter needs its width.
- **Pill**: install the event filter on it. At `QEvent::Paint`, when it is the small one and has text, fill a pill of `width()` by `minimumHeight()` in `surface_container_high` and return true. It can be higher than its text while the filter is open, hence `minimumHeight()`. The text is a child and paints itself.
- Its text sits in a `QScrollArea`, and the skin gives all of those the window's colour, which would hide the pill. In the stylesheet: `DolphinStatusBar QScrollArea { background: transparent; }`.
- **Position**: Dolphin puts it in the corner, over the card's round corner. At `QEvent::Move` and `QEvent::Resize`, when `x()` is 0, move it 8px right and 8px up. Right to left: when its right edge is at or past its parent's, move it 8px up and so that its right edge is 8px inside. After the move the condition is false, so it does not repeat.
- **Full one**: `PE_PanelStatusBar` draws nothing for this class.
- To tell them apart, use the parent's layout: `layout()->indexOf(bar)` is -1 for the small one.

**Passed when:**

- [x] The text is complete, also in German, in Arabic, with font size 16 and with a file selected.
- [x] It is 8px from the edges of the card, on the left, and on the right in Arabic.
- [ ] It does not cover the last row when scrolled to the end, also with a horizontal scrollbar, the filter (Ctrl+I) and the selection bar open. *(Not tested with a horizontal scrollbar; the rest was.)*
- [ ] A large folder: the progress and the stop button work. *(Not tested.)*
- [x] Settings, Status bar: full width, with zoom slider and free space. Off: nothing is left.

### 11. Panels, search and selection mode

- **Information panel**: `InformationPanel` gets `Qt::WA_StyledBackground`, a layout margin of 16px, and `background: @surface_container_low@; border-radius: 17px;`. Hide its line as the file dialog does, with `QFrame[frameShape="4"]` inside it. Its details are in a `QScrollArea`: give that and what is in it a transparent background, or it is a darker square inside the card.
- **Folders panel**: the same card, with an 8px margin. **Terminal**: leave it, the colours are Konsole's.
- **Unlocked panels** (View, Lock Layout off) show a title bar: `QDockWidget::title` without background, 8px padding.
- **Search filters**: `Search::ChipBase` draws its frame with `PE_FrameLineEdit`. In `drawPrimitive`, for that class: 8px corners, `secondary_container`. In the stylesheet a class like that is written `Search--ChipBase`.
- **Selection mode**: `SelectionMode::TopBar` and `SelectionMode::BottomBar` are filled by Dolphin with a mixed colour, again after every change of colours. In `polish` and at `QEvent::PaletteChange`, turn `autoFillBackground` off if it is on, and set `Qt::WA_StyledBackground`; do the same for the label in the top one. Then `background: @surface_container_high@; border-radius: 16px;`, a transparent `QScrollArea` inside, and 8px of space to the files. Our buttons and texts already have the right colours for that background. The buttons at the bottom: 40px high, 8px apart, painted by `paintToolbarButton`, although they are not in a toolbar. Some of them are `QPushButton`s, which `paintPushButton` already paints. Look at their positions with `tree` before changing anything.
- **The red bar for acting as an administrator**: leave it. It is a warning.
- **Coloured folders** (tracker row 121): right click on a folder offers colours, but with our icons all of them, and every folder that already has one, look like a normal folder. KDE shortens `folder-red` to `folder` before it looks in Breeze. Let the colour column of `files.txt` also take a fixed colour (`#rrggbb`), and add the coloured folders of `/usr/share/icons/breeze/places/64/` with the colour they have there, in all three colour choices. At 20px they must keep their colour, unlike the other folders.
- **Icons still from Breeze**: open each menu once, and add what has no Material version to `icons.txt`. Known so far:

```
tab-detach = open_in_new
tab-close = tab_close
tab-close-other = tab_close_right
tab-duplicate = tab_duplicate
view-group = category
view-sort-ascending = sort
edit-select-invert = flip
```

Do not add names that are not in Breeze. Then cut the font again, as in [step 2 of the file dialog plan](file-dialog.md#2-make-the-symbol-font). The number of symbols must be higher than 290, which it is now.

**Passed when:**

- [ ] Every part above has been looked at in dark and light, with no square of another colour inside a card. *(Not in dark: the filter bar. The Terminal was seen in light only.)*
- [ ] The colour buttons in a folder's menu can be told apart, and a folder that gets a colour shows it, in the files and in the sidebar. *(Seen in the menu and the files; not in the sidebar.)*
- [ ] No icon is empty, and no menu mixes Breeze's icons with ours, except for logos of apps. *(Most menus were opened, not every submenu. Left: "Compress", "Extract" and "Administrative Actions" in the list on the Context Menu page of the settings.)*
- [x] Selection mode in a small window: the buttons that do not fit are in the menu at the end, and none is cut off.

### 12. Settings window

- `paintTabs`, `fitTabs` and the push buttons remove every `&`, so "Folders && Tabs" becomes "Folders  Tabs" (tracker row 118). Write one helper that turns `&&` into `&` and removes a single `&`, and use it wherever `.remove('&')` is now (seven places). Names in `tabIcons` do not change. `Qt::TextHideMnemonic` does this by itself.
- One radio button is overlapped and a list is cut off at the bottom (tracker row 119). *(Found: the page is higher than a short window, so Qt squeezed its rows. It scrolls now, see `makeTabScrollable`.)* Find the cause with `tree`; most likely a height that Dolphin or our `min-height` fixes. Fix it for that window only.

**Passed (2026-12-29):** every page and tab of it was opened, no name lost its "&", and no control is covered or cut off at the size it opens with. Rows 118 and 119 are done then.

### 13. Show the user, and wait

Go through "The look" at the top first and compare every row of its two tables with your pictures. Then give the user pictures of icons, details, tabs, split view and the menu, dark and light, and this:

```sh
src/skins/dolphin/run.sh
```

It opens beside their normal Dolphin and changes nothing about its look. Both save to the same settings, so a view, panel or remembered tab changed in one is also changed in the other. A new window from its menu is still the normal Dolphin. For the file dialog they asked for several changes at this point, so do this before the long tests.

Ask them two things: whether the faint outline on the current file bothers them, since Dolphin already puts it on the first file of a folder; and whether the status pill or Dolphin's full bar is nicer. **Then stop until they answer.**

**The user's answer (2026-12-29):** it looks fine. Two-tone folders, more colour behind the files and a stronger selection were tried in a copy and not wanted. Selected files keep the corners of hovered ones. The outline on the current file and the small status text stay, as nothing else was asked for.

### 14. Check that it still works

With `drive.sh` and a home folder from `fresh`. Never delete, move or empty the wastebin outside it. For each line, also check the result on disk with `ls` and not only the picture. What the driver cannot do is marked **(user)**: give the user those as a short list, and do not write that they were tested until they say so.

- [x] Open a folder by double click, Enter, a chip, the arrow between chips, and the sidebar. Back, forward, up.
- [ ] Copy, cut, paste, rename (one and several), new folder, move to wastebin, restore, undo. *(Not tested: Restore from inside the wastebin; undo brings a file back.)*
- [x] Drag a rectangle around files.
- [ ] **(user)** Drag a file onto a folder, a tab, a chip and the sidebar. Ctrl and Shift click.
- [ ] Arrow keys, Home, End, typing the start of a name, Tab through every part, and the current file is always visible. *(Not tested: Tab through every part.)*
- [ ] Icons, compact, details; zoom with `Ctrl++` and `Ctrl+-`; sorting; groups; hidden files; previews; fold out a folder in Details. *(Not tested: groups.)*
- [ ] Search, with a filter; Ctrl+I; Ctrl+L. *(Not tested: a chosen search filter.)*
- [ ] F3 split, F4 terminal, F7 folders, F11 information, F9 places; drag their edges; close and open again: sizes are kept. *(The sidebar and the split view were dragged and reopened; not every panel.)*
- [ ] Selection mode: copy, move, delete, and leaving it. *(Copy and Move to Wastebin work. Not tested: moving to another folder.)*
- [ ] Open a text file: the app that opens has **its normal look**. Open System Settings from it with the skin: it looks the same as when opened by its own script (step 2). *(The opened app has no style of ours in its variables. System Settings was not opened from Dolphin.)*
- [x] Afterwards the normal `dolphin` with the same home folder looks as it did before.
- [x] `speed.sh`: Dolphin starts at most 40ms later than the normal one and uses at most 10 MB more. The other apps start within 10% or 30ms of `before/speed.txt`, whichever is more. *(Dolphin: 3 ms and 3 MB more. The others are within the limit; System Settings is slow in this test as before, see tracker row 122.)*
- [ ] **(user)** A folder with 5000 files scrolls as smoothly as in the normal Dolphin: `mkdir /tmp/many && touch /tmp/many/{1..5000}.txt`.

Then the scripts:

```sh
APPS=dolphin src/tests/compat.sh normal shell-colours light switch large-fonts german arabic no-animations
APPS=dolphin src/tests/compat.sh scale-1.25 scale-1.5 scale-2 x11 other-icons kde-file-colours single-file-colour no-file-icons crash
APPS=dolphin src/tests/compat.sh no-kde-theme no-platform-theme gnome urdu
src/tests/compat.sh normal shell-colours light arabic
src/tests/compat.sh basic basic-light basic-crash default-apps
src/tests/install_test.sh
```

- Every line says `ok`, and you looked at every picture.
- The other apps look as in `src/build/before/`. Compare pair by pair; System Monitor's charts, clocks and lists of networks may differ, nothing else.
- `switch` only opens Dolphin's first view. Do it once more by hand with files selected, tabs open and the information panel shown, by copying that case's wrapper: every colour changes, and no part keeps the old one.
- `basic*` and `install_test.sh` must give the same results as before; compare with `before/install.txt`. They prove that Dolphin is still offered with the basic look and did not become a skin on its own.
- In a small window (step 1), nothing is cut off except what scrolls, and the toolbar ends in three dots when its buttons do not fit.

### 15. Update the docs

- [BUG TRACKER.md](../../BUG%20TRACKER.md): rows 111 and 117 to 121, with the names of the tests. New problems get their own row.
- [README.md](../../README.md): row 7 as row 16 is now, `Done, not a default | src/skins/dolphin/run.sh | dolphin; only opens with its script`. Count 8 of 16, version 0.8.0. The basic look still lists Dolphin.
- [compatibility](../compatibility.md): only what you looked at.
- This file: the status, the results of step 3, and what was changed after the user looked.
- [CONTRIBUTING.md](../../CONTRIBUTING.md): one line for `KATERIAL_VIEW` and `KATERIAL_OPENS_APPS`, and one for `drag`.
- No new screenshots in the README without the user's OK: the sidebar shows real drives.

## Done when

All of these, and not before:

1. Every row in step 3 has a result, and none is "failed".
2. Every "Passed when" box is ticked, or it is in a list of what is left, with the reason. Boxes marked **(user)** are listed as not tested until the user has done them.
3. The user has seen it (step 13), and their changes are in.
4. All scripts in step 14 pass, and the other apps look as before.
5. `find src/skins/dolphin -type f` prints only `run.sh`; `dolphin` is still in `basic.txt`; nothing was installed. (Until the user asked for more, see the end.)
6. No line made only for testing is left: `git diff` has no new `qWarning`.
7. The docs of step 15 are updated.

## Do not

| Do not | Because |
|---|---|
| Call `setIconSize` on the sidebar, or use `IconSize=0` | Dolphin saves it at once, and the user's normal Dolphin changes too |
| Add an `app.desktop`, or take Dolphin out of `basic.txt` | New installs would switch the skin on, or the basic look would lose Dolphin |
| Leave out `--new-window` | With one of Dolphin's settings, the folder opens in a normal Dolphin that is already running |
| Animate the corners of files with `Animator` | Files are not widgets, and each is drawn at the same position of its own, so they would share one value. Every frame would also redraw all files |
| Put the space around the files on `KItemListContainer` | Dolphin takes its frame away again (`dolphinview.cpp:1062`), and tooltips count from its corner. The margin belongs to `DolphinView` |
| Restore the variables directly in `polish(QApplication *)` | KDE looks at the style once more after that, see step 2 |
| Draw outside `option->rect` for a file | Dolphin only redraws that part, so traces stay behind |
| Move the icon or the name in a tile | Dolphin has 2px fixed around them, and uses the same numbers for clicks and renaming |
| Give the inner file area round corners | It is one square picture. The card around it has the corners |
| Style files, column titles or the selection rectangle in the stylesheet | They are not widgets, so it does not reach them |
| Make the header transparent | Files scroll behind it |
| Change `paintToolbarButton`, `paintTabs` or `paintCrumb` for everyone | The file dialog and the other skins use them, and the user approved those |

## Making it the default

**Done on 2026-12-29, when the user asked for it.** Someone who installed the skins earlier keeps their choice, and switches Dolphin on in the settings page.

- `app.desktop` was added and Dolphin left `basic.txt`. `install_test.sh` now tests the basic look with Discover, and `basic-crash` in `compat.sh` with Ark.
- Someone who has the basic look on for Dolphin had `dolphin` left in their settings: `install.sh` takes it out in an update. Their Dolphin is then normal until they switch the skin on.
- New windows opened from Dolphin go through our command and keep the skin.
- "Show in folder" in browsers starts Dolphin through D-Bus (`org.freedesktop.FileManager1`), and Plasma may keep one ready with `plasma-dolphin.service`. That service has no skin, but it opens its windows with the `dolphin` command, so they do get the skin (tested 2026-12-29). When Nautilus is installed too, it may answer instead, and that stays so: the user does not want the skin to change it.
- Folders open through the menu entry that `menu.sh` makes, so the user's default file manager itself does not have to change.
