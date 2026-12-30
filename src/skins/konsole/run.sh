#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# KDE's terminal. The terminal itself keeps the look of its profile.
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_OPENS_APPS=yes # programs started in the terminal must not get the skin
exec "$here/../../shared/launch.sh" "$here" konsole "$@"
