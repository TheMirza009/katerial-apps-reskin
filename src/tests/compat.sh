#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Opens the skinned apps in many different set-ups, each in a throwaway home folder, and saves a picture of each.
#   compat.sh [case ...]     without a case it runs all of them
#   compat.sh --list
# It checks that the skin loaded, or that the normal app opened where the skin cannot work. Whether
# it looks right is for you to see: the pictures are in src/build/pictures/<case>/.
#   APPS="users bluetooth"   only these apps, instead of the ones a case names
#   AT_ONCE=2                how many apps to open at the same time, 5 if not set
set -uo pipefail
tests="$(cd "$(dirname "$0")" && pwd)"
source_folder="$(dirname "$tests")"
pictures="${PICTURES:-$source_folder/build/pictures}"
all_apps="system-settings bluetooth users wifi-ethernet volume-control system-monitor dolphin ark konsole info-center haruna file-dialog"
at_once="${AT_ONCE:-5}" # apps open at the same time

# ── Cases ────────────────────────────────────────────────────────────────────
# Each sets up $home, a new home folder, before the apps open. Lines that a case can set:
#   apps     which apps to open         want    skin, or normal when the skin cannot work
#   sandbox  more options for bwrap     steps   what to do in the app; the last picture is taken after it
#   project  the folder with the skins   wrapper a script that opens the app

shell_colours='.local/state/quickshell/user/generated/colors.json'
hide() { for file in "$@"; do [[ ! -e "$file" ]] || sandbox+=" --ro-bind /dev/null '$file'"; done; }
use_shell_colours() { mkdir -p "$home/$(dirname "$shell_colours")"; cat >"$home/$shell_colours"; }
use_settings() { printf "$1" >"$home/.config/katerialreskinrc"; } # what the Material Reskin page saves
use_scheme() { cat "/usr/share/color-schemes/$1.colors" >>"$home/.config/kdeglobals"; }
without() { # <command ...>: they are not installed. bash also finds files it cannot run, so hiding them is not enough.
    mkdir -p "$home/bin"
    cp -rs /usr/bin/. "$home/bin/"
    (cd "$home/bin" && rm -f "$@")
    export PATH="$home/bin"
}
no_matugen() { without matugen; }
# A changed copy of the project, for skins that do not work
copy_project() {
    project="$home/$1"
    mkdir -p "$project"
    cp -r "$source_folder/shared" "$source_folder/skins" "$project/"
}
new_cache() { cache="$home/cache"; KATERIAL_TEST_TIMEOUT=150; } # time for a build
in_language() { export LANGUAGE="$1" LANG="$2" LC_ALL="$2"; use_shell_colours <"$source_folder/shared/palettes/dark.json"; }

declare -A about
about[normal]="A new home folder, no Matugen: built-in colours"
case_normal() { no_matugen; }
# COLOURS
about[shell-colours]="Colours made by the illogical-impulse shell"
case_shell-colours() { use_shell_colours <"$source_folder/shared/palettes/dark.json"; }
about[broken-colours]="A half-written colour file"
case_broken-colours() { head -c 300 "$source_folder/shared/palettes/dark.json" | use_shell_colours; no_matugen; }
about[missing-colours]="A colour file with only two colours"
case_missing-colours() { echo '{ "primary": "#ffb870", "background": "#19120b" }' | use_shell_colours; }
about[wallpaper]="Matugen makes colours from Plasma's wallpaper"
case_wallpaper() {
    export XDG_CURRENT_DESKTOP=KDE
    echo "Image=file://$(find /usr/share/wallpapers -path '*contents/images/*' | sort | head -n 1)" >"$home/.config/plasma-org.kde.plasma.desktop-appletsrc"
}
about[no-wallpaper]="Matugen is installed, but there is no wallpaper"
case_no-wallpaper() { export XDG_CURRENT_DESKTOP=KDE; }
about[light]="KDE is set to a light colour scheme"
case_light() { use_scheme BreezeLight; no_matugen; }
about[dark]="KDE is set to a dark colour scheme"
case_dark() { use_scheme BreezeDark; no_matugen; }
about[switch]="KDE changes from light to dark while the app is open"
case_switch() {
    no_matugen
    steps="wait 5000;shot PICTURE-before.png;wait 6000"
    wrapper="$home/switch" # each app gets its own settings, because they do not open at the same time
    cat >"$wrapper" <<'EOF'
#!/usr/bin/env bash
export XDG_CONFIG_HOME="$(mktemp -d "$HOME/XXXXXX")"
cd "$XDG_CONFIG_HOME"
cp /usr/share/color-schemes/BreezeLight.colors kdeglobals
(sleep 8; cp /usr/share/color-schemes/BreezeDark.colors new; mv new kdeglobals) &
exec "$@"
EOF
    chmod +x "$wrapper"
}
about[main-colour]="A green main colour is chosen on the Material Reskin page"
case_main-colour() { use_settings '[Colours]\nSource=built-in\nMainColour=#4a8a3c\n'; no_matugen; }
about[other-mode]="Light is chosen, but the shell made dark colours"
case_other-mode() { use_shell_colours <"$source_folder/shared/palettes/dark.json"; use_settings '[Colours]\nMode=light\n'; }
# FONTS AND ICONS
about[large-fonts]="A font size of 16"
case_large-fonts() { printf '[General]\nfont=Noto Sans,16,-1,5,400,0,0,0,0,0,0,0,0,0,0,1\nmenuFont=Noto Sans,16,-1,5,400,0,0,0,0,0,0,0,0,0,0,1\nsmallestReadableFont=Noto Sans,13,-1,5,400,0,0,0,0,0,0,0,0,0,0,1\n' >"$home/.config/kdeglobals"; no_matugen; }
about[other-icons]="Papirus as the icon theme"
case_other-icons() { printf '[Icons]\nTheme=Papirus-Dark\n' >"$home/.config/kdeglobals"; no_matugen; }
about[kde-file-colours]="Material file icons in KDE's colours"
case_kde-file-colours() { use_settings '[Icons]\nFileColours=kde\n'; no_matugen; }
about[single-file-colour]="Material file icons in one colour"
case_single-file-colour() { use_settings '[Icons]\nFileColours=single\n'; no_matugen; }
about[no-file-icons]="Material file icons are turned off"
case_no-file-icons() { use_settings '[Icons]\nFiles=false\n'; no_matugen; }
# USER SETTINGS
about[no-animations]="Animations are turned off"
case_no-animations() { printf '[KDE]\nAnimationDurationFactor=0\n' >"$home/.config/kdeglobals"; no_matugen; }
about[kvantum]="QT_STYLE_OVERRIDE=kvantum"
case_kvantum() { export QT_STYLE_OVERRIDE=kvantum; no_matugen; }
about[qt6ct]="QT_QPA_PLATFORMTHEME=qt6ct"
case_qt6ct() { export QT_QPA_PLATFORMTHEME=qt6ct; no_matugen; }
about[no-platform-theme]="No QT_QPA_PLATFORMTHEME, as on Hyprland or GNOME"
case_no-platform-theme() { unset QT_QPA_PLATFORMTHEME; export XDG_CURRENT_DESKTOP=Hyprland; no_matugen; }
about[gnome]="The desktop is GNOME"
case_gnome() { unset QT_QPA_PLATFORMTHEME; export XDG_CURRENT_DESKTOP=GNOME; no_matugen; }
about[plasma]="The desktop is Plasma"
case_plasma() { unset QT_QPA_PLATFORMTHEME; export XDG_CURRENT_DESKTOP=KDE KDE_FULL_SESSION=true KDE_SESSION_VERSION=6; no_matugen; }
about[gnome-switch]="GNOME changes from light to dark while the app is open"
case_gnome-switch() { case_gnome; wrapper="$tests/fake_portal.py"; steps="wait 5000;shot PICTURE-before.png;wait 6000"; }
about[no-kde-theme]="Not Plasma, and the plasma-integration package is missing"
case_no-kde-theme() { case_no-platform-theme; hide /usr/lib{,64,/*-linux-gnu}/qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so; }
# FOLDERS
about[odd-path]="Spaces and non-English letters in every folder"
case_odd-path() { new_cache; copy_project "Kätzchen & 'ترتیب' 設定"; cache="$home/Kätzchen & 'ترتیب' cache"; no_matugen; }
about[read-only-project]="The project folder is read-only"
case_read-only-project() { sandbox+=" --ro-bind '$source_folder/shared' '$source_folder/shared' --ro-bind '$source_folder/skins' '$source_folder/skins'"; new_cache; no_matugen; }
about[no-cache]="The cache folder cannot be written"
case_no-cache() { want=normal; new_cache; mkdir "$cache"; sandbox+=" --ro-bind '$cache' '$cache'"; }
about[full-disk]="The disk is full"
case_full-disk() { want=normal; new_cache; mkdir "$cache"; sandbox+=" --size 2000000 --tmpfs '$cache'"; }
# INSTALLED
installed() { # <--yes or --no>
    cache="$home/.cache"
    DBUS_SESSION_BUS_ADDRESS="unix:path=$home/none" "$source_folder/../install.sh" "$1" >"$folder/install.log" 2>&1
    export PATH="$home/.local/bin:$PATH"
    wrapper="$home/normal" # opens the normal command instead of run.sh
    printf '#!/usr/bin/env bash\nexec $(sed -n "s/^Exec=//p" "$(dirname "$1")/app.desktop") %s "${@:2}"\n' "${2:-}" >"$wrapper"
    chmod +x "$wrapper"
}
about[default-apps]="Installed, and the normal commands open the skins"
case_default-apps() { apps="${all_apps% file-dialog}"; no_matugen; installed --yes; }
about[page-only]="Installed with the skins off: System Settings is normal, dark, with our page and wallpaper colours"
case_page-only() { apps=system-settings; case_wallpaper; use_scheme BreezeDark; installed --no kcm_katerialreskin; }
# BASIC LOOK
about[basic]="The basic look, in the KDE apps without a skin of their own"
case_basic() {
    use_shell_colours <"$source_folder/shared/palettes/dark.json"
    apps="$(sed '/^#/d; s/ .*//' "$project/shared/basic.txt" | while read -r app; do ! type -P "$app" >/dev/null || echo "$app"; done)"
    [[ ! -d /run/dbus ]] || sandbox+=" --tmpfs /run/dbus" # no system services, so nothing can ask for a password
    wrapper="$home/basic" # opens the app that belongs to the name of the folder
    printf '#!/usr/bin/env bash\nexec "%s/shared/launch.sh" --basic "$(basename "$(dirname "$1")")"\n' "$project" >"$wrapper"
    chmod +x "$wrapper"
}
about[basic-light]="The basic look in light colours"
case_basic-light() { case_basic; use_settings '[Colours]\nMode=light\n'; }
about[basic-crash]="The basic look crashes while the app starts"
case_basic-crash() {
    want=normal; new_cache; copy_project broken; case_basic; apps="kmenuedit"
    sed -i 's|^        watchStart(this);|&\n        qFatal("a test");|' "$project/shared/style/basic.h"
}
# DISPLAY
for scale in 1.25 1.5 2; do
    about[scale-$scale]="Display scale $scale"
    eval "case_scale-$scale() { export QT_SCALE_FACTOR=$scale; no_matugen; }"
done
about[x11]="X11 instead of Wayland"
case_x11() { export KATERIAL_TEST_PLATFORM=xcb; no_matugen; }
# LANGUAGES
about[german]="German, for long words"
case_german() { in_language de de_DE.UTF-8; }
about[urdu]="Urdu, right to left; KDE is hardly translated"
case_urdu() { in_language ur ur_PK.UTF-8; }
about[arabic]="Arabic, right to left"
case_arabic() { in_language ar ar_EG.UTF-8; }
about[japanese]="Japanese"
case_japanese() { in_language ja ja_JP.UTF-8; }
# MISSING PIECES
about[no-cmake]="CMake is not installed"
case_no-cmake() { want=normal; new_cache; without cmake; }
about[no-compiler]="No C++ compiler is installed"
case_no-compiler() { want=normal; new_cache; without c++; }
about[no-dev-files]="KIconThemes' development files are not installed"
case_no-dev-files() { want=normal; new_cache; hide /usr/lib{,64,/*-linux-gnu}/cmake/KF6IconThemes/KF6IconThemesConfig.cmake; }
about[no-app]="The app is not installed"
case_no-app() { want=nothing; apps=volume-control; without pavucontrol-qt; }
# UPDATES
about[update]="Plasma has a new version since the skin was built"
case_update() {
    want=rebuild; new_cache
    mkdir -p "$home/bin" "$cache"
    cp -r "$shared_cache/katerial-reskin" "$cache/"
    cp "$(command -v plasmashell)" "$home/bin/plasmashell"
    export PATH="$home/bin:$PATH"
}
about[first-build]="Dolphin, which gives other apps their variables back, is the first app that builds the skin"
case_first-build() { apps=dolphin; new_cache; no_matugen; }
about[build-fails]="The skin does not compile any more"
case_build-fails() { want=normal; apps="${apps%% *}"; new_cache; copy_project broken; echo 'this does not compile' >>"$project/shared/style/katerial.cpp"; }
about[part-fails]="Qt does not accept one of the restyled parts any more"
case_part-fails() { want=normal; apps="${apps%% *}"; new_cache; copy_project broken; sed -i 's/^    padding: .*/    noSuchProperty: 1/' "$project/shared/controls/Katerial/Button.qml"; }
about[own-part-fails]="Qt does not accept one of the parts that only Haruna has any more"
case_own-part-fails() { want=normal; apps=haruna; new_cache; copy_project broken; sed -i 's/^    padding: .*/    noSuchProperty: 1/' "$project/skins/haruna/controls/KaterialHaruna/MenuBar.qml"; }
about[crash]="The skin crashes while the app starts"
case_crash() {
    want=normal; new_cache; copy_project broken
    sed -i 's|^        loadFonts();|&\n        if (!QCoreApplication::applicationFilePath().endsWith("check")) abort();|' "$project/shared/style/katerial.cpp"
}

groups_colours="shell-colours broken-colours missing-colours wallpaper no-wallpaper light dark switch main-colour other-mode"
groups_fonts="large-fonts other-icons kde-file-colours single-file-colour no-file-icons"
groups_settings="no-animations kvantum qt6ct no-platform-theme gnome gnome-switch plasma no-kde-theme"
groups_folders="odd-path read-only-project no-cache full-disk"
groups_installed="default-apps page-only"
groups_basic="basic basic-light basic-crash"
groups_display="scale-1.25 scale-1.5 scale-2 x11"
groups_languages="german urdu arabic japanese"
groups_missing="no-cmake no-compiler no-dev-files no-app"
groups_updates="update first-build build-fails part-fails own-part-fails crash"
single_builds="basic-crash first-build build-fails part-fails own-part-fails" # each builds the skin for one app
everything="normal $groups_colours $groups_fonts $groups_settings $groups_folders $groups_installed $groups_basic $groups_display $groups_languages $groups_missing $groups_updates"

# ── Running ──────────────────────────────────────────────────────────────────

open_app() { # <case folder> <app>, with the case's settings from its "setup" file
    source "$1/setup"
    local fake=() file=() log="$1/$2.log" picture="$1/$2.png" result=ok
    [[ "$2" != bluetooth ]] || fake=(--fake-bluetooth)
    [[ "$2" != ark ]] || file=("$HOME/backup.zip")
    "$tests/drive.sh" "${fake[@]}" "${steps//PICTURE/${picture%.png}};shot $picture;quit" $wrapper "$project/skins/$2/run.sh" "${file[@]}" >"$log" 2>&1
    local normal=0
    ! grep -q 'Opened the normal app' "$log" || normal=1
    case $want in
        skin) [[ -s "$picture" && $normal == 0 ]] || result=FAILED ;;
        normal) [[ -s "$picture" && $normal == 1 ]] || result=FAILED ;;
        rebuild) [[ -s "$picture" && $normal == 0 ]] && grep -q "$HOME/bin/plasmashell" "$XDG_CACHE_HOME/katerial-reskin/build/versions" || result=FAILED ;;
        nothing) grep -q 'is not installed' "$log" || result=FAILED ;;
    esac
    printf '%-7s %-18s %-16s %s\n' "$result" "$(basename "$1")" "$2" "$(sed -n 's/^Material Reskin: //p' "$log" | tr '\n' ' ')" | tee -a "$1/result"
}

prepare() { # <case>: writes the "setup" file
    local folder="$pictures/$1" home cache="$shared_cache" sandbox="" wrapper="" want=skin steps="wait 6000" project="$source_folder" apps="$all_apps"
    rm -rf "$folder"
    mkdir -p "$folder"
    home="$(mktemp -d "$homes/XXXXXX")"
    mkdir -p "$home/.config" "$home"/{Documents,Music,Projects} # files for Dolphin, which opens the home folder
    touch "$home"/{notes.txt,report.pdf,song.mp3}
    (cd "$home" && cmake -E tar cf backup.zip --format=zip Documents Music notes.txt report.pdf song.mp3) # for Ark
    (
        export HOME="$home"
        unset KDE_FULL_SESSION KDE_SESSION_VERSION XDG_DATA_HOME XDG_CONFIG_HOME
        "case_$1"
        export XDG_CACHE_HOME="$cache" KATERIAL_TEST_CONFIG="$home/.config" KATERIAL_TEST_SANDBOX="$sandbox" XDG_STATE_HOME="$home/.local/state" KATERIAL_TEST_TIMEOUT
        printf 'unset XDG_DATA_HOME\n' >"$folder/setup"
        for name in KDE_FULL_SESSION QT_QPA_PLATFORMTHEME QT_STYLE_OVERRIDE; do [[ -v $name ]] || echo "unset $name"; done >>"$folder/setup"
        export -p | grep -E '^declare -x (HOME|PATH|LANG|LC_ALL|XDG_C|XDG_STATE|QT_|KDE_|KATERIAL_)' >>"$folder/setup"
        declare -p want steps project wrapper | sed 's/^declare --/declare -g/' >>"$folder/setup"
        echo "${APPS:-$apps}" >"$folder/apps"
    )
}

[[ "${1:-}" != --list ]] || { for name in $everything; do printf '%-18s %s\n' "$name" "${about[$name]}"; done; exit; }
cases=("$@")
[[ $# -gt 0 ]] || read -ra cases <<<"$everything"

homes="$(mktemp -d)"
trap 'chmod -R u+w "$homes"; rm -rf "$homes"' EXIT
export shared_cache="${XDG_CACHE_HOME:-$source_folder/build/cache}" homes tests
unset XDG_CACHE_HOME
export -f open_app
# Most cases share one finished skin, so make it first: "true" is an app that closes at once.
rm -f "$shared_cache/katerial-reskin/failed"
HOME="$homes" XDG_CACHE_HOME="$shared_cache" "$source_folder/shared/launch.sh" "$source_folder" true
[[ -f "$shared_cache/katerial-reskin/build/versions" && ! -f "$shared_cache/katerial-reskin/failed" ]] || { cat "$shared_cache/katerial-reskin/build.log"; exit 1; }
open_cases() { # <how many apps at once> <case ...>
    for name in "${@:2}"; do
        prepare "$name"
        for app in $(cat "$pictures/$name/apps"); do printf '%s\0%s\0' "$pictures/$name" "$app"; done
    done | xargs -0 -r -n 2 -P "$1" bash -c 'open_app "$@"' _
}
# Five builds at once take longer than the time limit, so these cases come last, two at a time.
builds=() others=()
for name in "${cases[@]}"; do
    if [[ " $single_builds " == *" $name "* ]]; then builds+=("$name"); else others+=("$name"); fi
done
open_cases "$at_once" "${others[@]}"
open_cases "$((at_once < 2 ? at_once : 2))" "${builds[@]}"

for name in "${cases[@]}"; do
    ! command -v magick >/dev/null || magick montage "$pictures/$name"/*.png -tile 3x -geometry 860x484+4+4 "$pictures/$name.png" 2>/dev/null
done
! grep -l '^FAILED' $(printf "$pictures/%s/result " "${cases[@]}") >/dev/null
