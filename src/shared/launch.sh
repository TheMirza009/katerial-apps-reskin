#!/usr/bin/env bash
# Opens an installed app with the shared Material 3 skin. Changes nothing on the system.
#   launch.sh <app folder> <command> [arguments]
#   launch.sh --basic <command> [arguments]   for apps without a skin of their own: only the basic look
#   launch.sh --build        only builds the skin, if that is needed
#   launch.sh --is-built     only tells whether the skin is built, with its exit status
# The app folder may hold a theme.qss.in with extra rules for that app. An app that shows
# another one inside it can load that one's rules too, by setting KATERIAL_ALSO to its folder.
# An app with Qt Quick parts of its own has them in controls/<style name>, on top of the shared ones.
# With KATERIAL_NO_WAIT the normal app opens while the skin has to be built.
# Whatever goes wrong with the skin, the normal app opens instead, or its normal.sh if the folder has one.
# Only when it is told to stop before the app is open, it ends without opening anything.
set -eo pipefail
shared="$(cd "$(dirname "$0")" && pwd)"
source "$shared/common.sh"
quiet="" only_check=""
if [[ "$1" == --is-built ]]; then only_check=yes; set -- --build; fi
if [[ "$1" == --build ]]; then quiet=yes; set -- "$shared/.." true; fi
basic=""
if [[ "$1" == --basic ]]; then basic=yes; fi
app="$1"; shift
command=("$(real_command "$1")" "${@:2}")
normal=("${command[@]}")
[[ ! -x "$app/normal.sh" ]] || normal[0]="$app/normal.sh"
cache="${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin"
build="$(build_folder)"

build_space=30 # MB that a build needs

# ── The normal app ───────────────────────────────────────────────────────────

open_normal() {
    trap - EXIT
    [[ -z "$quiet" ]] || { say "$1"; exit 1; }
    say "Opened the normal app. $1"
    exec "${normal[@]}"
}

if [[ -z "${command[0]}" ]]; then
    say "$1 is not installed."
    wait
    exit 127
fi
trap 'open_normal "The skin could not be set up."' EXIT

# ── Being stopped ────────────────────────────────────────────────────────────

# Runs something that can take a while in a process group of its own, so that stop can end all of it at once.
working=""
run() {
    local status=0
    set -m
    "$@" &
    working=$!
    set +m
    wait "$working" || status=$?
    working=""
    return $status
}
stop() { # <signal number>
    trap - EXIT
    [[ -z "$working" ]] || kill -- "-$working" 2>/dev/null || true
    exit $((128 + $1))
}
trap 'stop 1' HUP
trap 'stop 2' INT
trap 'stop 15' TERM

# ── Build ────────────────────────────────────────────────────────────────────

# Changes with every update of Qt, KDE Frameworks, Plasma or this skin.
versions() {
    shopt -s nullglob
    readlink -e /usr/lib{,64,/*-linux-gnu}/lib{Qt6Core,KirigamiPlatform,KF6IconThemes}.so.6 "$(command -v plasmashell || true)" | xargs -r -d '\n' stat -c '%n %Y'
    echo "$shared"
    find "$shared" -type f -print0 | LC_ALL=C sort -z | xargs -0 cat | cksum
}
is_built() { [[ "$(cat "$build/versions" 2>/dev/null)" == "$versions" ]]; }

# A failed build is only tried again after an update, after something was installed, or the next day.
has_failed() {
    [[ "$(cat "$cache/failed" 2>/dev/null)" == "$versions" && -z "$(find "$cache/failed" -mtime +0)" && -z "$(find /usr/bin /usr/lib*/cmake /usr/lib/*/cmake -maxdepth 0 -newer "$cache/failed" 2>/dev/null)" ]]
}

build_skin() {
    command -v cmake >/dev/null || open_normal "The skin needs CMake to build itself. Please install it."
    command -v c++ >/dev/null || open_normal "The skin needs a C++ compiler to build itself. Please install one, such as GCC."
    [[ "$(df -Pm "$cache" | awk 'NR == 2 { print $4 }')" -ge $build_space ]] || open_normal "There is no space left to build the skin."
    say "Building the skin. This takes a moment and is only needed after an update."
    run compile >"$cache/build.log" 2>&1
}

# The check needs the skin's variables until it ends, so it must not give them back as an app does.
# It only checks the shared parts: a mistake in one app's own parts must not take the skin from the others.
compile() {
    local new="$cache/build.new"
    rm -rf "$new"
    if cmake -S "$shared/style" -B "$new" -DCMAKE_BUILD_TYPE=Release && cmake --build "$new" --parallel "$(nproc)" \
        && (basic=""; app="$shared"; unset KATERIAL_OPENS_APPS; skin "$new"; QT_QPA_PLATFORM=offscreen QML_DISABLE_DISK_CACHE=1 timeout --foreground 60 "$new/check" "$shared/style/check.qml"); then
        rm -rf "$build"
        mv "$new" "$build"
        echo "$versions" >"$build/versions"
    else
        echo "$versions" >"$cache/failed"
    fi
}

check_own_parts() {
    (unset KATERIAL_OPENS_APPS; skin "$build"; QT_QPA_PLATFORM=offscreen QML_DISABLE_DISK_CACHE=1 timeout --foreground 60 "$build/check" "$app/controls/check.qml")
}

# CMakeLists.txt and check.cpp start the lines that are meant for people with "katerial: ".
why_failed() {
    local reason
    reason="$(sed -n 's/^ *katerial: //p' "$1" | head -n 1)"
    echo "${reason:-The skin could not be built. Details are in $1}"
}

# ── The skin ─────────────────────────────────────────────────────────────────

# Sets everything that loads the skin from a build folder.
skin() {
    # COLOURS
    export KATERIAL_SHARED="$shared"
    export KATERIAL_COLORS="${XDG_STATE_HOME:-$HOME/.local/state}/quickshell/user/generated/colors.json"
    export KATERIAL_PALETTES="$palettes"
    if [[ -n "$basic" ]]; then # style/basic.h gives programs opened from the app the old values back
        for name in QT_PLUGIN_PATH QT_STYLE_OVERRIDE QT_QPA_PLATFORMTHEME; do export "KATERIAL_OLD_$name=${!name:-}"; done
        export QT_PLUGIN_PATH="$1/plugins${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" QT_STYLE_OVERRIDE=KaterialBasic QT_QPA_PLATFORMTHEME=kde
        return
    fi
    if [[ -n "${KATERIAL_OPENS_APPS:-}" ]]; then # style/katerial.cpp gives the app the old values back once it has started
        for name in QT_PLUGIN_PATH QT_STYLE_OVERRIDE QT_QPA_PLATFORMTHEME QT_QUICK_CONTROLS_STYLE QML_IMPORT_PATH \
            KDE_KIRIGAMI_FORMS_STYLE XDG_CONFIG_DIRS XDG_DATA_DIRS; do export "KATERIAL_OLD_$name=${!name:-}"; done
    fi
    export KATERIAL_QSS="$shared/theme.qss.in"
    for folder in "${KATERIAL_ALSO:-}" "$app"; do
        [[ ! -f "$folder/theme.qss.in" ]] || KATERIAL_QSS+=":$folder/theme.qss.in"
    done
    # WIDGETS
    export QT_PLUGIN_PATH="$1/plugins:$1/page${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
    export QT_STYLE_OVERRIDE=Katerial # Kirigami also uses it as the name of the Quick style
    export QT_QPA_PLATFORMTHEME=kde # KDE's settings, dialogs and icons, also outside Plasma
    # QT QUICK
    export QML_IMPORT_PATH="$shared/controls:$1/qml${QML_IMPORT_PATH:+:$QML_IMPORT_PATH}"
    export QT_QUICK_CONTROLS_STYLE=Katerial
    for own in "$app"/controls/*/qmldir; do
        [[ -f "$own" ]] || continue
        QML_IMPORT_PATH="$app/controls:$QML_IMPORT_PATH"
        QT_QUICK_CONTROLS_STYLE="$(basename "$(dirname "$own")")"
    done
    export KDE_KIRIGAMI_FORMS_STYLE=cards
    # KDE SETTINGS that go with the skin. These two folders are still there in a window that a skinned app opens.
    [[ "${XDG_CONFIG_DIRS:-}" == "$shared/config:"* ]] || export XDG_CONFIG_DIRS="$shared/config:${XDG_CONFIG_DIRS:-/etc/xdg}"
    # ICONS
    [[ "${XDG_DATA_DIRS:-}" == "$1/share:"* ]] || export XDG_DATA_DIRS="$1/share:${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"
}

palettes="$shared/palettes"
versions="$(versions)"
if [[ -n "$only_check" ]]; then trap - EXIT; is_built && exit 0 || exit 1; fi
if ! is_built; then
    if [[ -n "${KATERIAL_NO_WAIT:-}" && -z "$quiet" ]]; then # build it for the next time
        "$shared/launch.sh" --build </dev/null >/dev/null 2>&1 &
        trap - EXIT
        exec "${normal[@]}"
    fi
    mkdir -p "$cache" 2>/dev/null && [[ -w "$cache" ]] || open_normal "The skin cannot write to $cache."
    exec 9>"$cache/lock"
    run flock 9 # another app may be building it
    is_built || has_failed || build_skin
    exec 9>&-
    is_built || open_normal "$(why_failed "$cache/build.log")"
fi
[[ -z "$quiet" ]] || { trap - EXIT; exit 0; }

# Icons without a Material symbol, such as those of apps, come from the user's own icon theme.
theme="$(kreadconfig6 --file kdeglobals --group Icons --key Theme 2>/dev/null || true)"
inherits="Inherits=breeze,${theme:+$theme,}hicolor"
for index in "$build"/share/icons/*/index.theme; do
    grep -qxF "$inherits" "$index" || sed -i "s/^Inherits=.*/$inherits/" "$index" || true
done

# Without wallpaper colours from the shell, Matugen makes them here, if it is installed.
if [[ ! -f "${XDG_STATE_HOME:-$HOME/.local/state}/quickshell/user/generated/colors.json" ]] && command -v matugen >/dev/null \
    && "$shared/palettes/wallpaper.sh" "$cache/wallpaper" >"$cache/wallpaper.log" 2>&1; then
    palettes="$cache/wallpaper"
fi

# An app's own Qt Quick parts are checked once, or a mistake in them would leave the app without a window.
if [[ -f "$app/controls/check.qml" ]]; then
    parts="$(cat "$app"/controls/check.qml "$app"/controls/*/* | cksum)" checked="$build/checked-$(basename "$app")"
    if [[ "$(cat "$checked" 2>/dev/null)" != "$parts" ]]; then
        run check_own_parts >"$cache/parts.log" 2>&1 || open_normal "$(why_failed "$cache/parts.log")"
        echo "$parts" >"$checked"
    fi
fi

# ── Open it ──────────────────────────────────────────────────────────────────

# An app that was installed after the choice on the Material Reskin page gets its skin now, for the next time it opens.
[[ "$shared" != "${XDG_DATA_HOME:-$HOME/.local/share}/katerial-reskin/shared" ]] || "$shared/menu.sh" --if-new </dev/null >/dev/null 2>&1 &

# The skin deletes this file once the app is up and running, so a later crash is not blamed on the start.
export KATERIAL_STARTING
KATERIAL_STARTING="$(mktemp -p "${XDG_RUNTIME_DIR:-/tmp}" katerial-starting-XXXXXX || true)"
trap - EXIT HUP INT TERM
status=0
(skin "$build"; exec "${command[@]}") || status=$?
if [[ -f "$KATERIAL_STARTING" ]]; then
    rm "$KATERIAL_STARTING"
    ! crashed $status || open_normal "It crashed while starting with the skin."
fi
exit $status
