#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Asks for a file dialog as a browser does, on the private D-Bus of drive.sh.
#   ask_service.sh open-folder* <folder>          prints which programs answered
#   ask_service.sh switch <folder> <menu.sh>      switches the skin off and on while it runs, and prints how it looks each time
dbus-update-activation-environment --all
service=org.freedesktop.impl.portal.desktop.kde
ask() {
    gdbus call --session --timeout 40 --dest $service --object-path /org/freedesktop/portal/desktop \
        --method org.freedesktop.impl.portal.FileChooser.OpenFile "/test/request$RANDOM" app "" "Open Folder" "{'directory': <true>, 'current_folder': <b'$1'>}" &
}
style() { tr '\0' '\n' <"$1/environ" | sed -n 's/^QT_STYLE_OVERRIDE=//p'; }

if [[ "$1" == switch ]]; then
    before=""
    for apps in file-dialog "" file-dialog file-dialog; do
        kwriteconfig6 --file katerialreskinrc --group Default --key Apps "$apps"
        "$3"
        sleep 1
        ask "$2"
        sleep 4
        process="$(busctl --user status $service | sed -n 's/^PID=//p')"
        if [[ "$process" == "$before" ]]; then echo "look: same"
        elif [[ "$(style "/proc/$process")" == Katerial ]]; then echo "look: skin"
        else echo "look: normal"; fi
        before="$process"
    done
    kill "$process"
    exit
fi

ask "$2"
sleep 6
for process in /proc/[0-9]*; do
    grep -qzxF "HOME=$HOME" "$process/environ" 2>/dev/null || continue
    command="$(tr '\0' ' ' <"$process/cmdline")"
    [[ "$command" != *portal-kde* ]] || echo "$command style=$(style "$process")"
done
sleep 9
