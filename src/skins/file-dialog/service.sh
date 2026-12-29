#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# KDE's service that shows the open and save dialog of browsers and other apps, started by D-Bus; see menu.sh.
here="$(cd "$(dirname "$0")" && pwd)"
source "$here/../../shared/common.sh"
read -ra portal < <(service_command org.freedesktop.impl.portal.desktop.kde)
# On Plasma it also tells all other apps the accent colour, and the skin would change that.
[[ "${XDG_CURRENT_DESKTOP:-}" != *KDE* ]] || exec "${portal[@]}"
export KATERIAL_OPENS_APPS=yes KATERIAL_NO_WAIT=yes # apps that start would wait for it
exec "$here/../../shared/launch.sh" "$here" "${portal[@]}"
