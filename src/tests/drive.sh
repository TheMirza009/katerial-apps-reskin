#!/usr/bin/env bash
# Runs an app in a private invisible compositor and plays steps in it (see driver/driver.cpp).
#   drive.sh [--fake-bluetooth] "<steps>" <command> [arguments]
# Settings are written to a throwaway folder. Set XDG_STATE_HOME to try other colours.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
build="$here/../build/driver"
fake=()
if [[ "$1" == --fake-bluetooth ]]; then fake=(python3 "$here/fake_bluetooth.py"); shift; fi
export KATERIAL_STEPS="$1"; shift

[[ "$build/generic/libkaterialdriver.so" -nt "$here/driver/driver.cpp" ]] || {
    cmake -S "$here/driver" -B "$build" >/dev/null && cmake --build "$build" >&2; }

config="$(mktemp -d)"
trap 'rm -r "$config"' EXIT
cp ~/.config/kdeglobals "$config/" 2>/dev/null || true
export XDG_CONFIG_HOME="$config" XDG_STATE_HOME="${XDG_STATE_HOME:-$HOME/.local/state}"
export WLR_BACKENDS=headless WLR_LIBINPUT_NO_DEVICES=1 WLR_RENDERER=pixman
export QT_FORCE_STDERR_LOGGING=1 QT_PLUGIN_PATH="$build" QT_QPA_GENERIC_PLUGINS=katerialdriver
unset DISPLAY
# A session bus of its own, without KDE's services: else opened pages count as the user's "Most used pages".
# The Bluetooth kill switch is hardware-wide, so hide it: a test must not switch the real radio.
# The app then says "No Bluetooth adapters found" over the list and has no "Enabled" switch.
bwrap --dev-bind / / --dev-bind /dev/null /dev/rfkill "${fake[@]}" timeout 55 \
    dbus-run-session --config-file="$here/session.conf" -- cage -- env QT_QPA_PLATFORM=wayland "$@" 2>&1 | grep -v '^00:\|^(EE)' || true
