#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# KDE's Info Center
here="$(cd "$(dirname "$0")" && pwd)"
exec "$here/../../shared/launch.sh" "$here" kinfocenter "$@"
