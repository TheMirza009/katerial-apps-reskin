#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Makes dark.json and light.json from the wallpaper with Matugen, for desktops where nothing else does.
#   wallpaper.sh <folder>
# Fails if it cannot find a wallpaper; the built-in colours are used then. Uses its own Matugen
# settings, so nothing outside the folder is written.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
folder="$1"

case "${XDG_CURRENT_DESKTOP:-}" in
    *KDE*) image="$(sed -n 's/^Image=//p' "${XDG_CONFIG_HOME:-$HOME/.config}/plasma-org.kde.plasma.desktop-appletsrc" | head -n 1)" ;;
    *GNOME*) image="$(gsettings get org.gnome.desktop.background picture-uri | tr -d "'")" ;;
    *) image="$(sed -nE 's/^\s*(path\s*=|wallpaper\s*=[^,]*,)\s*//p' "${XDG_CONFIG_HOME:-$HOME/.config}/hypr/hyprpaper.conf" | head -n 1)" ;;
esac
image="${image#file://}"
image="$(printf '%b' "${image//%/\\x}")" # %20 is a space
image="${image/#\~/$HOME}"
# KDE's own wallpapers are folders with a picture for each screen size.
[[ ! -d "$image" ]] || image="$(find "$image/contents/images" -type f | sort -V | head -n 1)"
[[ -f "$image" ]]

# Only again when the wallpaper has changed, and by one app at a time.
mkdir -p "$folder"
exec 9>"$folder/lock"
flock 9
made_from="$(stat -Lc '%n %Y' "$image")"
[[ ! -f "$folder/light.json" || "$(cat "$folder/made_from" 2>/dev/null)" != "$made_from" ]] || exit 0

echo "[config]" >"$folder/matugen.toml"
for mode in dark light; do
    sed "s/MODE/$mode/" "$here/template.json" >"$folder/$mode.template"
    printf "[templates.%s]\ninput_path = '''%s'''\noutput_path = '''%s'''\n" \
        "$mode" "$folder/$mode.template" "$folder/$mode.json" >>"$folder/matugen.toml"
done
# Newer versions want to know which of the picture's colours to use, older ones do not have that option.
make=(timeout 20 matugen --config "$folder/matugen.toml" image "$image")
"${make[@]}" --source-color-index 0 </dev/null || "${make[@]}" </dev/null
[[ -s "$folder/dark.json" && -s "$folder/light.json" ]]
echo "$made_from" >"$folder/made_from"
