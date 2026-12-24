#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Runs a command beside a pretend desktop portal, as GNOME has one, that says the desktop is
light and after 8 seconds dark. Only for the private bus of drive.sh:  fake_portal.py <command>"""
import subprocess, sys, threading
import gi
from gi.repository import Gio, GLib

PATH, NAME = "/org/freedesktop/portal/desktop", "org.freedesktop.portal.Settings"
XML = f"""<node><interface name="{NAME}">
  <method name="Read"><arg type="s" direction="in"/><arg type="s" direction="in"/><arg type="v" direction="out"/></method>
  <signal name="SettingChanged"><arg type="s"/><arg type="s"/><arg type="v"/></signal>
</interface></node>"""
scheme = 2  # light

def answer(connection, sender, path, interface, method, arguments, invocation):
    invocation.return_value(GLib.Variant("(v)", (GLib.Variant("v", GLib.Variant("u", scheme)),)))

def go_dark():
    global scheme
    scheme = 1
    bus.emit_signal(None, PATH, NAME, "SettingChanged", GLib.Variant("(ssv)", ("org.freedesktop.appearance", "color-scheme", GLib.Variant("u", scheme))))

bus = Gio.bus_get_sync(Gio.BusType.SESSION)
bus.register_object(PATH, Gio.DBusNodeInfo.new_for_xml(XML).interfaces[0], answer)
Gio.bus_own_name_on_connection(bus, "org.freedesktop.portal.Desktop", Gio.BusNameOwnerFlags.NONE)
loop = GLib.MainLoop()
GLib.timeout_add_seconds(8, go_dark)
threading.Thread(target=lambda: (subprocess.run(sys.argv[1:]), loop.quit())).start()
loop.run()
