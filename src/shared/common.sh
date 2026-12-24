# SPDX-License-Identifier: GPL-3.0-or-later
# Functions for the scripts that open apps.

# Prints the path of an installed app, and not of our stand-in for it in ~/.local/bin; see command.sh.
real_command() {
    local file
    while read -r file; do
        [[ "$(readlink -f "$file")" == */shared/command.sh ]] || { echo "$file"; break; }
    done < <(type -aP "$1")
}

# Prints what is chosen on the Katerial Reskin page: Apps, which open with their skin, or Basic, which get the basic look.
chosen() { sed -n "s/^$1=//p" "${XDG_CONFIG_HOME:-$HOME/.config}/katerialreskinrc" 2>/dev/null | tr ',' ' '; }

# Shows a message, or only prints it when $quiet is set.
say() {
    echo "Katerial Reskin: $1" >&2
    [[ -z "${quiet:-}" ]] || return 0
    { notify-send -a "Katerial Reskin" "Katerial Reskin" "$1" || timeout 15 kdialog --title "Katerial Reskin" --passivepopup "$1" 10; } >/dev/null 2>&1 &
}

# Whether an exit status is that of a crash: a signal, or KDE's crash handler.
crashed() { [[ " 132 133 134 135 136 139 253 255 " == *" $1 "* ]]; }
