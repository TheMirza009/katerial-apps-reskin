#!/usr/bin/env bash
# Opens an installed app with the shared Material 3 skin. Changes nothing on the system.
#   launch.sh <app folder> <command> [arguments]
# The app folder may hold a theme.qss.in with extra rules for that app. An app that shows
# another one inside it can load that one's rules too, by setting KATERIAL_ALSO to its folder.
set -euo pipefail
shared="$(cd "$(dirname "$0")" && pwd)"
app="$1"; shift
build="$shared/../build"

export KATERIAL_COLORS="${XDG_STATE_HOME:-$HOME/.local/state}/quickshell/user/generated/colors.json"
[[ -f "$KATERIAL_COLORS" ]] || { echo "No wallpaper colours at $KATERIAL_COLORS" >&2; exit 1; }
export KATERIAL_QSS="$shared/theme.qss.in"
for folder in "${KATERIAL_ALSO:-}" "$app"; do
    [[ ! -f "$folder/theme.qss.in" ]] || KATERIAL_QSS+=":$folder/theme.qss.in"
done

# Build on first use and after the sources change.
if [[ ! -f "$build/done" || -n "$(find "$shared/style" "$shared/icons" -newer "$build/done" -print -quit)" ]]; then
    cmake -S "$shared/style" -B "$build" -DCMAKE_BUILD_TYPE=Release >/dev/null
    cmake --build "$build" --parallel >&2
    touch "$build/done"
fi

# Icons without a Material symbol, such as those of apps, come from the user's own icon theme.
theme="$(kreadconfig6 --file kdeglobals --group Icons --key Theme || true)"
inherits="Inherits=breeze,${theme:+$theme,}hicolor"
index="$build/share/icons/Katerial/index.theme"
grep -qxF "$inherits" "$index" || sed -i "s/^Inherits=.*/$inherits/" "$index"

# WIDGETS
export QT_PLUGIN_PATH="$build/plugins${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
export QT_STYLE_OVERRIDE=katerial
# QT QUICK
export QML_IMPORT_PATH="$shared/controls:$build/qml${QML_IMPORT_PATH:+:$QML_IMPORT_PATH}"
export QT_QUICK_CONTROLS_STYLE=Katerial
export KDE_KIRIGAMI_FORMS_STYLE=cards
# KDE SETTINGS that go with the skin
export XDG_CONFIG_DIRS="$shared/config:${XDG_CONFIG_DIRS:-/etc/xdg}"
# ICONS
export XDG_DATA_DIRS="$build/share:${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"

exec "$@"
