#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Stands in for an app's command, so buttons and shortcuts of the desktop open what is chosen on the
# Katerial Reskin page. menu.sh links to it in ~/.local/bin, under the command's name.
shared="$(dirname "$(readlink -f "$0")")"
source "$shared/common.sh"
name="$(basename "$0")"
for app in $(chosen Apps); do
    normal="$(sed -n 's/^Exec=//p' "$shared/../skins/$app/app.desktop")"
    if [[ "$normal" == "$name" ]]; then exec "$shared/../skins/$app/run.sh" "$@"; fi
    if [[ "$normal" == "$name ${1:-}" ]]; then exec "$shared/../skins/$app/run.sh" "${@:2}"; fi # such as kcmshell6 kcm_users
done
[[ " $(chosen Basic) " != *" $name "* ]] || exec "$shared/launch.sh" --basic "$name" "$@"
[[ "$name" != systemsettings ]] || exec "$shared/../skins/system-settings/normal.sh" "$@"
exec "$(real_command "$name")" "$@"
