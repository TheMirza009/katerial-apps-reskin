// SPDX-License-Identifier: GPL-3.0-or-later
// Number box with a minus and a plus button at its ends, as in the shell's StyledSpinBox.qml.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.SpinBox {
    id: root

    readonly property FormCards cards: FormCards { control: root }

    implicitWidth: contentItem.implicitWidth + leftPadding + rightPadding
    implicitHeight: 40
    Layout.minimumWidth: implicitWidth // pages ask for less than the text needs

    leftPadding: 32
    rightPadding: 32
    opacity: enabled ? 1 : 0.4
    hoverEnabled: true
    wheelEnabled: true
    editable: true

    inputMethodHints: Qt.ImhFormattedNumbersOnly
    validator: IntValidator {
        locale: root.locale.name
        bottom: Math.min(root.from, root.to)
        top: Math.max(root.from, root.to)
    }
    locale: { // no thousands separators, as in KDE's style
        const plain = Qt.locale();
        plain.numberOptions |= Locale.OmitGroupSeparator;
        return plain;
    }

    contentItem: T.TextField {
        implicitWidth: Math.max(40, contentWidth, largest.width) + 8
        text: root.displayText
        font: root.font
        color: Theme.color.on_surface
        selectionColor: Theme.color.primary
        selectedTextColor: Theme.color.on_primary
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        selectByMouse: true
        hoverEnabled: false // the box itself shows it
        readOnly: !root.editable
        validator: root.validator
        inputMethodHints: root.inputMethodHints
        Accessible.name: root.Accessible.name
        Accessible.description: root.Accessible.description

        // Qt only takes over the number when typing ends (QTBUG-91281)
        onTextEdited: if (text.length > 0 && acceptableInput) {
            root.value = root.valueFromText(text, root.locale);
            root.valueModified();
        }

        TextMetrics { id: largest; font: root.font; text: root.textFromValue(root.to, root.locale) }
    }

    // MINUS AND PLUS
    component StepButton: Rectangle {
        required property var step // root.up or root.down
        property alias symbol: icon.source

        implicitWidth: 30
        implicitHeight: root.height - 8
        y: 4
        radius: step.pressed ? 6 : 10
        color: Qt.alpha(Theme.color.on_surface, step.pressed ? 0.14 : step.hovered ? 0.08 : 0)
        opacity: root.wrap || root.value !== (step === root.up ? root.to : root.from) ? 1 : 0.4
        Behavior on radius { NumberAnimation { duration: Motion.spatialDuration } }
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }

        Kirigami.Icon {
            id: icon
            anchors.centerIn: parent
            width: 20
            height: 20
            color: Theme.color.on_surface_variant
            isMask: true
            roundToIconSize: false
        }
    }
    down.indicator: StepButton { step: root.down; symbol: "value-decrease"; x: root.mirrored ? root.width - width - 4 : 4 }
    up.indicator: StepButton { step: root.up; symbol: "value-increase"; x: root.mirrored ? 4 : root.width - width - 4 }

    background: Rectangle {
        radius: 12
        color: root.hovered ? Theme.color.surface_bright : Theme.color.surface_container_highest
        border.width: root.activeFocus ? 2 : 0
        border.color: Theme.color.primary
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    }
}
