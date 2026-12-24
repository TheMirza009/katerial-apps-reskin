// SPDX-License-Identifier: GPL-3.0-or-later
// Material's loading shape, turning and changing form.
import QtQuick
import QtQuick.Templates as T
import Katerial.Theme

T.BusyIndicator {
    id: root

    implicitWidth: 36
    implicitHeight: 36
    padding: 3

    contentItem: Item {
        opacity: root.running ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Motion.effectsDuration } }

        Rectangle {
            id: shape
            anchors.centerIn: parent
            width: Math.min(parent.width, parent.height) * 0.72
            height: width
            color: Theme.color.primary

            SequentialAnimation on radius {
                running: root.running && root.visible
                loops: Animation.Infinite
                NumberAnimation { to: shape.width / 2; duration: 500; easing.type: Easing.InOutQuad }
                NumberAnimation { to: shape.width / 5; duration: 500; easing.type: Easing.InOutQuad }
            }
            RotationAnimation on rotation {
                running: root.running && root.visible
                loops: Animation.Infinite
                from: 0; to: 360
                duration: 2400
            }
        }
    }
}
