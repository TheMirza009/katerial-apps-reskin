// SPDX-License-Identifier: GPL-3.0-or-later
// The box of a CheckBox or CheckDelegate.
import QtQuick
import org.kde.kirigami as Kirigami
import Katerial.Theme

Surface {
    id: root

    implicitWidth: 32
    implicitHeight: 32
    topLeftRadius: height / 2
    color: "transparent"

    Rectangle {
        property bool on: root.control.checkState !== Qt.Unchecked
        anchors.centerIn: parent
        width: 20
        height: 20
        radius: 6
        color: on ? Theme.color.primary : Qt.alpha(Theme.color.primary, 0)
        border.width: 2
        border.color: on ? Theme.color.primary : Theme.color.on_surface_variant
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }

        Kirigami.Icon {
            anchors.fill: parent
            anchors.margins: 1
            source: root.control.checkState === Qt.PartiallyChecked ? "check-partial" : "dialog-ok"
            color: Theme.color.on_primary
            isMask: true
            roundToIconSize: false
            scale: parent.on ? 1 : 0
            Behavior on scale { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
        }
    }
}
