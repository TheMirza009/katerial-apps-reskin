#!/usr/bin/env bash
# KDE's Users settings
here="$(cd "$(dirname "$0")" && pwd)"
exec "$here/../../shared/launch.sh" "$here" kcmshell6 kcm_users "$@"
