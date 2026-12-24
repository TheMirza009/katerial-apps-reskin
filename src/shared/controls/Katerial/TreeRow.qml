// SPDX-License-Identifier: GPL-3.0-or-later
// The shape behind a whole row of a tree table. The first cell draws it, the others stay clear.
// Rows of one app share a card: a program with all it started, and neighbours with the same name.
import QtQuick
import org.kde.kirigami as Kirigami
import Katerial.Theme

Item {
    id: root

    required property var control
    property bool inCard: false // rows must differ from the card they are on
    readonly property TreeView table: control.treeView
    readonly property bool draws: control.column === 0

    z: -1

    // GROUPS
    readonly property var launchers: ["systemd", "init", "Hyprland", "start-hyprland", "qs", "quickshell", "nwg-drawer", "kwin_wayland", "plasmashell"] // these start other apps
    property bool joinsAbove: false
    property bool joinsBelow: false

    function nameOf(index) { return String(index.data() ?? "").split(" ")[0]; }
    function appOf(row) {
        let index = table.index(row, 0);
        while (index.parent.valid && !launchers.includes(nameOf(index.parent))) index = index.parent;
        return index;
    }
    function sameApp(row, other) {
        if (row < 0 || other >= table.rows) return false;
        const a = appOf(row), b = appOf(other);
        return a === b || nameOf(a) === nameOf(b);
    }
    function group() {
        if (!draws || !table || control.row < 0 || control.row >= table.rows) return;
        joinsAbove = sameApp(control.row - 1, control.row);
        joinsBelow = sameApp(control.row, control.row + 1);
    }
    Component.onCompleted: group()
    Connections {
        target: root.control
        function onRowChanged() { Qt.callLater(root.group); }
        function onTextChanged() { Qt.callLater(root.group); }
    }
    Connections {
        target: root.draws ? root.table : null
        function onLayoutChanged() { Qt.callLater(root.group); }
    }

    // CARD
    Rectangle {
        visible: root.draws
        y: root.joinsAbove ? 0 : 2
        width: root.table?.contentWidth ?? 0
        height: root.height - y - (root.joinsBelow ? 0 : 2)
        topLeftRadius: root.joinsAbove ? 0 : 12
        topRightRadius: topLeftRadius
        bottomLeftRadius: root.joinsBelow ? 0 : 12
        bottomRightRadius: bottomLeftRadius
        color: root.inCard ? Theme.color.surface_container_high : Theme.color.surface_container
    }

    // HOVER AND SELECTION
    Rectangle {
        visible: root.draws && (root.control.selected || root.control.rowHovered)
        y: 2
        width: root.table?.contentWidth ?? 0
        height: root.height - 4
        radius: 12
        color: root.control.selected ? Theme.color.secondary_container
             : root.inCard ? Theme.color.surface_container_highest : Theme.color.surface_container_high
    }

    // Arrow to fold the rows below this one
    Kirigami.Icon {
        visible: root.control.isTreeNode && root.control.hasChildren
        x: root.control.leftMargin + root.control.depth * root.control.indentation
        anchors.verticalCenter: parent.verticalCenter
        width: 20
        height: 20
        source: "arrow-down"
        rotation: root.control.expanded ? 0 : -90
        color: root.control.selected ? Theme.color.on_secondary_container : Theme.color.on_surface_variant
        isMask: true
        roundToIconSize: false
        Behavior on rotation { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
    }
}
