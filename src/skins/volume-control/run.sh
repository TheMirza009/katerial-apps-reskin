#!/usr/bin/env bash
# Volume Control (pavucontrol-qt). Extra arguments go to it, e.g. --tab 3
here="$(cd "$(dirname "$0")" && pwd)"
exec "$here/../../shared/launch.sh" "$here" pavucontrol-qt "$@"
