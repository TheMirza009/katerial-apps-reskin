#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# KDE's video player. The video itself is not touched. controls/ holds parts that only Haruna uses.
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_OPENS_APPS=yes # programs opened from Haruna must not get the skin
exec "$here/../../shared/launch.sh" "$here" haruna "$@"
