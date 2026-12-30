# Plan: Material icons for files and folders

Status: **implemented in the project, waiting for the user to check it. Not installed.** Written 2026-12-28 for KDE Frameworks 6.32 and Qt 6.12.

## Asked for

- Common file types get Material icons.
- A setting to use them or not.
- A setting for their colours: from the theme (preferred), KDE's own, or one colour.
- Nothing changes in the installed copy until the user runs `install.sh`.

## Settings

A new section "File icons" on the Material Reskin page, saved in `katerialreskinrc`:

| Setting | Key in `[Icons]` | Values | Default |
|---|---|---|---|
| Material icons | `Files` | `true`, `false` | `true` |
| Colours | `FileColours` | `theme`, `kde`, `single` | `theme` |

They count for apps that open with a skin. The basic look keeps the user's icon theme, as it promises to change only shapes and colours. When the setting is off, everything is as it was before this plan.

## How

- `icons/files.txt` lists the file types: `KDE icon names = symbol role #colour`. The role is used for `theme`, the colour (Breeze's own for that type) for `kde`.
- `draw_icons` makes one more icon theme for each choice of colours. The style picks the theme when the app starts.
- The theme's colours are KDE's own classes inside the SVG files, so KDE recolours the icons when the wallpaper, light or dark changes:

| Role | Colour | Used for |
|---|---|---|
| `Accent` | primary | folders, documents, spreadsheets, web pages |
| `NeutralText` | tertiary | pictures, video, music, fonts |
| `NegativeText` | error | PDF, presentations |
| `Text` | on surface, 75% | text, code, archives, programs, the rest |

## Grilling

**1. Does KDE find the right icon?** KDE shortens a name inside one icon theme before it tries the next: `folder-new` becomes `folder`, `message-new` becomes `message-x-generic`.
- A second theme on top of ours would turn those buttons into file icons. So each theme holds the symbols *and* the file icons, and full names win.
- `image-crop` or `text-wrap` would still become a picture or text icon, because `image-x-generic` and `text-x-generic` now exist. So those KDE icons get symbols of their own in `icons.txt`.
- Unknown types ask the system's list of file types for a general icon, such as `x-office-document`. So there is no `application-x-generic`, which would catch `application-menu` too.
- Check: a script looks up every Breeze file icon and every known file type, and lists what still comes from Breeze.

**2. Does the sidebar stay as approved?** It asks for the same names as the list (`folder-music`), and the style cannot tell them apart when the icon is drawn.
- The sidebar is 20px and the list is not, so the themes have a folder for exactly 20px with the plain symbols.
- KDE asks for a 16px icon as 20px when the display scale is 1.25. So the folders also exist for scales 2 and 3, which KDE tries first.
- Left over: the list also gets plain folders when it is zoomed to exactly 20px, and the sidebar can get coloured ones when a size is chosen for it by hand.

**3. Is it still readable, and does it break other parts?**
- Colours on a chosen row: KDE paints these classes in the row's text colour, but not the fixed `kde` colours. Check in pictures, dark and light.
- Buttons recolour icons to match their text, and find ours by the folder name `/KaterialReskin/`. That check must accept the new themes too, or a filled button gets a blue folder on blue.
- A music folder with a note as its icon looks like a song. So special folders are a folder with the symbol cut out of it.
- Every app shares these themes. Take pictures of all seven, not only the dialog.
- `launch.sh` writes the user's own icon theme into `index.theme`; it must do so for each theme.

## Found while building

- `.docx` and `.xlsx` kept Breeze's icon: KDE shortens names at dashes, not at dots. Their full names are in the list now.
- A settings group must not outlive its `KConfig`: "KDE's own" sometimes gave the theme's colours.
- The cut-out symbol of a folder must run in the other direction, or KDE fills it.
- The new section moved the default apps out of view, so `install_test.sh` scrolls to them first.
- KDE's yellow (archives, books) is pale on a light background. That is KDE's own colour, so it stays.

## Steps

1. `files.txt`, `draw_icons.cpp`, `CMakeLists.txt`, `index.theme`, `launch.sh`, the font. Check: the lookup script.
2. The style and the setting. Check: pictures of each choice, dark and light, scales 1.25 and 2.
3. The page. Check: save each choice in the skinned and the normal page; `install_test.sh`.
4. `compat.sh` for all apps, then the docs, the tracker and the version.
