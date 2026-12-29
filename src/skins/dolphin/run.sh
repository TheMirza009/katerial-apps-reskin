#!/usr/bin/env bash
# KDE's file manager. Always a window of its own: else a Dolphin that is already open without the skin may take over.
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_VIEW=surface_container_lowest # the file area is darker than the window
export KATERIAL_OPENS_APPS=yes # files open in other apps, which must not get the skin
exec "$here/../../shared/launch.sh" "$here" dolphin --new-window "$@"
