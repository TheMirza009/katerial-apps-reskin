// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.Menu {
    id: root

    horizontalPadding: 6
    verticalPadding: 6
    transformOrigin: Item.Top
    delegate: MenuItem {}

    background: Kirigami.ShadowedRectangle {
        implicitWidth: 180
        radius: 16
        color: Theme.color.surface_container_high
        shadow { size: 10; yOffset: 2; color: Qt.rgba(0, 0, 0, 0.3) }
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0; to: 1; duration: Motion.effectsDuration }
        NumberAnimation { property: "scale"; from: 0.9; to: 1; duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.enter }
    }
}
