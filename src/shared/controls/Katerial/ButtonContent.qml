// SPDX-License-Identifier: GPL-3.0-or-later
// Icon and label shared by Button and ToolButton.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami

Item {
    id: root

    required property T.Button control
    required property color color
    property bool hasMenu: false
    readonly property bool hasIcon: control.display !== T.AbstractButton.TextOnly && (control.icon.name !== "" || control.icon.source.toString() !== "")

    implicitWidth: row.implicitWidth
    implicitHeight: row.implicitHeight

    RowLayout {
        id: row
        anchors.centerIn: parent
        width: Math.min(implicitWidth, parent.width)
        spacing: 8

        Kirigami.Icon {
            visible: root.hasIcon
            source: root.control.icon.name || root.control.icon.source
            color: root.color
            isMask: true
            roundToIconSize: false
            implicitWidth: 20
            implicitHeight: 20
        }
        Text {
            visible: text !== "" && root.control.display !== T.AbstractButton.IconOnly
            text: root.control.Kirigami.MnemonicData.richTextLabel
            font: root.control.font
            color: root.color
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
            Layout.fillWidth: true
        }
        Kirigami.Icon {
            visible: root.hasMenu
            source: "arrow-down"
            color: root.color
            isMask: true
            implicitWidth: 16
            implicitHeight: 16
        }
    }
}
