#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the user's menu entries and commands fit the choice on the Material Reskin page. An app that
# opens with the skin or the basic look gets a changed copy of its menu entry, and a stand-in for its command in
# ~/.local/bin (see command.sh). System Settings always gets them, because without the skin it
# still has our page (see its normal.sh). A skin with X-Katerial-DBus in its app.desktop also answers that
# D-Bus service, with its service.sh. Files that are not ours are left alone.
# An app that was installed after the choice gets its skin too, when others have theirs.
#   menu.sh             makes everything again
#   menu.sh --if-new    only when an app was installed since the last time
#   menu.sh --remove
set -euo pipefail
shopt -s nullglob
shared="$(cd "$(dirname "$0")" && pwd)"
skins="$(cd "$shared/../skins" && pwd)"
source "$shared/common.sh"
entries="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
commands="$HOME/.local/bin"
services="${XDG_DATA_HOME:-$HOME/.local/share}/dbus-1/services" # these come before the system's
mark="X-Katerial-Reskin=true"

# Two apps may open at the same moment.
cache="${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin"
mkdir -p "$cache"
exec 8>"$cache/menu.lock"
flock 8

# ── Apps that were installed since the last time ─────────────────────────────

IFS=: read -ra system <<<"${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"

# Whether an app that is chosen has what this script makes for it, or something of the user's in its place.
is_ready() {
    local command service
    read -r command _ < <(sed -n 's/^Exec=//p' "$1") || true
    service="$(sed -n 's/^X-Katerial-DBus=//p' "$1")"
    [[ -z "$command" || -e "$commands/$command" ]] || return 1
    [[ -z "$service" ]] || grep -qsxF "Name=$service" "$services"/*.service /dev/null
}

added="" changed=""
skinned=" $(chosen Apps) " off=" $(chosen Off) "
if [[ "${1:-}" != --remove && -n "${skinned// }" ]]; then
    for file in "$skins"/*/app.desktop; do
        app="$(basename "$(dirname "$file")")"
        [[ "$off" != *" $app "* ]] && is_installed "$file" || continue
        if [[ "$skinned" != *" $app "* ]]; then added+="$app "
        elif ! is_ready "$file"; then changed=yes; fi # it was removed for a while
    done
fi
if [[ -n "$added" ]]; then
    skinned+="$added"
    kwriteconfig6 --file katerialreskinrc --group Default --key Apps "$(tr -s ' ' '\n' <<<"$skinned" | sed '/^$/d' | sort | paste -sd,)"
fi
[[ "${1:-}" != --if-new || -n "$added$changed" ]] || exit 0

# ── Take away what an earlier run made ───────────────────────────────────────

for entry in "$entries"/*.desktop; do
    if grep -qxF "$mark" "$entry"; then rm "$entry"; fi
done
our_services() { grep -lsxF "# $mark" "$services"/*.service /dev/null | sed 's|.*/||; s|[.]service$||' || true; }
answered="$(our_services)"
for file in "$services"/*.service; do
    if grep -qxF "# $mark" "$file"; then rm "$file"; fi
done
for link in "$commands"/*; do
    if [[ -L "$link" && "$(readlink "$link")" == */shared/command.sh ]]; then rm "$link"; fi
done

# Lets D-Bus read its services again, and ends those that we now answer, or no longer do. They start again when an app
# needs them. One that did not change stays, with its open dialogs.
call_bus() { timeout 5 gdbus call --session --dest org.freedesktop.DBus --object-path /org/freedesktop/DBus --method "org.freedesktop.DBus.$1" "${@:2}" 2>/dev/null; }
restart_services() {
    local name process
    call_bus ReloadConfig >/dev/null || return 0 # there is no D-Bus
    for name in $(printf '%s\n' $answered $(our_services) | sort | uniq -u); do
        process="$(call_bus GetConnectionUnixProcessID "$name" | grep -oE '[0-9]+' | tail -n 1)" || continue # it is not running
        kill "$process" || true
    done
}
[[ "${1:-}" != --remove ]] || { restart_services; exit 0; }

# ── Make them again ──────────────────────────────────────────────────────────

# Prints a path for an Exec line, in quotes only when it needs them: xdg-mime cannot read a path in quotes, and then
# names another app as the default.
exec_path() { if [[ "$1" =~ ^[[:alnum:]/._+-]+$ ]]; then echo "$1"; else echo "\"$1\""; fi; }

# Reads a desktop file and writes one that opens a script. If that is the skin, the normal app is
# in the right-click menu. Menus hide it again when that app is removed later (TryExec).
#   open_with <script> [normal command]
open_with() {
    local file actions
    file="$(cat)"
    actions="$(sed -n 's/^Actions=//p' <<<"$file" | head -n 1)${2:+without-skin;}"
    SCRIPT="$1" NORMAL="${2:-}" MARK="$mark" ACTIONS="$actions" awk '
        /^(Actions|TryExec|DBusActivatable)=/ { next }
        /^Exec=/ { sub(/^Exec=[^ ]+/, ""); $0 = "Exec=" ENVIRON["SCRIPT"] $0 }
        { print }
        $0 == "[Desktop Entry]" { print ENVIRON["MARK"]; if (ENVIRON["NORMAL"]) print "TryExec=" ENVIRON["NORMAL"]; if (ENVIRON["ACTIONS"]) print "Actions=" ENVIRON["ACTIONS"] }
    ' <<<"$file"
    [[ -z "${2:-}" ]] || printf '\n[Desktop Action without-skin]\nName=Open Without the Skin\nExec=%s\n' "$(exec_path "$2")"
}

# Makes the stand-in for a command.
link_command() {
    mkdir -p "$commands"
    [[ -e "$commands/$1" ]] || ln -s "$shared/command.sh" "$commands/$1"
}

# Makes the copies of a command's menu entries.
#   copy_entries <command> <script> [normal command]
copy_entries() {
    local folder file
    mkdir -p "$entries"
    for folder in "${system[@]/%//applications}"; do
        for file in $(cd "$folder" 2>/dev/null && grep -lE "^Exec=(/usr/bin/)?$1( %[a-zA-Z])?\$" *.desktop); do
            [[ -e "$entries/$file" ]] || open_with "${@:2}" <"$folder/$file" >"$entries/$file"
        done
    done
}

# Answers a D-Bus service instead of the system.
#   answer_service <name> <script>
answer_service() {
    mkdir -p "$services"
    grep -qsxF "Name=$1" "$services"/*.service /dev/null || printf '[D-BUS Service]\n# %s\nName=%s\nExec=%s\n' "$mark" "$1" "$(exec_path "$2")" >"$services/$1.service"
}

for folder in "$skins"/*/; do
    app="$(basename "$folder")"
    [[ -f "$folder/app.desktop" ]] || continue # only opened by its run.sh
    is_installed "$folder/app.desktop" || continue
    service="$(sed -n 's/^X-Katerial-DBus=//p' "$folder/app.desktop")"
    [[ -z "$service" || "$skinned" != *" $app "* ]] || answer_service "$service" "$skins/$app/service.sh"
    read -ra command < <(sed -n 's/^Exec=//p' "$folder/app.desktop") || continue # the file dialog is only a service
    normal="$(real_command "${command[0]}")"
    [[ ! -x "$skins/$app/normal.sh" ]] || normal="$skins/$app/normal.sh"
    if [[ "$skinned" == *" $app "* ]]; then
        scripts=("$(exec_path "$skins/$app/run.sh")" "$normal")
    elif [[ "$normal" == "$skins/"* ]]; then
        scripts=("$(exec_path "$normal")")
    else
        continue
    fi
    link_command "${command[0]}"
    [[ ${#command[@]} == 1 ]] || continue # a page of System Settings has no menu entry
    copy_entries "${command[0]}" "${scripts[@]}"
done

for command in $(chosen Basic); do
    normal="$(real_command "$command")"
    [[ -n "$normal" ]] || continue
    link_command "$command"
    copy_entries "$command" "$(exec_path "$shared/launch.sh") --basic $command" "$normal"
done
restart_services
