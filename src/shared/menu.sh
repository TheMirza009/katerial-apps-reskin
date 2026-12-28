#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the user's menu entries and commands fit the choice on the Katerial Reskin page. An app that
# opens with the skin or the basic look gets a changed copy of its menu entry, and a stand-in for its command in
# ~/.local/bin (see command.sh). System Settings always gets them, because without the skin it
# still has our page (see its normal.sh). Files that are not ours are left alone.
#   menu.sh [--remove]
set -euo pipefail
shopt -s nullglob
shared="$(cd "$(dirname "$0")" && pwd)"
skins="$(cd "$shared/../skins" && pwd)"
source "$shared/common.sh"
entries="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
commands="$HOME/.local/bin"
mark="X-Katerial-Reskin=true"

# ── Take away what an earlier run made ───────────────────────────────────────

for entry in "$entries"/*.desktop; do
    if grep -qxF "$mark" "$entry"; then rm "$entry"; fi
done
for link in "$commands"/*; do
    if [[ -L "$link" && "$(readlink "$link")" == */shared/command.sh ]]; then rm "$link"; fi
done
[[ "${1:-}" != --remove ]] || exit 0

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

IFS=: read -ra system <<<"${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"

skinned=" $(chosen Apps) "
for folder in "$skins"/*/; do
    app="$(basename "$folder")"
    [[ -f "$folder/app.desktop" ]] || continue # only opened by its run.sh, such as the file dialog
    read -ra command < <(sed -n 's/^Exec=//p' "$folder/app.desktop")
    normal="$(real_command "${command[0]}")"
    [[ -n "$normal" ]] || continue # the app is not installed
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
