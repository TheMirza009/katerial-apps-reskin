# SPDX-License-Identifier: GPL-3.0-or-later
# Functions for the scripts that open apps.

# Prints the path of an installed app, and not of our stand-in for it in ~/.local/bin; see command.sh.
real_command() {
    local file
    while read -r file; do
        [[ "$(readlink -f "$file")" == */shared/command.sh ]] || { echo "$file"; break; }
    done < <(type -aP "$1")
}

# Prints what is chosen on the Material Reskin page: Apps, which open with their skin, Off, which have one but do not, or
# Basic, which get the basic look. An app in neither Apps nor Off was installed after the choice.
chosen() { sed -n "s/^$1=//p" "${XDG_CONFIG_HOME:-$HOME/.config}/katerialreskinrc" 2>/dev/null | tr ',' ' '; }

# Prints the folder with the built skin of the copy in $shared. A copy beside the installed one, such as the project's,
# has its own: else each would replace the other's build, and an open app would lose the symbols only its copy has.
build_folder() {
    local installed="${XDG_DATA_HOME:-$HOME/.local/share}/katerial-reskin/shared" name=build
    [[ ! -d "$installed" || "$shared" -ef "$installed" ]] || name=build-project
    echo "${XDG_CACHE_HOME:-$HOME/.cache}/katerial-reskin/$name"
}

# Shows a message, or only prints it when $quiet is set.
say() {
    echo "Material Reskin: $1" >&2
    [[ -z "${quiet:-}" ]] || return 0
    { notify-send -a "Material Reskin" "Material Reskin" "$1" || timeout 15 kdialog --title "Material Reskin" --passivepopup "$1" 10; } >/dev/null 2>&1 &
}

# Whether an exit status is that of a crash: a signal, or KDE's crash handler.
crashed() { [[ " 132 133 134 135 136 139 253 255 " == *" $1 "* ]]; }

# Prints how the system starts a D-Bus service, without our own file for it in the home folder.
service_command() {
    local folders folder file
    IFS=: read -ra folders <<<"${XDG_DATA_DIRS:-/usr/local/share:/usr/share}"
    for folder in "${folders[@]}"; do
        for file in "$folder"/dbus-1/services/*.service; do
            grep -qxF "Name=$1" "$file" 2>/dev/null || continue
            sed -n 's/^Exec=//p' "$file"
            return
        done
    done
}

# Whether the app of an app.desktop is installed. One without a command is only a service.
is_installed() {
    local command
    command="$(sed -n 's/^Exec=//p' "$1")"
    if [[ -n "$command" ]]; then [[ -n "$(real_command "${command%% *}")" ]]
    else [[ -n "$(service_command "$(sed -n 's/^X-Katerial-DBus=//p' "$1")")" ]]; fi
}
