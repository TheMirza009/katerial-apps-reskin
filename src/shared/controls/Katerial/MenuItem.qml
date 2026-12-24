// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Layouts
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.MenuItem {
    id: root

    readonly property color contentColor: highlighted ? Theme.color.on_secondary_container : Theme.color.on_surface

    padding: 8
    horizontalPadding: 12
    opacity: enabled ? 1 : 0.4

    contentItem: RowLayout {
        spacing: 10
        Kirigami.Icon {
            visible: root.checkable || root.icon.name !== ""
            source: root.checkable ? (root.checked ? "dialog-ok" : "")
                  : root.icon.name === "kde" ? "about-kde" // KDE's logo, which has colours
                  : root.icon.name
            color: root.contentColor
            isMask: true
            roundToIconSize: false
            implicitWidth: 20
            implicitHeight: 20
        }
        Text {
            text: root.Kirigami.MnemonicData.richTextLabel
            font: root.font
            color: root.contentColor
            elide: Text.ElideRight
            Layout.fillWidth: true
        }
    }
    indicator: null

    background: Surface {
        control: root
        contentColor: root.contentColor
        implicitWidth: 160
        implicitHeight: 40
        topLeftRadius: 10
        color: root.highlighted ? Theme.color.secondary_container : Qt.alpha(Theme.color.secondary_container, 0)
    }
}
