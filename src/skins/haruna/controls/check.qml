// SPDX-License-Identifier: GPL-3.0-or-later
// Loaded once after each build or change, to see that Qt and KDE still accept Haruna's own parts.
import QtQuick
import QtQuick.Controls

Item {
    // False when Qt silently used other parts instead of Haruna's.
    readonly property bool isOurs: "cards" in view && "track" in slider && "list" in entry

    ItemDelegate {}
    Menu { MenuItem { id: entry } }
    MenuBar { Menu { title: "File" } }
    Popup {}
    RadioDelegate {}
    ScrollView { id: view }
    Slider { id: slider }
    TabBar { TabButton {} }
    TextField {}
    ToolBar {}
    ToolButton {}
}
