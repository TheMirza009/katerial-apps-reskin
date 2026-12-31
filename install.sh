#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Installs the skins for the current user, without a password. Run it again to update.
#   install.sh [--yes | --no]   answers its question without asking: about the default apps the first time, and
#                               about installing again when this version is already installed
# An update keeps your earlier choice. uninstall.sh takes everything away again.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
data="${XDG_DATA_HOME:-$HOME/.local/share}"
target="$data/katerial-reskin"
cache="${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin"
source "$here/src/shared/common.sh"

case "${1:-}" in
    --yes) answer=y ;;
    --no) answer=n ;;
    "") answer="" ;;
    *) echo "Usage: install.sh [--yes | --no]"; exit 2 ;;
esac

# ── Is there something to do? ────────────────────────────────────────────────

version="$(cat "$here/src/shared/version.txt")"

# Whether the installed files are the same as these, and their build still fits this computer.
is_up_to_date() {
    local part
    [[ "$(cat "$target/shared/version.txt" 2>/dev/null)" == "$version" ]] || return 1
    for part in shared skins; do diff -rq "$here/src/$part" "$target/$part" >/dev/null || return 1; done
    for part in uninstall.sh LICENSE; do cmp -s "$here/$part" "$target/$part" || return 1; done
    "$target/shared/launch.sh" --is-built 2>/dev/null
}

if is_up_to_date; then
    echo "Material Reskin $version is already installed, and nothing has to be built."
    again="$answer"
    [[ -n "$again" ]] || read -rp "Install it again anyway? [y/N] " again || again=n # nobody to ask
    if [[ ! "$again" =~ ^[Yy] ]]; then echo "Nothing was changed."; exit 0; fi
elif [[ -d "$target" ]]; then
    old="$(cat "$target/shared/version.txt" 2>/dev/null || true)"
    if [[ "$old" == "$version" ]]; then echo "Installing Material Reskin $version again, because its files or its build are not up to date."
    else echo "Installing Material Reskin $version. Version ${old:-0.11.0 or older} was installed."; fi
else
    echo "Installing Material Reskin $version."
fi

# ── Which apps open with the skin ────────────────────────────────────────────

if [[ ! -d "$target" ]]; then
    apps="" names=""
    for file in "$here"/src/skins/*/app.desktop; do
        is_installed "$file" || continue
        apps+="${apps:+,}$(basename "$(dirname "$file")")"
        names+="${names:+, }$(sed -n 's/^Name=//p' "$file")"
    done
    if [[ -z "$answer" ]]; then
        echo "The skin is made for these apps: $names."
        read -rp "Open these apps with the skin by default? You can change this later in System Settings. [Y/n] " answer || answer=n # nobody to ask
    fi
    [[ ! "$answer" =~ ^[Nn] ]] || apps=""
    kwriteconfig6 --file katerialreskinrc --group Default --key Apps "$apps"
    kwriteconfig6 --file katerialreskinrc --group Default --key Off ""
else
    # menu.sh gives apps that are installed later their skin. An update does not do that by itself for an app that was
    # already there: not for a skin that is new, and not for one that was left out before Off was written down.
    off="$(chosen Off)"
    for file in "$here"/src/skins/*/app.desktop; do
        app="$(basename "$(dirname "$file")")"
        [[ " $(chosen Apps) $off " != *" $app "* ]] && is_installed "$file" || continue
        [[ -d "$target/skins/$app" ]] && grep -q -- --if-new "$target/shared/menu.sh" || off+=" $app"
    done
    kwriteconfig6 --file katerialreskinrc --group Default --key Off "$(xargs <<<"$off" | tr ' ' ',')"
fi
if [[ -d "$target" && -n "$(chosen Basic)" ]]; then
    basic="" # without the apps that have a skin of their own now
    for command in $(chosen Basic); do
        ! grep -q "^$command " "$here/src/shared/basic.txt" || basic+="${basic:+,}$command"
    done
    kwriteconfig6 --file katerialreskinrc --group Default --key Basic "$basic"
fi

# ── Install ──────────────────────────────────────────────────────────────────

rm -rf "$target.new"
mkdir -p "$target.new"
cp -r "$here/src/shared" "$here/src/skins" "$here/uninstall.sh" "$here/LICENSE" "$target.new/"
rm -rf "$target"
mv "$target.new" "$target"

# Build it now, so the first app opens quickly and missing packages show up here.
rm -f "$cache/failed"
if ! "$target/shared/launch.sh" --build; then
    echo "Not finished: the skin cannot be built yet, so your apps open without it. Fix the problem above and run"
    echo "install.sh again. The packages you need are in README.md. Details are in $cache/build.log"
    exit 1
fi
mkdir -p "$data/icons/hicolor/scalable/apps" # for our page when System Settings has its normal style
cp "$cache/build/share/icons/KaterialReskin/symbols/katerial-reskin.svg" "$data/icons/hicolor/scalable/apps/"
"$target/shared/menu.sh"

echo
echo "Material Reskin $version is installed. Choose the colours and which apps open with the skin in System Settings, under Colours & Themes > Material Reskin."
if [[ "$(readlink -f "$(command -v systemsettings)")" != "$target/shared/command.sh" ]]; then
    echo "For now this only works from your app menu. Buttons and shortcuts follow when ~/.local/bin comes first in your PATH; on some systems logging in again is enough."
fi
echo "To remove everything, run $target/uninstall.sh"
