#!/usr/bin/env bash
# KDE's System Monitor
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_HIGHLIGHT=primary # KDE's charts are drawn in the highlight colour
exec "$here/../../shared/launch.sh" "$here" plasma-systemmonitor "$@"
