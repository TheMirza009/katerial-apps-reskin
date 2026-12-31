// SPDX-License-Identifier: GPL-3.0-or-later
// The shared entry, with the shortcut at its end and the names of a menu in one line.
import QtQuick
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

Shared.MenuItem {
    id: root

    readonly property ListView list: ListView.view

    indicator: Item {} // KDE's code reads its width

    contentItem: RowLayout {
        spacing: 10
        Kirigami.Icon {
            visible: root.checkable || root.icon.name !== "" || !!root.list?.hasCheckables || !!root.list?.hasIcons
            source: root.checkable && root.checked ? "dialog-ok"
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
            horizontalAlignment: Text.AlignLeft // Haruna's main window is not mirrored in Arabic, so the text would end below the arrow
            Layout.fillWidth: true
        }
        Text {
            visible: text !== ""
            text: keys.nativeText
            font: root.font
            color: root.highlighted ? root.contentColor : Theme.color.on_surface_variant
            Layout.leftMargin: 20
            Shortcut {
                id: keys
                enabled: false // only turns the shortcut into text
                readonly property var wanted: root.action?.shortcut ?? ""
                sequence: typeof wanted === "number" ? "" : wanted // a number stands for several keys, as for Copy in text fields
            }
        }
    }
}
