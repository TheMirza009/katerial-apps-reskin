#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Runs a command with a pretend Bluetooth service on a private bus: one adapter,
four paired devices and one to pair. The real adapter is never reached."""
import os, subprocess, sys, threading
import gi
from gi.repository import Gio, GLib

ADAPTER = "/org/bluez/hci0"
def device(name, icon, connected, battery=None, uuids=(), paired=True):
    return dict(name=name, icon=icon, connected=connected, battery=battery, uuids=list(uuids), paired=paired)
DEVICES = [
    device("Pixel Buds Pro", "audio-headphones", True, 82, ["0000110b-0000-1000-8000-00805f9b34fb"]),
    device("MX Master 3S", "input-mouse", True, 45),
    device("Keychron K2", "input-keyboard", False),
    device("Galaxy S24", "phone", False, None, ["00001105-0000-1000-8000-00805f9b34fb"]),
    device("WH-1000XM5", "audio-headphones", False, paired=False),
]
CLASS = {"audio-headphones": 0x240418, "input-mouse": 0x2580, "input-keyboard": 0x2540, "phone": 0x5A020C}

def objects():
    v = GLib.Variant
    found = {
        "/org/bluez": {"org.bluez.AgentManager1": {}, "org.bluez.ProfileManager1": {}},
        ADAPTER: {"org.bluez.Adapter1": {
            "Address": v("s", "00:11:22:33:44:55"), "Name": v("s", "laptop"), "Alias": v("s", "laptop"), "Class": v("u", 0x1C010C),
            "Powered": v("b", True), "Discoverable": v("b", False), "Pairable": v("b", True), "Discovering": v("b", False),
            "DiscoverableTimeout": v("u", 180), "PairableTimeout": v("u", 0), "UUIDs": v("as", []), "Modalias": v("s", "")}}}
    for i, d in enumerate(DEVICES):
        address = f"AA:BB:CC:00:00:0{i}"
        entry = {"org.bluez.Device1": {
            "Address": v("s", address), "Name": v("s", d["name"]), "Alias": v("s", d["name"]), "Icon": v("s", d["icon"]),
            "Class": v("u", CLASS[d["icon"]]), "Paired": v("b", d["paired"]), "Trusted": v("b", d["paired"]), "Blocked": v("b", False),
            "LegacyPairing": v("b", False), "Connected": v("b", d["connected"]), "UUIDs": v("as", d["uuids"]), "Adapter": v("o", ADAPTER)}}
        if d["battery"] is not None:
            entry["org.bluez.Battery1"] = {"Percentage": v("y", d["battery"])}
        found[f"{ADAPTER}/dev_{address.replace(':', '_')}"] = entry
    return found

STATE = objects()

def reply(connection, message):
    """Answers every call: object lists, properties, and an empty success for the rest."""
    path, member, body = message.get_path(), message.get_member(), message.get_body()
    answer, changed = Gio.DBusMessage.new_method_reply(message), None
    if member == "GetManagedObjects":
        answer.set_body(GLib.Variant("(a{oa{sa{sv}}})", (STATE,)))
    elif member == "GetAll":
        answer.set_body(GLib.Variant("(a{sv})", (STATE.get(path, {}).get(body.unpack()[0], {}),)))
    elif member == "Set":
        interface, key = body.unpack()[:2]
        changed = (interface, {key: body.get_child_value(2).get_variant()})
    elif member in ("Connect", "Disconnect"):
        changed = ("org.bluez.Device1", {"Connected": GLib.Variant("b", member == "Connect")})
    delay = 900 if member == "Connect" else 0 # long enough to see the loading shape
    def send():
        connection.send_message(answer, Gio.DBusSendMessageFlags.NONE)
        if changed and path in STATE:
            STATE[path][changed[0]].update(changed[1])
            print(f"fake bluetooth: {path.rsplit('/')[-1]} {({k: x.unpack() for k, x in changed[1].items()})}", file=sys.stderr)
            connection.emit_signal(None, path, "org.freedesktop.DBus.Properties", "PropertiesChanged",
                                   GLib.Variant("(sa{sv}as)", (changed[0], changed[1], [])))
        return False
    GLib.timeout_add(delay, send)

def on_message(connection, message, incoming, *_):
    if incoming and message.get_message_type() == Gio.DBusMessageType.METHOD_CALL and message.get_interface() != "org.freedesktop.DBus.Peer":
        GLib.idle_add(reply, connection, message)
        return None
    return message

bus = subprocess.Popen(["dbus-daemon", "--session", "--nofork", "--print-address=1"], stdout=subprocess.PIPE, text=True)
address = bus.stdout.readline().strip()
connection = Gio.DBusConnection.new_for_address_sync(
    address, Gio.DBusConnectionFlags.AUTHENTICATION_CLIENT | Gio.DBusConnectionFlags.MESSAGE_BUS_CONNECTION, None, None)
connection.add_filter(on_message)
connection.call_sync("org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "RequestName",
                     GLib.Variant("(su)", ("org.bluez", 0)), None, Gio.DBusCallFlags.NONE, -1, None)
threading.Thread(target=GLib.MainLoop().run, daemon=True).start()
try:
    code = subprocess.call(sys.argv[1:], env={**os.environ, "DBUS_SYSTEM_BUS_ADDRESS": address})
finally:
    bus.terminate()
sys.exit(code)
