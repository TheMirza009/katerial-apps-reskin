// SPDX-License-Identifier: GPL-3.0-or-later
// A round button in one colour, with a ring around the chosen one.
import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami

T.AbstractButton {
    id: root

    required property string name
    required property color colour

    implicitWidth: 36
    implicitHeight: 36
    Accessible.name: name
    QQC2.ToolTip.text: name
    QQC2.ToolTip.visible: hovered
    QQC2.ToolTip.delay: Kirigami.Units.toolTipDelay
    HoverHandler { cursorShape: Qt.PointingHandCursor }

    background: Rectangle {
        radius: height / 2
        color: "transparent"
        border.width: root.checked || root.visualFocus ? 2 : 0
        border.color: Kirigami.Theme.textColor
        Rectangle {
            anchors { fill: parent; margins: 4 }
            radius: height / 2
            color: root.colour
        }
    }
    contentItem: Item {
        Kirigami.Icon {
            anchors.centerIn: parent
            width: 18
            height: 18
            visible: root.icon.name !== ""
            source: root.icon.name
            color: root.checked ? "white" : Kirigami.Theme.textColor
        }
    }
}
