#!/usr/bin/env bash
# Runs an app in a private invisible compositor and plays steps in it (see driver/driver.cpp).
#   drive.sh [--fake-bluetooth] "<steps>" <command> [arguments]
# Settings are written to a throwaway folder. Set XDG_STATE_HOME to try other colours, and
# XDG_CACHE_HOME to build the skin again in another folder. For compat.sh:
#   KATERIAL_TEST_CONFIG   a prepared settings folder, used instead of a copy of kdeglobals
#   KATERIAL_TEST_SANDBOX  more bwrap options, to hide files or make folders read-only
#   KATERIAL_TEST_PLATFORM wayland or xcb
#   KATERIAL_TEST_BUS      another config file for the private D-Bus
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
build="$here/../build/driver"
fake=()
if [[ "$1" == --fake-bluetooth ]]; then fake=(python3 "$here/fake_bluetooth.py"); shift; fi
export KATERIAL_STEPS="$1"; shift

mkdir -p "$build"
( flock 9; [[ "$build/generic/libkaterialdriver.so" -nt "$here/driver/driver.cpp" ]] || {
    cmake -S "$here/driver" -B "$build" >/dev/null && cmake --build "$build" >&2; } ) 9>"$build/lock"

config="${KATERIAL_TEST_CONFIG:-}"
if [[ -z "$config" ]]; then
    config="$(mktemp -d)"
    trap 'rm -r "$config"' EXIT
    cp ~/.config/kdeglobals "$config/" 2>/dev/null || true
fi
export XDG_CONFIG_HOME="$config" XDG_STATE_HOME="${XDG_STATE_HOME:-$HOME/.local/state}" XDG_CACHE_HOME="${XDG_CACHE_HOME:-$here/../build/cache}"
mkdir -p "$XDG_CACHE_HOME"
export WLR_BACKENDS=headless WLR_LIBINPUT_NO_DEVICES=1 WLR_RENDERER=pixman
export QT_FORCE_STDERR_LOGGING=1 QT_PLUGIN_PATH="$build" QT_QPA_GENERIC_PLUGINS=katerialdriver
unset DISPLAY
# The Bluetooth kill switch is hardware-wide, so hide it: a test must not switch the real radio.
# The app then says "No Bluetooth adapters found" over the list and has no "Enabled" switch.
sandbox=()
if [[ -e /dev/rfkill || -n "${KATERIAL_TEST_SANDBOX:-}" ]]; then sandbox=(bwrap --dev-bind / / --perms 1777 --tmpfs /tmp/.X11-unix); fi
if [[ -e /dev/rfkill ]]; then sandbox+=(--dev-bind /dev/null /dev/rfkill); fi # containers have none
eval "sandbox+=(${KATERIAL_TEST_SANDBOX:-})"
# Ends what still writes to our output after the window has closed: this script would wait for it for ever.
#   end_leftovers, with the output also open as 3
end_leftovers() {
    local pipe signal process
    pipe="$(readlink "/proc/$BASHPID/fd/3")"
    [[ "$pipe" == pipe:* ]] || return 0
    for signal in TERM KILL; do
        for process in $(find /proc/[0-9]*/fd/[12] -lname "${pipe//[\[\]]/?}" 2>/dev/null | cut -d / -f 3 | sort -u); do
            [[ "$process" == "$BASHPID" ]] || ! kill -s "$signal" "$process" 2>/dev/null || sleep 0.5
        done
    done
}
# A session bus of its own, without KDE's services: else opened pages count as the user's "Most used pages".
{
    "${sandbox[@]}" "${fake[@]}" timeout -k 5 "${KATERIAL_TEST_TIMEOUT:-55}" \
        dbus-run-session --config-file="${KATERIAL_TEST_BUS:-$here/session.conf}" -- cage -- env QT_QPA_PLATFORM="${KATERIAL_TEST_PLATFORM:-wayland}" "$@" || true
    end_leftovers 3>&1
} 2>&1 | grep -v '^00:\|^(EE)' || true
