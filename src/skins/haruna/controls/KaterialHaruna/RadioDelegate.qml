// SPDX-License-Identifier: GPL-3.0-or-later
// The list of chapters.
import QtQuick
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

Desktop.RadioDelegate {
    id: root

    padding: 9
    horizontalPadding: 14
    topInset: 2
    bottomInset: 2
    leftInset: 6
    rightInset: 6

    indicator: null
    contentItem: Text {
        text: root.text
        font: root.font
        color: root.checked ? Theme.color.on_secondary_container : Theme.color.on_surface
        elide: Text.ElideRight
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: 8
        color: root.checked ? Theme.color.secondary_container
             : root.hovered ? Theme.color.surface_container_highest : Qt.alpha(Theme.color.surface_container_highest, 0)
        Behavior on color { ColorAnimation { duration: Shared.Motion.effectsDuration } }
    }
}
