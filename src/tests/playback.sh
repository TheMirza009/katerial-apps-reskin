#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Compares playback in the normal Haruna and the skinned one, on your own screen: a generated video plays
# for 30 seconds in each, without sound and with throwaway settings. Prints the dropped frames and the
# processor time of both. Do not cover the window or use the computer meanwhile.
#   playback.sh [seconds]
set -euo pipefail
src="$(cd "$(dirname "$0")/.." && pwd)"
seconds="${1:-30}"
export XDG_CACHE_HOME="$src/build/cache"
"$src/shared/launch.sh" --build
folder="$(mktemp -d)"
echo "Making the video…"
ffmpeg -loglevel error -f lavfi -i "testsrc2=size=1920x1080:rate=60:duration=$((seconds + 15))" -c:v libx264 -preset ultrafast -pix_fmt yuv420p "$folder/video.mp4"

play() { # name, command
    local home="$folder/$1"
    mkdir -p "$home/.config/haruna" "$home/.local/share"
    cp ~/.config/kdeglobals "$home/.config/" 2>/dev/null || true
    printf '[Command_1]\nCommand=set input-ipc-server %s\nOsdMessage=\nSetOnStartup=true\nType=startup\n\n[Command_2]\nCommand=set mute yes\nOsdMessage=\nSetOnStartup=true\nType=startup\n' \
        "$home/mpv" >"$home/.config/haruna/custom-commands.conf"
    HOME="$home" XDG_CONFIG_HOME="$home/.config" XDG_DATA_HOME="$home/.local/share" XDG_STATE_HOME="${XDG_STATE_HOME:-$HOME/.local/state}" \
        "$2" "$folder/video.mp4" >"$home/log" 2>&1 &
    python3 - "$1" "$home/mpv" "$seconds" <<'PYTHON'
import json, os, signal, socket, sys, time
name, path, seconds = sys.argv[1], sys.argv[2], int(sys.argv[3])
mpv = socket.socket(socket.AF_UNIX)
for _ in range(100):
    try: mpv.connect(path); break
    except OSError: time.sleep(0.2)
else: sys.exit(f"{name}: Haruna did not start playing")
lines = mpv.makefile()
def get(name):
    mpv.sendall((json.dumps({"command": ["get_property", name]}) + "\n").encode())
    while True:
        answer = json.loads(lines.readline())
        if "error" in answer: return answer.get("data")
def used(pid):
    fields = open(f"/proc/{pid}/stat").read().rsplit(")", 1)[1].split()
    return (int(fields[11]) + int(fields[12])) / os.sysconf("SC_CLK_TCK")
def state(): return used(pid), (get("frame-drop-count") or 0) + (get("decoder-frame-drop-count") or 0), get("time-pos") or 0, time.monotonic()
pid = get("pid")
time.sleep(5) # the start is not measured
before = state(); time.sleep(seconds); after = state()
cpu, dropped, played, passed = (b - a for a, b in zip(before, after))
print(f"{name:8} dropped frames: {dropped:4}   processor: {100 * cpu / passed:6.1f} %   played {played:.1f} of {passed:.1f} s   decoder: {get('hwdec-current')}")
os.kill(pid, signal.SIGTERM)
PYTHON
    wait || true
}

play normal /usr/bin/haruna
play skin "$src/skins/haruna/run.sh"
echo "Good: the skin drops at most 2 more frames and needs at most 5 more points of processor time."
