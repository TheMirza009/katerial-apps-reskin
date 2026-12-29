# Ark skin

Status: **done on 2026-12-29**, in version 0.9.0. Written the same day for Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12. It started from a patch with a test of the look, which is now part of the code; the patch itself is only in git (`d31989f`). Below is the plan as it was written.

## What changed after the plan

The user asked for these while trying the skin:

- Menus, also Dolphin's: a Material symbol for each entry, and submenus in a lighter colour, 4px from their menu, without an outline.
- Ark's settings: the icon of the chosen page fills in, and the highlight glides to it.
- Dolphin's three dots menu shows the buttons that do not fit.
- Dolphin's settings look like Ark's, and its Properties window like Wayfinder's.
- Archives have the colour of the wallpaper instead of grey, and an app that is installed later gets its skin by itself.

## Not tested

- Dragging files out of Ark, renaming, and the question when a file already exists.
- Ark's own Properties window, "Advanced Options", the open list of languages, and opened dropdown lists.
- rar archives. Only zip and 7z were compared with the normal Ark.
- Large fonts outside the main window.
- Submenus with a real mouse, and submenus that open to the left on a real desktop.
- Speed: start time and memory were not measured, as the computer was busy (`src/tests/speed.sh` includes Ark now).
- Other distros, and real Plasma and GNOME sessions.

Open bugs are in the [BUG TRACKER.md](../../BUG%20TRACKER.md): rows 156, 168, 173 and 180.

## Goal

Ark gets a skin of its own, like Dolphin's: `src/skins/ark/`, offered by the installer and on the settings page. It then leaves the basic look.

## Rules

- Only the look changes. Every button, menu, shortcut and setting of Ark keeps working.
- The other skins must look the same as before. The patch changes `isMainToolbar` and `drawPrimitive`, which they share.
- Test only in throwaway home folders, with archives made there. Never run `install.sh` on the real system, and never change the user's default apps.
- No git commands that change anything. The user commits.
- Add every bug to [BUG TRACKER.md](../../BUG%20TRACKER.md) right away.

## The look

The test, next to the normal Ark and the basic look, is in `src/build/pictures/ark-test/` (`compare.png`, `more.png`; not in git, so only on the user's computer).

| Part | Look |
|---|---|
| Toolbar | As Dolphin's: flat buttons, Material icons, no line below it |
| List of files | A card with 16px corners in `surface_container_lowest`, 36px rows, no stripes and no lines |
| Chosen row and row under the mouse | One shape across the whole row, 8px corners, the same for both. The user corrected Dolphin twice on this: the corners must not change on selection, and 12px was too round |
| Side panel | A card with 17px corners in `surface_container_low`, 8px from the list |

## Known problems in the patch

1. The right end of a chosen or hovered row has square corners. The shape is as wide as the viewport, but the row ends earlier, so the end is cut off.
2. The chosen row has a faint gradient. Something is still painted on top of it; find out what, instead of covering it.
3. `isMainToolbar` now accepts every `KXmlGuiWindow`. Limit it to Ark, or show that no other skinned app changes.
4. Right to left was not tried in `paintWholeRow`.
5. `MainWindow` is also the class name of other apps, and the rules in `theme.qss.in` use `QMainWindow`. That is fine as long as they stay in Ark's own folder.

Never looked at: menus, the Extract window, the window for a new archive, Ark's settings, the password question, the search bar, the preview window, the start page without an archive, the progress bar, comments of an archive, a damaged archive, and dragging files.

## Steps

Start a step only when the one before it passes.

### 1. Before pictures

Run these before any change, and keep the pictures in a folder of their own:

```sh
PICTURES="$PWD/src/build/before-ark" src/tests/compat.sh normal shell-colours arabic
src/tests/install_test.sh
```

Passed when: every line says `ok`, and there is a picture of every skinned app.

### 2. Apply the patch

```sh
patch -p1 --dry-run < Docs/plans/ark.patch
patch -p1 < Docs/plans/ark.patch
chmod +x src/skins/ark/run.sh
```

Passed when: the skin builds, and Ark opens with the look of `compare.png`.

### 3. Fix the known problems

Passed when: in a picture zoomed in, a chosen and a hovered row have the same 8px corners at all four ends in one even colour, also in Arabic, with a scrollbar, and with the columns wider than the window.

### 4. Look at every other part

Open each part in the "never looked at" list above, dark and light. Use `drive.sh`; menus need `KATERIAL_TEST_PLATFORM=xcb`.

Passed when: you looked at a picture of each, nothing is cut off, overlaps or has KDE's old look, and what could not be opened is listed.

### 5. Check that it still works

On archives in a throwaway home folder, and by looking at the files on disk: open, extract all, extract chosen files, add files, remove a file, make a new archive, open one with a password, search. Do it for zip and 7z.

Passed when: the results are the same as with the normal Ark. An app opened from Ark must not get the skin (`KATERIAL_OPENS_APPS`).

### 6. Show the user, and stop

Give them the pictures, `src/skins/ark/run.sh <archive>` to try it, and a list of what is not finished. **Wait for their answer before step 7.**

### 7. Installer and settings page

- Add `src/skins/ark/app.desktop` with `Exec=ark` and Ark's own icon, in the form of the others.
- Take Ark out of `src/shared/basic.txt`. `install.sh` then takes it out of the saved basic list in an update.
- `compat.sh`: add `ark` to `all_apps`, with an archive in the test's home folder. `basic-crash` uses Ark: change it to another app, such as `kinfocenter`.
- `install_test.sh`: add `ark` to the lists of chosen apps. The basic look test chooses everything "without Ark", checks that Ark stays normal, and tests an old setting with `dolphin,ark`: change all of these to other apps.

### 8. Test everything

```sh
src/tests/install_test.sh
APPS=ark src/tests/compat.sh
src/tests/compat.sh normal shell-colours arabic default-apps basic basic-light basic-crash
```

Passed when: everything says `ok`, every picture was looked at, and the other apps look as in step 1. Networks, clocks and charts may differ.

### 9. Docs

- [README.md](../../README.md): Ark's row, 9 of 16 apps, version 0.9.0, Ark out of the basic look's list, and another app in the `--basic ark` example. "Switch on what is new" also names Ark (0.9.0).
- [BUG TRACKER.md](../../BUG%20TRACKER.md): row 142 and all bugs found. [compatibility](../compatibility.md): ten apps without a skin become nine, and only what was tested.
- This file: the status, and what was not tested. Then `ark.patch` can go.

## Done when

1. Every "Passed when" above is met, or is in a list of what is left with the reason.
2. The user has seen it and their changes are in.
3. A new install with Enter opens Ark with the skin, and switching it off gives the normal Ark back.
4. The other skins look as before.
5. Nothing was installed or changed on the user's own system, and `git diff` has no lines made only for testing.
