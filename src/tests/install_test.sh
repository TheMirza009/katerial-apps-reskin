#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Installs in throwaway home folders, uses the Material Reskin page there in both styles, updates, breaks
# the page and uninstalls. It checks the files after each step. The pictures are in src/build/pictures/install/.
set -uo pipefail
tests="$(cd "$(dirname "$0")" && pwd)"
project="$(cd "$tests/../.." && pwd)"
pictures="$tests/../build/pictures/install"
homes="$(mktemp -d)"
trap 'cp "$homes"/services*/*.log "$pictures/" 2>/dev/null; rm -rf "$homes"' EXIT
rm -rf "$pictures"
mkdir -p "$pictures"
unset XDG_DATA_HOME XDG_CONFIG_HOME XDG_STATE_HOME QT_STYLE_OVERRIDE

down="wheel 760 500 -500;wait 800" # to the default apps
switch="$down;choose Open these apps with the skin;wait 900" # the page may then scroll by itself
apply="choose Apply;wait 1500"
basic="wheel 760 500 -6000;wait 800;choose Give these apps the same colours and shapes;wait 900" # further down the page, which then scrolls by itself

new_home() { # <name>
    export HOME="$homes/$1" XDG_RUNTIME_DIR="$homes/$1/run" KATERIAL_TEST_CONFIG="$homes/$1/.config"
    export XDG_CACHE_HOME="$HOME/.cache" PATH="$HOME/.local/bin:$PATH"
    installed="$HOME/.local/share/katerial-reskin"
    entries="$HOME/.local/share/applications"
    services="$HOME/.local/share/dbus-1/services"
    build="$XDG_CACHE_HOME/katerial-reskin/build"
    mkdir -p "$HOME/.config" "$entries" "$HOME/.local/bin"
    mkdir -m 700 "$XDG_RUNTIME_DIR"
    export DBUS_SESSION_BUS_ADDRESS="unix:path=$HOME/none" # never the user's own services
}
check() { # <what> <command ...>
    if "${@:2}"; then echo "ok      $1"; else echo "FAILED  $1"; return 1; fi
}
open_page() { "$tests/drive.sh" "wait 5000;$2;shot $pictures/$1.png;quit" systemsettings kcm_katerialreskin >"$HOME/$1.log" 2>&1; }
chosen() { sed -n "s/^${1:-Apps}=//p" "$HOME/.config/katerialreskinrc"; }
opens() { [[ "$(sed -n '/^Exec=/{p;q}' "$entries/$1")" == "Exec=$installed/skins/$2"* ]]; } # the entry itself, not its right-click menu
has_basic() { grep -qxF "Exec=$installed/shared/launch.sh --basic $2" <(sed 's/ %[a-zA-Z]$//' "$entries/$1") "$entries/$1"; }
is_ours() { [[ "$(readlink -f "$(type -P "$1")")" == "$installed/shared/command.sh" ]]; }
is_normal() { ! is_ours "$1"; }
answers() { [[ "$(sed -n 's/^Exec=//p' "$services/$1.service" 2>/dev/null)" == "$installed/skins/$2/service.sh" ]]; }
default_apps() { for type in inode/directory video/mp4; do XDG_CURRENT_DESKTOP=KDE KDE_SESSION_VERSION=6 xdg-mime query default $type; done; }
has_picture() { [[ -s "$pictures/$1.png" ]]; }
says() { grep -q "$2" "$HOME/$1.log"; }
is_built() { "$installed/shared/launch.sh" --build 2>/dev/null; } # also waits for a build that is still running
own_files() { (cd "$HOME/.local" && find bin share/applications share/icons \( -type f -o -type l \) -exec cksum {} + 2>/dev/null | sort); }

# ── Everyday use ─────────────────────────────────────────────────────────────

everyday() {
    new_home everyday
    # What the user already had must survive.
    echo '[Desktop Entry]' >"$entries/pavucontrol-qt.desktop"
    printf '#!/bin/sh\n' >"$HOME/.local/bin/plasma-systemmonitor"
    chmod +x "$HOME/.local/bin/plasma-systemmonitor"
    local before after before_build defaults
    before="$(own_files)"
    defaults="$(default_apps)"

    echo | "$project/install.sh" >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "Enter means yes" [ "$(chosen)" = "ark,bluetooth,dolphin,file-dialog,haruna,info-center,konsole,system-monitor,system-settings,users,volume-control,wifi-ethernet" ]
    check "System Settings opens with the skin from the menu" opens systemsettings.desktop system-settings/run.sh
    check "System Settings opens with the skin by its command" is_ours systemsettings
    check "a page opens with the skin by its command" is_ours kcmshell6
    check "Dolphin opens with the skin from the menu, also for folders" opens org.kde.dolphin.desktop dolphin/run.sh
    check "Dolphin opens with the skin by its command" is_ours dolphin
    check "its normal look is in the right-click menu" grep -qxF 'Exec=/usr/bin/dolphin' "$entries/org.kde.dolphin.desktop"
    check "the file dialog of other apps has the skin" answers org.freedesktop.impl.portal.desktop.kde file-dialog
    check "Ark opens with the skin from the menu, also for archives" grep -qxF "Exec=$installed/skins/ark/run.sh %U" "$entries/org.kde.ark.desktop"
    check "Ark opens with the skin by its command" is_ours ark
    check "Konsole opens with the skin from the menu" opens org.kde.konsole.desktop konsole/run.sh
    check "Konsole opens with the skin by its command" is_ours konsole
    check "Info Center opens with the skin from the menu" opens org.kde.kinfocenter.desktop info-center/run.sh
    check "Info Center opens with the skin by its command" is_ours kinfocenter
    check "Haruna opens with the skin from the menu, also for videos" grep -qxF "Exec=$installed/skins/haruna/run.sh %U" "$entries/org.kde.haruna.desktop"
    check "Haruna opens with the skin by its command" is_ours haruna
    check "the default apps for folders and videos are the same as before" [ -n "$defaults" -a "$(default_apps)" = "$defaults" ]
    check "there are no extra menu entries" [ -z "$(cd "$entries" && ls | grep -i katerial)" ]

    open_page skin-off "$switch;$apply"
    check "page, skinned: switched off" [ -z "$(chosen)" ]
    check "System Settings then opens in the normal style" opens systemsettings.desktop system-settings/normal.sh
    check "and its command still adds the page" is_ours systemsettings
    check "the other apps open as before" is_normal kcmshell6
    check "also the file dialog" [ -z "$(ls "$services")" ]
    check "also Dolphin" [ ! -e "$entries/org.kde.dolphin.desktop" -a ! -e "$HOME/.local/bin/dolphin" ]
    check "also Ark" [ ! -e "$entries/org.kde.ark.desktop" -a ! -e "$HOME/.local/bin/ark" ]
    check "also Konsole" [ ! -e "$entries/org.kde.konsole.desktop" -a ! -e "$HOME/.local/bin/konsole" ]
    check "also Info Center" [ ! -e "$entries/org.kde.kinfocenter.desktop" -a ! -e "$HOME/.local/bin/kinfocenter" ]
    check "also Haruna" [ ! -e "$entries/org.kde.haruna.desktop" -a ! -e "$HOME/.local/bin/haruna" ]

    open_page normal-on "$switch;choose System Settings;$apply"
    check "page, normal style: switched on without System Settings" [ "$(chosen)" = "ark,bluetooth,dolphin,file-dialog,haruna,info-center,konsole,system-monitor,users,volume-control,wifi-ethernet" ]
    check "System Settings stays normal" opens systemsettings.desktop system-settings/normal.sh
    check "the others open with the skin" is_ours kcmshell6
    sed -i 's|^Exec=\([^ ]*\)|Exec="\1"|' "$entries/org.kde.dolphin.desktop" "$services"/*.service # as versions before 0.12.1 wrote them
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1
    check "an update keeps the choice" [ "$(chosen)" = "ark,bluetooth,dolphin,file-dialog,haruna,info-center,konsole,system-monitor,users,volume-control,wifi-ethernet" ]
    check "and corrects the menu entries of older versions" opens org.kde.dolphin.desktop dolphin/run.sh
    check "and their services" answers org.freedesktop.impl.portal.desktop.kde file-dialog
    before_build="$(cat "$build/versions")"
    "$project/src/shared/launch.sh" --build 2>/dev/null
    check "the project's own copy does not replace the installed build" [ -s "$build-project/versions" -a "$(cat "$build/versions")" = "$before_build" ]

    # The same version again: it asks, and Enter means no.
    local version made
    version="$(cat "$project/src/shared/version.txt")"
    made() { stat -c %W:%i "$installed"; } # changes when it is installed again
    made="$(made)"
    echo | "$project/install.sh" >"$HOME/again.log" 2>&1
    check "the same version again: it asks, and Enter means no" [ "$(made)" = "$made" -a -n "$(grep "$version is already installed" "$HOME/again.log")" -a -n "$(grep 'Nothing was changed' "$HOME/again.log")" ]
    "$project/install.sh" --no >"$HOME/again.log" 2>&1
    check "--no means no there too" [ "$(made)" = "$made" ]
    echo y | "$project/install.sh" >"$HOME/again.log" 2>&1
    check "y installs it again" [ "$(made)" != "$made" -a -n "$(grep "$version is installed" "$HOME/again.log")" ]
    made="$(made)"
    echo changed >>"$build/versions"
    "$project/install.sh" </dev/null >"$HOME/again.log" 2>&1
    check "without a fitting build it installs without asking" [ "$(made)" != "$made" -a -z "$(grep 'already installed' "$HOME/again.log")" ]
    echo 0.0.1 >"$installed/shared/version.txt"
    "$project/install.sh" </dev/null >"$HOME/again.log" 2>&1
    check "an older version is updated without asking" [ "$(cat "$installed/shared/version.txt")" = "$version" -a -n "$(grep 'Version 0.0.1 was installed' "$HOME/again.log")" ]
    check "and the choice is still kept" [ "$(chosen)" = "ark,bluetooth,dolphin,file-dialog,haruna,info-center,konsole,system-monitor,users,volume-control,wifi-ethernet" ]
    open_page about-normal "wheel 760 500 -6000;wait 800"

    open_page normal-all "$down;choose System Settings;$apply"
    check "page, normal style: System Settings switched on" opens systemsettings.desktop system-settings/run.sh
    open_page file-colours "choose KDE's own;$apply"
    check "page, skinned: KDE's colours for file icons" grep -qxF FileColours=kde "$HOME/.config/katerialreskinrc"
    open_page skin-again "choose Use them for files and folders;$apply"
    open_page about-skinned "wheel 760 500 -6000;wait 800"
    check "page, skinned: file icons switched off" grep -qxF Files=false "$HOME/.config/katerialreskinrc"
    "$tests/drive.sh" "wait 4000;quit" kcmshell6 kcm_users >"$HOME/users.log" 2>&1
    check "closed apps leave no files behind" [ -z "$(ls "$XDG_RUNTIME_DIR" | grep katerial)" ]
    check "the user's own menu entry is kept" [ "$(cat "$entries/pavucontrol-qt.desktop")" = "[Desktop Entry]" ]
    check "the user's own command is kept" is_normal plasma-systemmonitor

    "$installed/uninstall.sh" >/dev/null
    after="$(own_files)"
    check "uninstalling leaves only the user's own files" [ "$before" = "$after" ] || diff <(echo "$before") <(echo "$after")
    check "and no settings or build" [ -z "$(find "$HOME" -iname '*katerial*')" ] || find "$HOME" -iname '*katerial*'
}

# ── Services ─────────────────────────────────────────────────────────────────

# Opens Dolphin from its menu entry, or from a name in its right-click menu, and prints its style.
open_entry() { # <name for the log> [action]
    "$tests/drive.sh" "wait 50000" sh -c '
        python3 -c "import sys; from gi.repository import Gio; app = Gio.DesktopAppInfo.new_from_filename(sys.argv[1]); app.launch_action(sys.argv[2]) if sys.argv[2:] else app.launch()" "$@"
        sleep 6
        for process in $(pgrep -x dolphin); do
            ! grep -qz "^HOME=$HOME\$" "/proc/$process/environ" || echo "style=$(tr "\0" "\n" <"/proc/$process/environ" | sed -n "s/^QT_STYLE_OVERRIDE=//p")"
        done' _ "$entries/org.kde.dolphin.desktop" "${@:2}" >"$HOME/$1.log" 2>&1
}

# A private D-Bus asks for a file dialog as a browser does. The home folder has spaces in its name, for paths in quotes.
services() {
    new_home "services with spaces"
    mkdir -p "$services" "$HOME/Files/Folder"
    touch "$HOME/Files/download.zip"
    printf '[D-BUS Service]\nName=org.freedesktop.impl.portal.desktop.kde\nExec=/bin/true\n' >"$services/mine.service"
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "the user's own service is kept" [ "$(ls "$services")" = mine.service ]
    rm "$services/mine.service"
    "$installed/shared/menu.sh"
    check "only the file dialog is a service, not Show in folder" [ "$(ls "$services")" = org.freedesktop.impl.portal.desktop.kde.service ]
    mkdir "$HOME/system" # the system's own service comes after ours
    grep -v Systemd /usr/share/dbus-1/services/org.freedesktop.impl.portal.desktop.kde.service >"$HOME/system/portal.service"
    sed "s|<policy|<servicedir>$services</servicedir><servicedir>$HOME/system</servicedir><policy|" "$tests/session.conf" >"$HOME/bus.conf"
    export KATERIAL_TEST_BUS="$HOME/bus.conf"
    ask() { "$tests/drive.sh" "ready;wait 9000;shot $pictures/$1.png;quit" "$tests/ask_service.sh" "$@" >"$HOME/$1.log" 2>&1; }
    open_entry entry
    check "in a folder with spaces, a menu entry opens the skin" says entry "^style=Katerial"
    open_entry entry-action without-skin
    check "and the one in its right-click menu the normal app" says entry-action "^style=\$"
    ask open-folder "$HOME/Files"
    check "a browser's file dialog opens" has_picture open-folder
    check "with the skin" says open-folder "portal-kde.* style=Katerial"
    "$tests/drive.sh" "wait 60000" "$tests/ask_service.sh" switch "$HOME/Files" "$installed/shared/menu.sh" >"$HOME/switch.log" 2>&1
    check "switching it off, on and pressing Apply again restarts it only when needed" [ "$(grep -o '^look: .*' "$HOME/switch.log" | tr '\n' ' ')" = "look: skin look: normal look: skin look: same " ]
    XDG_CURRENT_DESKTOP=KDE ask open-folder-plasma "$HOME/Files"
    check "on Plasma it stays normal, because other apps get their colours from it" says open-folder-plasma "portal-kde  style=\$"
    rm -r "$build"
    ask open-folder-update "$HOME/Files"
    check "after an update the normal one opens without waiting" says open-folder-update "portal-kde.* style=\$"
    check "and the skin is built for the next time" is_built
}

# ── The basic look ───────────────────────────────────────────────────────────

basic_look() {
    new_home basic
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "the basic look is off by default" is_normal plasma-discover
    open_page basic-on "$basic;choose Menu Editor;$apply"
    check "page, skinned: basic look switched on without Menu Editor" [ "$(chosen Basic)" = "plasma-discover,spectacle,plasma-emojier,plasma-welcome,drkonqi-coredump-gui" ]
    check "Discover has it from the menu" has_basic org.kde.discover.desktop plasma-discover
    check "and by its command" is_ours plasma-discover
    check "Spectacle has it from the menu, and is not started another way" has_basic org.kde.spectacle.desktop spectacle
    check "(no D-Bus start)" [ -z "$(grep DBusActivatable "$entries/org.kde.spectacle.desktop")" ]
    check "Menu Editor opens as before" is_normal kmenuedit
    # Konsole has a skin of its own, but no other app shows as easily what the programs it opens get.
    "$tests/drive.sh" "wait 4000;shot $pictures/konsole-basic.png;quit" "$installed/shared/launch.sh" --basic konsole -e sh -c "env >'$HOME/inside-basic.txt'; sleep 9" >"$HOME/konsole-basic.log" 2>&1
    check "programs opened from an app with the basic look do not get it" [ -s "$HOME/inside-basic.txt" -a -z "$(grep -E '^QT_STYLE_OVERRIDE|^QT_PLUGIN_PATH=.*katerial-reskin' "$HOME/inside-basic.txt")" ]
    "$tests/drive.sh" "wait 4000;shot $pictures/konsole.png;quit" konsole -e sh -c "env >'$HOME/inside.txt'; sleep 9" >"$HOME/konsole.log" 2>&1
    check "programs opened from Konsole do not get the skin" [ -s "$HOME/inside.txt" -a -z "$(grep -E '^QT_STYLE_OVERRIDE|^KATERIAL_(VIEW|OPENS)|^XDG_CONFIG_DIRS=.*katerial|^QT_PLUGIN_PATH=.*katerial-reskin' "$HOME/inside.txt")" ]

    open_page all-off "$switch;$basic;$apply"
    check "page, skinned: basic look and skins switched off" [ -z "$(chosen)$(chosen Basic)" ]
    open_page normal-basic "$basic;$apply"
    check "page, normal style: basic look switched on" is_ours plasma-discover
    open_page normal-basic-off "$basic;$apply"
    check "page, normal style: basic look switched off" is_normal plasma-discover
    check "its menu entry is KDE's again" [ ! -e "$entries/org.kde.discover.desktop" ]

    # Dolphin, Ark, Konsole, Info Center and Haruna had the basic look before they got a skin.
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Basic dolphin,ark,konsole,kinfocenter,haruna,kmenuedit
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1
    check "an update takes apps with a skin of their own out of the basic look" [ "$(chosen Basic)" = kmenuedit ]
    check "and keeps the skin off for Dolphin" is_normal dolphin
    check "and for Ark" is_normal ark
    check "and for Konsole" is_normal konsole
    check "and for Info Center" is_normal kinfocenter
    check "and for Haruna" is_normal haruna
    check "the other app keeps the basic look" is_ours kmenuedit
}

# ── Apps that are installed later ────────────────────────────────────────────

later() {
    new_home later
    mkdir "$HOME/bin" # all commands of the system but Ark
    ln -s /usr/bin/* "$HOME/bin/"
    rm "$HOME/bin/ark"
    PATH="$HOME/.local/bin:$HOME/bin"
    add_ark() { ln -s /usr/bin/ark "$HOME/bin/ark"; }
    open_app() { "$tests/drive.sh" "wait 4000;quit" kcmshell6 kcm_users >>"$HOME/users.log" 2>&1; }
    local all="bluetooth,dolphin,file-dialog,haruna,info-center,konsole,system-monitor,system-settings,users,volume-control,wifi-ethernet"
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "without Ark, the others are chosen" [ "$(chosen)" = "$all" ]
    open_app
    check "opening an app changes nothing when there is no new app" [ "$(chosen)" = "$all" -a ! -e "$HOME/.local/bin/ark" ]
    add_ark
    open_app
    check "Ark is installed: it is chosen when another app opens" [ "$(chosen)" = "ark,$all" ]
    check "and has its skin" is_ours ark
    check "also from the menu" opens org.kde.ark.desktop ark/run.sh

    rm "$HOME/bin/ark"
    "$installed/shared/menu.sh"
    check "Ark is removed: its menu entry is gone" [ ! -e "$entries/org.kde.ark.desktop" -a ! -e "$HOME/.local/bin/ark" ]
    add_ark
    open_app
    check "Ark is installed again: it has its skin again" is_ours ark

    open_page later-off "$down;choose Ark;$apply"
    check "page: Ark switched off" [ "$(chosen)" = "$all" -a "$(chosen Off)" = ark ]
    open_app
    check "it stays off when another app opens" is_normal ark
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1
    check "and after an update" [ "$(chosen)" = "$all" -a "$(chosen Off)" = ark ]

    rm "$HOME/bin/ark"
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Off ""
    add_ark
    open_page later-page "$down"
    check "the page itself also finds a new app" [ "$(chosen)" = "ark,$all" ]

    # As left by a version that did not write down what is off.
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Apps "$all"
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Off --delete
    sed -i 's/--if-new/--other/g' "$installed/shared/menu.sh"
    "$project/install.sh" >"$HOME/install.log" 2>&1
    check "an update from an older version does not switch Ark on" [ "$(chosen)" = "$all" -a "$(chosen Off)" = ark ]
    rm -r "$installed/skins/ark"
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Off ""
    "$project/install.sh" >"$HOME/install.log" 2>&1
    check "nor does an update that brings the skin" [ "$(chosen)" = "$all" -a "$(chosen Off)" = ark ]

    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Apps ""
    kwriteconfig6 --file "$HOME/.config/katerialreskinrc" --group Default --key Off ""
    "$installed/shared/menu.sh" --if-new
    check "with all skins off, a new app stays normal" [ -z "$(chosen)" ]
}

# ── A page that does not work ────────────────────────────────────────────────

broken() {
    new_home broken
    echo n | "$project/install.sh" >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "no means no" [ -z "$(chosen)" ]
    check "only System Settings has a stand-in" [ "$(ls "$HOME/.local/bin")" = systemsettings ]

    sed -i 's|setButtons(Apply . Default);|&\n        QTimer::singleShot(0, [] { abort(); });|' "$installed/shared/settings/page.cpp"
    open_page old-page "wait 100"
    check "after an update, System Settings opens without waiting" has_picture old-page
    check "and the page is built for the next time" is_built
    open_page page-crashes "wait 100"
    check "the page crashes: System Settings opens without it" has_picture page-crashes
    check "and says so" says page-crashes "Opened System Settings without it"

    rm -r "$build"
    printf '#!/bin/sh\ntouch "$HOME/opened"\n' >"$HOME/app"
    chmod +x "$HOME/app"
    PATH="$HOME:$PATH" "$installed/shared/launch.sh" "$installed/shared" app 2>/dev/null &
    sleep 4
    check "the skin is being built" [ -d "$build.new" ]
    kill $!
    wait $!
    sleep 1
    check "stopped while it builds: no app opens" [ ! -e "$HOME/opened" ]
    check "and the build is stopped too" [ -z "$(pgrep -f "$build.new")" ]
    check "and it does not count as failed" [ ! -e "$XDG_CACHE_HOME/katerial-reskin/failed" ]
    PATH="$HOME:$PATH" "$installed/shared/launch.sh" "$installed/shared" app 2>/dev/null
    check "the next start builds the skin and opens the app" [ -e "$HOME/opened" -a -s "$build/versions" ]
    rm -r "$build"
    echo 'this does not compile' >>"$installed/shared/settings/page.cpp"
    open_page no-page "wait 100"
    check "the page cannot be built: System Settings opens without it" has_picture no-page
    check "it really could not be built" [ ! -e "$build" ]
}

everyday >"$homes/everyday.txt" &
broken >"$homes/broken.txt" &
basic_look >"$homes/basic.txt" &
services >"$homes/services.txt" &
later >"$homes/later.txt" &
wait
cat "$homes/everyday.txt" "$homes/basic.txt" "$homes/services.txt" "$homes/later.txt" "$homes/broken.txt"
! grep -q '^FAILED' "$homes"/*.txt
