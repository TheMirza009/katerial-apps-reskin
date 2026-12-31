#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Compares start time and memory of the normal and the skinned apps, one app at a time. Prints the
# middle of a few rounds. Close other heavy programs first.
#   speed.sh [rounds]
set -uo pipefail
tests="$(cd "$(dirname "$0")" && pwd)"
skins="$tests/../skins"
source "$tests/../shared/common.sh"
measure() { # <command ...>: "milliseconds megabytes"
    "$tests/drive.sh" "ready;wait 1500;memory;quit" sh -c 'KATERIAL_TEST_BEGIN=$(date +%s%3N) exec "$@"' _ "$@" \
        | sed -nE 's/.*window after ([0-9]+) ms.*/\1/p; s/.*driver: ([0-9]+) MB.*/\1/p' | tr '\n' ' '
}
middle() { sort -n | awk '{ value[NR] = $1 } END { print value[int((NR + 1) / 2)] }'; }

printf '%-16s %14s %14s %12s %12s\n' App "normal, ms" "skin, ms" "normal, MB" "skin, MB"
measure "$skins/users/run.sh" >/dev/null # builds the skin if needed
for app in volume-control wifi-ethernet bluetooth users system-settings system-monitor dolphin ark konsole info-center haruna; do
    read -ra normal < <(sed -nE 's/.*"\$here" (.*) "\$@"/\1/p' "$skins/$app/run.sh")
    normal[0]="$(real_command "${normal[0]}")" # not our command in ~/.local/bin, if the skins are installed
    plain="" skinned=""
    for ((round = 0; round < ${1:-3}; ++round)); do
        plain+="$(measure "${normal[@]}")"$'\n'
        skinned+="$(measure "$skins/$app/run.sh")"$'\n'
    done
    column() { grep . <<<"$1" | awk "{ print \$$2 }" | middle; }
    printf '%-16s %14s %14s %12s %12s\n' "$app" "$(column "$plain" 1)" "$(column "$skinned" 1)" "$(column "$plain" 2)" "$(column "$skinned" 2)"
done
