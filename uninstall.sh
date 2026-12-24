#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Takes away everything that install.sh and the Katerial Reskin page have made. Everything opens as it did before.
set -euo pipefail
data="${XDG_DATA_HOME:-$HOME/.local/share}"
target="$data/katerial-reskin"
menu="$target/shared/menu.sh"
[[ -f "$menu" ]] || menu="$(dirname "$0")/src/shared/menu.sh" # the folder was deleted by hand
"$menu" --remove
rm -rf "$target" "${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin"
rm -f "${XDG_CONFIG_HOME:-$HOME/.config}/katerialreskinrc" "$data/icons/hicolor/scalable/apps/katerial-reskin.svg"
echo "Katerial Reskin is removed."
