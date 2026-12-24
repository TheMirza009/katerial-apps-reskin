#!/usr/bin/env bash
# KDE's System Settings
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_ALSO="$here/../wifi-ethernet" # the Wi-Fi & Networking page
exec "$here/../../shared/launch.sh" "$here" systemsettings "$@"
