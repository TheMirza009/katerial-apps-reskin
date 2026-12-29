#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# KDE's archive manager.
here="$(cd "$(dirname "$0")" && pwd)"
export KATERIAL_VIEW=surface_container_lowest KATERIAL_OPENS_APPS=yes
exec "$here/../../shared/launch.sh" "$here" ark "$@"
