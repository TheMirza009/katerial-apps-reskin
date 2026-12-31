// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

Desktop.MenuBarItem {
    id: root

    readonly property bool lit: down || highlighted

    verticalPadding: 5
    topPadding: 5
    bottomPadding: 5
    leftPadding: 10
    rightPadding: 10

    contentItem: Text {
        text: root.Kirigami.MnemonicData.richTextLabel
        font: root.font
        color: root.lit ? Theme.color.on_secondary_container : Theme.color.on_surface
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: 8
        color: root.lit ? Theme.color.secondary_container : Qt.alpha(Theme.color.secondary_container, 0)
        Behavior on color { ColorAnimation { duration: Shared.Motion.effectsDuration } }
    }
}
