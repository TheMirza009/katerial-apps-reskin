// SPDX-License-Identifier: GPL-3.0-or-later
// Material outlined text field: rounded at rest, nearly square with a thick outline in use.
// The label sits in a gap in the outline, and drops inside while the field is empty.
// Same look as paintField in style/katerial.cpp.
import QtQuick
import QtQuick.Shapes
import Katerial.Theme

Item {
    id: root

    required property Item field
    property string label
    readonly property bool active: field.activeFocus
    readonly property int labelSpace: label === "" ? 0 : 8
    readonly property color accent: active ? Theme.color.primary : Theme.color.on_surface_variant
    property real raised: active || field.length > 0 ? 1 : 0
    readonly property real gap: label === "" ? 0 : (name.implicitWidth + 8) * raised

    implicitWidth: 200
    implicitHeight: 44 + labelSpace

    Behavior on raised { NumberAnimation { duration: Motion.effectsDuration } }

    // One line around the box, starting after the label and ending before it.
    Shape {
        id: outline
        readonly property real inset: line.strokeWidth / 2
        readonly property real corner: root.active ? 4 : 16
        property real radius: corner
        readonly property real leftX: inset
        readonly property real topY: root.labelSpace + inset
        readonly property real rightX: root.width - inset
        readonly property real bottomY: root.height - inset
        readonly property real gapStart: root.gap > 0 ? 12 : leftX + radius
        // The label may begin above the rounded corner, so the corner stops there.
        readonly property real reach: Math.min(gapStart, leftX + radius)
        readonly property real rise: Math.sqrt(Math.max(0, radius * radius - Math.pow(leftX + radius - reach, 2)))

        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer
        Behavior on radius { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }

        ShapePath {
            id: line
            strokeWidth: root.active ? 2 : 1
            strokeColor: root.active ? Theme.color.primary : root.field.hovered ? Theme.color.on_surface : Theme.color.outline
            fillColor: "transparent"
            capStyle: ShapePath.FlatCap
            startX: Math.max(outline.gapStart + root.gap, outline.leftX + outline.radius); startY: outline.topY
            PathLine { x: outline.rightX - outline.radius; y: outline.topY }
            PathArc { x: outline.rightX; y: outline.topY + outline.radius; radiusX: outline.radius; radiusY: outline.radius }
            PathLine { x: outline.rightX; y: outline.bottomY - outline.radius }
            PathArc { x: outline.rightX - outline.radius; y: outline.bottomY; radiusX: outline.radius; radiusY: outline.radius }
            PathLine { x: outline.leftX + outline.radius; y: outline.bottomY }
            PathArc { x: outline.leftX; y: outline.bottomY - outline.radius; radiusX: outline.radius; radiusY: outline.radius }
            PathLine { x: outline.leftX; y: outline.topY + outline.radius }
            PathArc { x: outline.reach; y: outline.topY + outline.radius - outline.rise; radiusX: outline.radius; radiusY: outline.radius }
            PathLine { x: outline.gapStart; y: outline.topY + outline.radius - outline.rise }
            Behavior on strokeColor { ColorAnimation { duration: Motion.effectsDuration } }
        }
    }

    Text {
        id: name
        x: 16
        y: (root.labelSpace + (root.height - root.labelSpace) / 2) * (1 - root.raised) + root.labelSpace * root.raised - height / 2
        text: root.label
        font.family: root.field.font.family
        font.pixelSize: 16 - 4 * root.raised
        color: root.accent
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    }
}
