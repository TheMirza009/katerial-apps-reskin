// SPDX-License-Identifier: GPL-3.0-or-later
// The filled shape behind a control: colour, corners, hover layer, ripple and focus ring.
import QtQuick
import QtQuick.Shapes
import QtQuick.Templates as T
import Katerial.Theme

Rectangle {
    id: root

    required property T.AbstractButton control
    property color contentColor: Theme.color.on_surface
    property bool hovered: control.hovered

    topRightRadius: topLeftRadius
    bottomLeftRadius: topLeftRadius
    bottomRightRadius: bottomLeftRadius

    Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    Behavior on topLeftRadius { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
    Behavior on bottomLeftRadius { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }

    // HOVER
    Rectangle {
        anchors.fill: parent
        topLeftRadius: root.topLeftRadius
        topRightRadius: root.topRightRadius
        bottomLeftRadius: root.bottomLeftRadius
        bottomRightRadius: root.bottomRightRadius
        color: root.contentColor
        opacity: root.hovered && root.control.enabled ? 0.08 : 0
        Behavior on opacity { NumberAnimation { duration: Motion.effectsDuration } }
    }

    // RIPPLE
    Shape {
        id: ripple

        property point origin
        property real progress: 0

        anchors.fill: parent
        opacity: 0
        visible: opacity > 0
        preferredRendererType: Shape.CurveRenderer

        ShapePath {
            strokeWidth: -1
            fillGradient: RadialGradient {
                centerX: ripple.origin.x; centerY: ripple.origin.y
                focalX: centerX; focalY: centerY
                centerRadius: Math.max(1, Math.hypot(root.width, root.height) * ripple.progress)
                GradientStop { position: 0; color: Qt.alpha(root.contentColor, 0.14) }
                GradientStop { position: 0.8; color: Qt.alpha(root.contentColor, 0.14) }
                GradientStop { position: 1; color: Qt.alpha(root.contentColor, 0) }
            }
            PathRectangle {
                width: root.width; height: root.height
                topLeftRadius: root.topLeftRadius
                topRightRadius: root.topRightRadius
                bottomLeftRadius: root.bottomLeftRadius
                bottomRightRadius: root.bottomRightRadius
            }
        }

        NumberAnimation on progress { id: spread; running: false; from: 0; to: 1; duration: 1200 * Theme.animationFactor; easing.type: Easing.OutQuint }
        NumberAnimation on opacity { id: fade; running: false; to: 0; duration: 600 * Theme.animationFactor }
        Connections {
            target: root.control
            function onPressed() {
                fade.stop();
                ripple.origin = Qt.point(root.control.pressX - root.x, root.control.pressY - root.y);
                ripple.opacity = 1;
                spread.restart();
            }
            function onReleased() { fade.restart(); }
            function onCanceled() { fade.restart(); }
        }
    }

    // FOCUS
    Rectangle {
        anchors.fill: parent
        topLeftRadius: root.topLeftRadius
        topRightRadius: root.topRightRadius
        bottomLeftRadius: root.bottomLeftRadius
        bottomRightRadius: root.bottomRightRadius
        visible: root.control.visualFocus
        color: "transparent"
        border { width: 2; color: Theme.color.secondary }
    }
}
