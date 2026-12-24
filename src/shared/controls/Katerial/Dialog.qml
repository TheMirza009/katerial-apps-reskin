// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.Dialog {
    id: root

    margins: 8
    padding: 20
    topPadding: 14
    bottomPadding: 6

    header: Text {
        visible: root.title !== ""
        text: root.title
        textFormat: Text.PlainText
        font.family: root.font.family
        font.pixelSize: 22
        color: Theme.color.on_surface
        wrapMode: Text.Wrap
        leftPadding: 20
        rightPadding: 20
        topPadding: 20
    }

    background: Kirigami.ShadowedRectangle {
        radius: 28
        color: Theme.color.surface_container_high
        shadow { size: 20; yOffset: 2; color: Qt.rgba(0, 0, 0, 0.3) }
    }

    enter: Transition {
        NumberAnimation { property: "opacity"; from: 0; to: 1; duration: Motion.effectsDuration }
        NumberAnimation { property: "scale"; from: 0.9; to: 1; duration: Motion.enterDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.enter }
    }
}
