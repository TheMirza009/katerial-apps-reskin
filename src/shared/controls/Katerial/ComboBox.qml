// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.ComboBox {
    id: root

    // As wide as the longest choice. Very long ones only widen the menu, or forms would not fit.
    readonly property real widest: Math.max(implicitBackgroundWidth, implicitContentWidth + leftPadding + rightPadding)
    implicitWidth: Math.min(widest, 320)
    implicitHeight: 44
    implicitContentWidthPolicy: T.ComboBox.WidestText

    readonly property FormCards cards: FormCards { control: root }

    padding: 0
    leftPadding: mirrored ? 40 : 14
    rightPadding: mirrored ? 14 : 40
    opacity: enabled ? 1 : 0.4
    hoverEnabled: true
    wheelEnabled: true

    delegate: MenuItem {
        required property var model
        required property int index
        text: model[root.textRole] ?? model.modelData ?? ""
        highlighted: root.highlightedIndex === index
    }

    contentItem: T.TextField {
        padding: 0
        clip: root.editable
        autoScroll: root.editable // otherwise long text shows its end
        horizontalAlignment: Text.AlignLeft
        text: root.editable ? root.editText : root.displayText
        enabled: root.editable
        readOnly: root.down
        validator: root.validator
        font: root.font
        color: root.editable ? Theme.color.on_surface : "transparent" // an input cannot end in "…", see below
        selectionColor: Theme.color.primary
        selectedTextColor: Theme.color.on_primary
        verticalAlignment: Text.AlignVCenter

        Text {
            anchors.fill: parent
            visible: !root.editable
            text: root.displayText
            textFormat: Text.PlainText
            font: root.font
            color: Theme.color.on_surface
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
        }
    }

    // "down" is true while the menu is open. Asking the menu itself would create it with
    // all its items before it is needed.
    indicator: Kirigami.Icon {
        x: root.mirrored ? 12 : root.width - width - 12
        y: (root.height - height) / 2
        width: 20
        height: 20
        source: "arrow-down"
        color: Theme.color.on_surface_variant
        isMask: true
        roundToIconSize: false
        rotation: root.down ? 180 : 0
        Behavior on rotation { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
    }

    background: Rectangle {
        implicitWidth: 120
        implicitHeight: 44
        radius: root.down ? 8 : 12
        color: root.hovered ? Theme.color.surface_bright : Theme.color.surface_container_highest
        border.width: root.visualFocus ? 2 : 0
        border.color: Theme.color.secondary
        Behavior on radius { NumberAnimation { duration: Motion.spatialDuration } }
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    }

    popup: Menu {
        y: root.height + 4
        width: Math.max(root.width, root.widest)
        Repeater { model: root.delegateModel }
    }
}
