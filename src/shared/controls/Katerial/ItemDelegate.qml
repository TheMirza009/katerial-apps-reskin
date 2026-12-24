// SPDX-License-Identifier: GPL-3.0-or-later
// List rows and table cells.
import QtQuick
import org.kde.desktop as Desktop
import Katerial.Theme

Desktop.ItemDelegate {
    id: root

    // Bluetooth devices get taller rows with their icon in a circle.
    readonly property bool isDevice: "model" in root && !!root["model"]?.Device

    topPadding: isDevice ? 17 : 11
    bottomPadding: topPadding
    horizontalPadding: 18
    topInset: 1
    bottomInset: 1
    leftInset: TableView.view ? 0 : 4
    rightInset: TableView.view ? 0 : 4
    opacity: enabled ? 1 : 0.4

    Component.onCompleted: {
        if (!isDevice) return;
        const text = contentItem?.children[0]?.children[1]; // the name and details in Kirigami's IconTitleSubtitle
        if (text) text.anchors.leftMargin = 18;
    }

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    ListView.onAdd: appear.restart() // new devices and networks, not scrolling
    NumberAnimation { id: appear; target: root; property: "opacity"; from: 0; to: 1; duration: Motion.enterDuration }

    background: RowSurface {
        control: root
        outerRadius: root.isDevice ? 23 : 17

        Rectangle {
            visible: root.isDevice
            x: root.leftPadding + 16 - width / 2 - root.leftInset // around the 32px icon
            anchors.verticalCenter: parent.verticalCenter
            width: 46
            height: 46
            radius: root.hovered ? 14 : 23
            color: root.isDevice && root["model"].Connected ? Theme.color.secondary_container : Theme.color.surface_container_highest
            Behavior on radius { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
            Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
        }
    }
}
