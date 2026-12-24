// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.RadioButton {
    id: root

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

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

    readonly property FormCards cards: FormCards { control: root }

    indicator: Surface {
        x: root.mirrored ? root.width - width - root.rightPadding : root.leftPadding
        y: (root.height - height) / 2
        control: root
        implicitWidth: 32
        implicitHeight: 32
        topLeftRadius: height / 2
        color: "transparent"

        Rectangle {
            anchors.centerIn: parent
            width: 20
            height: 20
            radius: 10
            color: "transparent"
            border.width: 2
            border.color: root.checked ? Theme.color.primary : Theme.color.on_surface_variant
            Behavior on border.color { ColorAnimation { duration: Motion.effectsDuration } }

            Rectangle {
                property real size: root.checked ? 10 : 0
                anchors.centerIn: parent
                width: size
                height: size
                radius: size / 2
                color: Theme.color.primary
                Behavior on size { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
            }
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
        wrapMode: Text.WordWrap
        verticalAlignment: Text.AlignVCenter
    }
}
