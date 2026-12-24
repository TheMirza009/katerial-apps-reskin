#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes the user's menu entries and commands fit the choice on the Katerial Reskin page. An app that
# opens with the skin gets a changed copy of its menu entry, and a stand-in for its command in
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
    SCRIPT="\"$1\"" MARK="$mark" ACTIONS="$actions" awk '
        /^(Actions|TryExec)=/ { next }
        /^Exec=/ { sub(/^Exec=[^ ]+/, ""); $0 = "Exec=" ENVIRON["SCRIPT"] $0 }
        { print }
        $0 == "[Desktop Entry]" { print ENVIRON["MARK"]; if (ENVIRON["ACTIONS"]) print "Actions=" ENVIRON["ACTIONS"] }
    ' <<<"$file"
    [[ -z "${2:-}" ]] || printf '\n[Desktop Action without-skin]\nName=Open Without the Skin\nExec="%s"\n' "$2"
}

chosen=" $(sed -n 's/^Apps=//p' "${XDG_CONFIG_HOME:-$HOME/.config}/katerialreskinrc" 2>/dev/null | tr ',' ' ' || true) "
IFS=: read -ra system <<<"${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"

for folder in "$skins"/*/; do
    app="$(basename "$folder")"
    read -ra command < <(sed -n 's/^Exec=//p' "$folder/app.desktop")
    normal="$(real_command "${command[0]}")"
    [[ -n "$normal" ]] || continue # the app is not installed
    [[ ! -x "$skins/$app/normal.sh" ]] || normal="$skins/$app/normal.sh"
    if [[ "$chosen" == *" $app "* ]]; then
        scripts=("$skins/$app/run.sh" "$normal")
    elif [[ "$normal" == "$skins/"* ]]; then
        scripts=("$normal")
    else
        continue
    fi
    mkdir -p "$entries" "$commands"
    [[ -e "$commands/${command[0]}" ]] || ln -s "$shared/command.sh" "$commands/${command[0]}"
    [[ ${#command[@]} == 1 ]] || continue # a page of System Settings has no menu entry
    for entry in "${system[@]/%//applications}"; do
        for file in $(cd "$entry" 2>/dev/null && grep -lE "^Exec=(/usr/bin/)?${command[0]}( %[a-zA-Z])?\$" *.desktop); do
            [[ -e "$entries/$file" ]] || open_with "${scripts[@]}" <"$entry/$file" >"$entries/$file"
        done
    done
done
