#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Installs in throwaway home folders, uses the Katerial Reskin page there in both styles, updates, breaks
# the page and uninstalls. It checks the files after each step. The pictures are in src/build/pictures/install/.
set -uo pipefail
tests="$(cd "$(dirname "$0")" && pwd)"
project="$(cd "$tests/../.." && pwd)"
pictures="$tests/../build/pictures/install"
homes="$(mktemp -d)"
trap 'rm -rf "$homes"' EXIT
rm -rf "$pictures"
mkdir -p "$pictures"
unset XDG_DATA_HOME XDG_CONFIG_HOME XDG_STATE_HOME QT_STYLE_OVERRIDE

switch="choose Open these apps with the skin"
apply="choose Apply;wait 1500"

new_home() { # <name>
    export HOME="$homes/$1" XDG_RUNTIME_DIR="$homes/$1/run" KATERIAL_TEST_CONFIG="$homes/$1/.config"
    export XDG_CACHE_HOME="$HOME/.cache" PATH="$HOME/.local/bin:$PATH"
    installed="$HOME/.local/share/katerial-reskin"
    entries="$HOME/.local/share/applications"
    build="$XDG_CACHE_HOME/katerial-reskin/build"
    mkdir -p "$HOME/.config" "$entries" "$HOME/.local/bin"
    mkdir -m 700 "$XDG_RUNTIME_DIR"
}
check() { # <what> <command ...>
    if "${@:2}"; then echo "ok      $1"; else echo "FAILED  $1"; return 1; fi
}
open_page() { "$tests/drive.sh" "wait 5000;$2;shot $pictures/$1.png;quit" systemsettings kcm_katerialreskin >"$HOME/$1.log" 2>&1; }
chosen() { sed -n 's/^Apps=//p' "$HOME/.config/katerialreskinrc"; }
opens() { [[ "$(sed -n '/^Exec=/{p;q}' "$entries/$1")" == "Exec=\"$installed/skins/$2\""* ]]; } # the entry itself, not its right-click menu
is_ours() { [[ "$(readlink -f "$(type -P "$1")")" == "$installed/shared/command.sh" ]]; }
is_normal() { ! is_ours "$1"; }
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
    local before after
    before="$(own_files)"

    echo | "$project/install.sh" >"$HOME/install.log" 2>&1 || cat "$HOME/install.log"
    check "Enter means yes" [ "$(chosen)" = "bluetooth,system-monitor,system-settings,users,volume-control,wifi-ethernet" ]
    check "System Settings opens with the skin from the menu" opens systemsettings.desktop system-settings/run.sh
    check "System Settings opens with the skin by its command" is_ours systemsettings
    check "a page opens with the skin by its command" is_ours kcmshell6
    check "there are no extra menu entries" [ -z "$(cd "$entries" && ls | grep -i katerial)" ]

    open_page skin-off "$switch;$apply"
    check "page, skinned: switched off" [ -z "$(chosen)" ]
    check "System Settings then opens in the normal style" opens systemsettings.desktop system-settings/normal.sh
    check "and its command still adds the page" is_ours systemsettings
    check "the other apps open as before" is_normal kcmshell6

    open_page normal-on "$switch;choose System Settings;$apply"
    check "page, normal style: switched on without System Settings" [ "$(chosen)" = "bluetooth,system-monitor,users,volume-control,wifi-ethernet" ]
    check "System Settings stays normal" opens systemsettings.desktop system-settings/normal.sh
    check "the others open with the skin" is_ours kcmshell6
    "$project/install.sh" --yes >"$HOME/install.log" 2>&1
    check "an update keeps the choice" [ "$(chosen)" = "bluetooth,system-monitor,users,volume-control,wifi-ethernet" ]

    open_page normal-all "choose System Settings;$apply"
    check "page, normal style: System Settings switched on" opens systemsettings.desktop system-settings/run.sh
    open_page skin-again "wait 100"
    "$tests/drive.sh" "wait 4000;quit" kcmshell6 kcm_users >"$HOME/users.log" 2>&1
    check "closed apps leave no files behind" [ -z "$(ls "$XDG_RUNTIME_DIR" | grep katerial)" ]
    check "the user's own menu entry is kept" [ "$(cat "$entries/pavucontrol-qt.desktop")" = "[Desktop Entry]" ]
    check "the user's own command is kept" is_normal plasma-systemmonitor

    "$installed/uninstall.sh" >/dev/null
    after="$(own_files)"
    check "uninstalling leaves only the user's own files" [ "$before" = "$after" ] || diff <(echo "$before") <(echo "$after")
    check "and no settings or build" [ -z "$(find "$HOME" -iname '*katerial*')" ] || find "$HOME" -iname '*katerial*'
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
    echo 'this does not compile' >>"$installed/shared/settings/page.cpp"
    open_page no-page "wait 100"
    check "the page cannot be built: System Settings opens without it" has_picture no-page
    check "it really could not be built" [ ! -e "$build" ]
}

everyday >"$homes/everyday.txt" &
broken >"$homes/broken.txt" &
wait
cat "$homes/everyday.txt" "$homes/broken.txt" 
! grep -q '^FAILED' "$homes"/*.txt
