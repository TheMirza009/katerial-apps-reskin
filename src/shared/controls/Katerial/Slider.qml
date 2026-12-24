// SPDX-License-Identifier: GPL-3.0-or-later
// Thick track, gap, thin handle, and dots for the steps. Same look as paintSlider in
// style/katerial.cpp. Horizontal only.
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.Slider {
    id: root

    readonly property FormCards cards: FormCards { control: root }
    readonly property int gap: 4
    readonly property real tickStep: Kirigami.StyleHints.tickMarkStepSize
    readonly property int tickCount: tickStep > 0 ? Math.round((to - from) / tickStep) + 1 : 0

    implicitWidth: 200
    implicitHeight: 36
    padding: 4
    hoverEnabled: true
    snapMode: T.Slider.SnapOnRelease
    opacity: enabled ? 1 : 0.4

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    // KDE's sliders step with the wheel.
    WheelHandler {
        property int turned: 0
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
        onWheel: event => {
            const before = root.value;
            turned += (event.angleDelta.y || -event.angleDelta.x) * (event.inverted ? -1 : 1);
            for (; turned >= 120; turned -= 120) root.increase();
            for (; turned <= -120; turned += 120) root.decrease();
            if (root.value !== before) root.moved();
        }
    }

    handle: Rectangle {
        x: root.leftPadding + root.visualPosition * (root.availableWidth - 4) + 2 - width / 2
        y: (root.height - height) / 2
        implicitWidth: root.pressed ? 2 : 4
        implicitHeight: 33
        radius: width / 2
        color: Theme.color.primary
        Behavior on x { enabled: !root.pressed; NumberAnimation { duration: Motion.effectsDuration } }
        Behavior on implicitWidth { NumberAnimation { duration: Motion.effectsDuration } }

        // FOCUS
        Rectangle {
            anchors.fill: parent
            anchors.margins: -3
            visible: root.visualFocus
            radius: width / 2
            color: "transparent"
            border { width: 2; color: Theme.color.secondary }
        }
    }

    background: Item {
        // TRACK
        Rectangle {
            y: (parent.height - height) / 2
            width: Math.max(0, root.handle.x - root.gap)
            height: 18
            topLeftRadius: 6
            bottomLeftRadius: 6
            topRightRadius: 2
            bottomRightRadius: 2
            color: root.mirrored ? Theme.color.secondary_container : Theme.color.primary
        }
        Rectangle {
            x: root.handle.x + root.handle.width + root.gap
            y: (parent.height - height) / 2
            width: Math.max(0, parent.width - x)
            height: 18
            topLeftRadius: 2
            bottomLeftRadius: 2
            topRightRadius: 6
            bottomRightRadius: 6
            color: root.mirrored ? Theme.color.primary : Theme.color.secondary_container
        }

        // STEPS
        Repeater {
            model: root.tickCount > 1 && root.width / root.tickCount > 10 ? root.tickCount : 0
            Rectangle {
                required property int index
                readonly property real position: index / (root.tickCount - 1)
                readonly property real middle: 6 + position * (root.width - 12)
                x: middle - 2
                y: (parent.height - height) / 2
                width: 4
                height: 4
                radius: 2
                visible: Math.abs(middle - root.handle.x - root.handle.width / 2) > 8
                color: (position < root.visualPosition) !== root.mirrored ? Theme.color.on_primary : Theme.color.on_secondary_container
            }
        }
    }
}
