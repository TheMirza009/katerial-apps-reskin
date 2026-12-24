// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.Switch {
    id: root

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    readonly property FormCards cards: FormCards { control: root }

    padding: 4
    spacing: 10
    opacity: enabled ? 1 : 0.4
    hoverEnabled: true

    Kirigami.MnemonicData.enabled: enabled && visible
    Kirigami.MnemonicData.controlType: Kirigami.MnemonicData.SecondaryControl
    Kirigami.MnemonicData.label: text
    Shortcut {
        sequence: root.Kirigami.MnemonicData.sequence
        onActivated: root.animateClick()
    }

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    indicator: Surface {
        x: root.mirrored ? root.width - width - root.rightPadding : root.leftPadding
        y: (root.height - height) / 2
        control: root
        implicitWidth: 40
        implicitHeight: 24
        topLeftRadius: height / 2
        color: root.checked ? Theme.color.primary : Theme.color.surface_container_highest
        border.width: 2
        border.color: root.checked ? Theme.color.primary : Theme.color.outline
        Behavior on border.color { ColorAnimation { duration: Motion.effectsDuration } }

        // THUMB
        Rectangle {
            property real size: root.down ? 19 : root.checked ? 16 : 10
            property real travel: root.mirrored ? 1 - root.visualPosition : root.visualPosition
            x: 12 + travel * 16 - width / 2
            anchors.verticalCenter: parent.verticalCenter
            width: size
            height: size
            radius: size / 2
            color: root.checked ? Theme.color.on_primary : Theme.color.outline
            Behavior on travel { enabled: !root.down; NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
            Behavior on size { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
            Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
        }
    }

    contentItem: Text {
        visible: text !== ""
        leftPadding: root.mirrored ? 0 : root.indicator.width + root.spacing
        rightPadding: root.mirrored ? root.indicator.width + root.spacing : 0
        text: root.Kirigami.MnemonicData.richTextLabel
        font: root.font
        color: Theme.color.on_surface
        elide: Text.ElideRight
        verticalAlignment: Text.AlignVCenter
    }
}
