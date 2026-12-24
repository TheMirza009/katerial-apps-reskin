// SPDX-License-Identifier: GPL-3.0-or-later
// Material 3 Expressive cookie shape.
import QtQuick
import QtQuick.Shapes

Shape {
    id: root

    property color color
    property int lobes: 9

    preferredRendererType: Shape.CurveRenderer

    ShapePath {
        strokeWidth: -1
        fillColor: root.color
        PathPolyline {
            path: Array.from({ length: 181 }, (_, step) => {
                const angle = step * Math.PI / 90;
                const radius = root.width / 2 * (0.94 + 0.06 * Math.cos(root.lobes * angle));
                return Qt.point(root.width / 2 + radius * Math.sin(angle), root.height / 2 - radius * Math.cos(angle));
            })
        }
    }
}
