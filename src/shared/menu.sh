#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the user's menu entries and commands fit the choice on the Katerial Reskin page. An app that
# opens with the skin or the basic look gets a changed copy of its menu entry, and a stand-in for its command in
# ~/.local/bin (see command.sh). System Settings always gets them, because without the skin it
# still has our page (see its normal.sh). A skin with X-Katerial-DBus in its app.desktop also answers that
# D-Bus service, with its service.sh. Files that are not ours are left alone.
#   menu.sh [--remove]
set -euo pipefail
shopt -s nullglob
shared="$(cd "$(dirname "$0")" && pwd)"
skins="$(cd "$shared/../skins" && pwd)"
source "$shared/common.sh"
entries="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
commands="$HOME/.local/bin"
services="${XDG_DATA_HOME:-$HOME/.local/share}/dbus-1/services" # these come before the system's
mark="X-Katerial-Reskin=true"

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

# Reads a desktop file and writes one that opens a script. If that is the skin, the normal app is
# in the right-click menu.
#   open_with <script> [normal command]
open_with() {
    local file actions
    file="$(cat)"
    actions="$(sed -n 's/^Actions=//p' <<<"$file" | head -n 1)${2:+without-skin;}"
    SCRIPT="$1" MARK="$mark" ACTIONS="$actions" awk '
        /^(Actions|TryExec|DBusActivatable)=/ { next }
        /^Exec=/ { sub(/^Exec=[^ ]+/, ""); $0 = "Exec=" ENVIRON["SCRIPT"] $0 }
        { print }
        $0 == "[Desktop Entry]" { print ENVIRON["MARK"]; if (ENVIRON["ACTIONS"]) print "Actions=" ENVIRON["ACTIONS"] }
    ' <<<"$file"
    [[ -z "${2:-}" ]] || printf '\n[Desktop Action without-skin]\nName=Open Without the Skin\nExec="%s"\n' "$2"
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
    grep -qsxF "Name=$1" "$services"/*.service /dev/null || printf '[D-BUS Service]\n# %s\nName=%s\nExec="%s"\n' "$mark" "$1" "$2" >"$services/$1.service"
}

IFS=: read -ra system <<<"${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"

skinned=" $(chosen Apps) "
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
        scripts=("\"$skins/$app/run.sh\"" "$normal")
    elif [[ "$normal" == "$skins/"* ]]; then
        scripts=("\"$normal\"")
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
    copy_entries "$command" "\"$shared/launch.sh\" --basic $command" "$normal"
done
restart_services
