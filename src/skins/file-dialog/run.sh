#!/usr/bin/env bash
# KDE's open and save dialog, opened by kdialog. Without arguments it opens a file from your home folder.
here="$(cd "$(dirname "$0")" && pwd)"
[[ $# -gt 0 ]] || set -- --title "Open File" --getopenfilename "$HOME"
exec "$here/../../shared/launch.sh" "$here" kdialog "$@"
