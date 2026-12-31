# Contributing

## Rules

- Never change the apps, KDE's installed files, or anyone's settings or default apps. The skin only lives inside the app it opens.
- Keep changes small. Everything in `src/shared/` is used by all apps, so check the other apps after changing it.
- Follow the Material 3 Expressive specs: a card per section, 16px medium section titles with space below, outlined text fields, space instead of divider lines, and the main button on the far right.
- Start new source files with `SPDX-License-Identifier: GPL-3.0-or-later`.

## Adding an app

1. Copy `src/skins/bluetooth/run.sh` and `app.desktop` to a new folder in `src/skins/`. Change the command in both, and the name and icon in `app.desktop`: the installer and the Material Reskin page use them.
2. Add a `theme.qss.in` there only if the app needs its own rules.
3. Take the app out of `src/shared/basic.txt`, if it is there.
   A skin without an `app.desktop` is not offered anywhere and only opens with its `run.sh`.
   `X-Katerial-DBus=<name>` in it makes the skin also answer that D-Bus service while it is switched on, with its `service.sh`. The file dialog has only this and no `Exec`.
   Two variables that a `run.sh` can set: `KATERIAL_VIEW` names the colour behind lists when they are not the window's colour (they get no stripes then), and `KATERIAL_OPENS_APPS=yes` is for an app that opens other apps, which must not get the skin.
   When a Qt Quick app needs parts that would change other skins, give it its own in `controls/<style name>/`, as `src/skins/haruna/` does. Its `qmldir` imports `Katerial`, so everything that is not in it comes from the shared parts. Add the style's name to `styles` in `src/shared/style/CMakeLists.txt`, and load each part once in `controls/check.qml`: if one fails, the normal app opens.
4. Update the app's row, and the count, in [README.md](README.md), and the [version](#version).

The basic look is for KDE apps without a skin. To offer it for another one, add a line to `src/shared/basic.txt`. `src/shared/style/basic.h` paints it on top of KDE's Breeze style: it only changes shapes and colours, never sizes or positions, except in KDE's message boxes and language window (`src/shared/style/dialogs.h`), and has no rules for single apps.

A KDE icon without a Material version goes into `src/shared/icons/icons.txt`, and a file type into `files.txt` beside it. The skin only includes the symbols it uses, so add new ones with `src/shared/fonts/cut_symbols.py`. It needs the full Material Symbols font and Python's fontTools.

## Testing

Run these after every step of the work, and look at the pictures: the scripts notice apps that do not open, not apps that look wrong. All of them use throwaway folders and an invisible window. The skin is built into `src/build/cache/`, not into your own cache.

```sh
src/tests/compat.sh                 # all set-ups, takes a while
src/tests/compat.sh normal light    # only these; --list shows them all
src/tests/install_test.sh           # installing, the Material Reskin page, updating and uninstalling
src/tests/speed.sh                  # start time and memory, with and without the skin
src/tests/playback.sh               # Haruna: dropped frames and processor time, with and without the skin, on your own screen
```

The pictures are in `src/build/pictures/`. They show your real name and networks, so do not share them. After a full run, update [compatibility](Docs/compatibility.md), and only write "Works" for what you looked at.

Every push also tests other distros on GitHub. Open the run on the Actions tab and download its pictures. To try one distro yourself with Docker or Podman, see the top of `src/tests/distro.sh`.

`drive.sh` opens an app in an invisible 1280x720 window, plays steps in it and takes screenshots. It needs `cage` and `bubblewrap`:

```sh
src/tests/drive.sh "wait 4000;click 700 250;wait 500;shot /tmp/page.png;quit" src/skins/system-monitor/run.sh
```

- Put `QT_SCALE_FACTOR=1.8` in front to imitate a narrow window.
- Add `--fake-bluetooth` right after `drive.sh` for pretend Bluetooth devices.
- `drag X1 Y1 X2 Y2` drags something. `pull` does the same but keeps the button held, for a picture during the drag; `release` ends it.
- Settings go to a throwaway folder, but the network, user accounts, sound and displays are real. Do not press Apply or OK there. The Material Reskin page also writes to your home folder, so only press Apply on it with `HOME` set to a throwaway folder, as `install_test.sh` does. The page must look right with the skin and in KDE's normal style, so do not use the skin's own controls, icons or variables in it.
- Do not put real names, networks or addresses in screenshots.

## Bugs

Add every bug or missing feature to the [bug tracker](BUG%20TRACKER.md), following the rules at its top.

## Version

It is only kept in [version.txt](src/shared/version.txt). The README, the Material Reskin page and `install.sh` read it from there. The README shows the version that is on GitHub. The middle number is how many apps are done (0.6.0 = six), and the last one goes up with every other commit. 1.0.0 is when every app in the list is done.
