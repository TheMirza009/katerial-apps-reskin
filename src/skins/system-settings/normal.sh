#!/usr/bin/env bash
# KDE's System Settings in its normal style, with only the Katerial Reskin page added
shared="$(cd "$(dirname "$0")/../../shared" && pwd)"
source "$shared/common.sh"
settings="$(real_command systemsettings)"
page="${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin/build/page"

# After an update the page is built again, for the next time. This does not wait for it.
"$shared/launch.sh" --build </dev/null >/dev/null 2>&1 &
[[ -d "$page" ]] || exec "$settings" "$@"

# The page makes this file when it opens, and deletes it once it works.
export KATERIAL_PAGE_OPENING KATERIAL_SHARED="$shared"
KATERIAL_PAGE_OPENING="$(mktemp -u -p "${XDG_RUNTIME_DIR:-/tmp}" katerial-page-XXXXXX)"
status=0
QT_PLUGIN_PATH="$page${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" "$settings" "$@" || status=$?
if [[ -f "$KATERIAL_PAGE_OPENING" ]]; then
    rm "$KATERIAL_PAGE_OPENING"
    if crashed $status; then
        say "The Katerial Reskin page crashed. Opened System Settings without it."
        exec "$settings"
    fi
fi
exit $status
