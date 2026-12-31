#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Tests the skin on another distro: installs KDE's apps and what the skin needs, then runs compat.sh
# as a made-up user. Only for a throwaway container, started from the project folder:
#   docker run --rm --privileged --user root --entrypoint bash -v "$PWD:/skin" fedora:latest /skin/src/tests/distro.sh [case ...]
# The pictures and logs are put in src/build/pictures/.
set -euo pipefail
[[ -f /.dockerenv || -f /run/.containerenv ]] || { echo "This installs packages and adds a user, so it only runs in a container."; exit 1; }
project="$(cd "$(dirname "$0")/../.." && pwd)"
source /etc/os-release
cases=("$@")
[[ $# -gt 0 ]] || cases=(normal light plasma gnome no-platform-theme scale-1.5 x11 default-apps page-only no-cmake no-dev-files update build-fails part-fails crash)

# ── Packages ─────────────────────────────────────────────────────────────────

case " $ID ${ID_LIKE:-} " in
*" arch "*)
    pacman -Syu --noconfirm --needed cmake gcc make qt6-base qt6-declarative kirigami kiconthemes kconfig kcmutils \
        systemsettings plasma-systemmonitor plasma-nm bluedevil plasma-workspace plasma-desktop plasma-integration pavucontrol-qt dolphin ark konsole kinfocenter haruna kdialog \
        cage grim bubblewrap python-gobject kde-cli-tools accountsservice xorg-xwayland noto-fonts imagemagick mesa pipewire-pulse wireplumber \
        matugen plasma-workspace-wallpapers kvantum qt6ct
    [[ $# -gt 0 ]] || cases+=(wallpaper kvantum qt6ct) ;;
*" fedora "*)
    dnf install -y cmake gcc-c++ make qt6-qtbase-devel qt6-qtbase-private-devel qt6-qtdeclarative-devel kf6-kirigami-devel kf6-kiconthemes-devel kf6-kconfig-devel kf6-kcmutils-devel \
        plasma-systemsettings plasma-systemmonitor plasma-nm bluedevil plasma-workspace plasma-desktop plasma-integration pavucontrol-qt dolphin ark konsole kinfocenter haruna kdialog \
        cage grim bubblewrap python3-gobject kde-cli-tools dbus-daemon accountsservice xorg-x11-server-Xwayland google-noto-sans-fonts ImageMagick \
        mesa-dri-drivers pipewire-pulseaudio wireplumber findutils gawk util-linux diffutils procps-ng ;;
*" suse "*)
    zypper --non-interactive install cmake gcc-c++ make qt6-base-devel qt6-base-private-devel qt6-declarative-devel kf6-kirigami-devel kf6-kiconthemes-devel kf6-kconfig-devel kf6-kcmutils-devel \
        systemsettings6 plasma6-systemmonitor plasma6-nm bluedevil6 plasma6-workspace plasma6-desktop plasma6-integration-plugin pavucontrol-qt dolphin ark konsole kinfocenter6 haruna kdialog \
        cage grim bubblewrap python3-gobject kde-cli-tools6 dbus-1-daemon accountsservice xwayland noto-sans-fonts ImageMagick \
        Mesa-dri pipewire-pulseaudio wireplumber findutils gawk util-linux diffutils procps ;;
*" debian "*)
    export DEBIAN_FRONTEND=noninteractive
    kirigami=(libkirigami-dev libkf6iconthemes-dev libkf6config-dev libkf6kcmutils-dev)
    [[ "$ID" != neon ]] || kirigami=(kf6-kirigami-dev kf6-kiconthemes-dev kf6-kconfig-dev kf6-kcmutils-dev)
    apt-get update
    apt-get install -y cmake g++ make qt6-base-dev qt6-base-private-dev qt6-declarative-dev "${kirigami[@]}" \
        systemsettings plasma-systemmonitor plasma-nm bluedevil plasma-workspace plasma-desktop plasma-integration pavucontrol-qt dolphin ark konsole kinfocenter haruna kdialog \
        cage grim bubblewrap python3-gi kde-cli-tools dbus accountsservice xwayland fonts-noto-core imagemagick \
        libgl1-mesa-dri libegl1 pipewire-pulse wireplumber procps ;;
*) echo "No package list for $PRETTY_NAME"; exit 1 ;;
esac

# ── A made-up user, with the services that the apps talk to ──────────────────

id tester >/dev/null 2>&1 || useradd --create-home --comment "John Doe" tester
install -d -o tester -m 700 /run/user/tester
mkdir -p /run/dbus
[[ -e /run/dbus/system_bus_socket ]] || dbus-daemon --system --fork
rm -rf /home/tester/skin
mkdir /home/tester/skin
cp -r "$project"/{src,install.sh,uninstall.sh,LICENSE} /home/tester/skin/
rm -rf /home/tester/skin/src/build
chown -R tester: /home/tester/skin

# ── Run ──────────────────────────────────────────────────────────────────────

run() { runuser -u tester -- env -i HOME=/home/tester USER=tester PATH="$PATH" LANG=C.UTF-8 XDG_RUNTIME_DIR=/run/user/tester AT_ONCE="${AT_ONCE:-3}" "$@"; }
for service in pipewire wireplumber pipewire-pulse; do run "$service" >/dev/null 2>&1 & done
tests=/home/tester/skin/src/tests
{
    echo "$PRETTY_NAME, $(uname -m), $(run QT_QPA_PLATFORM=offscreen plasmashell --version 2>/dev/null)"
    basename -a $(readlink -e /usr/lib{,64,/*-linux-gnu}/lib{Qt6Core,KirigamiPlatform}.so.6)
} | sort -u | tee /tmp/summary
result=0
run "$tests/compat.sh" "${cases[@]}" 2>&1 | tee -a /tmp/summary || result=1
run "$tests/install_test.sh" 2>&1 | tee -a /tmp/summary || result=1

out="$project/src/build/pictures"
mkdir -p "$out"
cp -r /home/tester/skin/src/build/pictures/. "$out/" 2>/dev/null || true
cp /home/tester/skin/src/build/cache/katerial-reskin/build.log /tmp/summary "$out/" 2>/dev/null || true
chmod -R a+rwX "$project/src/build"
exit "$result"
