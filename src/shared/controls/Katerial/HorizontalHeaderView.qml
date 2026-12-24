// SPDX-License-Identifier: GPL-3.0-or-later
// Column titles above a table: plain text in line with the cells, no lines.
pragma ComponentBehavior: Bound // without it, titles from a plain list crash Qt

import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.HorizontalHeaderView {
    id: root

    implicitWidth: syncView?.width ?? 0
    implicitHeight: Math.max(1, contentHeight) // a table without height loads nothing

    // The header follows the table's margins.
    Component.onCompleted: {
        if (syncView instanceof TreeView) anchors.leftMargin = anchors.rightMargin = 12; // see TREES in ScrollView
        else if (syncView) syncView.leftMargin = syncView.rightMargin = 16;
    }

    delegate: Item {
        id: cell

        required property var model
        readonly property string text: model[root.textRole] ?? ""

        implicitWidth: title.implicitWidth + 36
        implicitHeight: 40

        Text {
            id: title
            anchors.verticalCenter: parent.verticalCenter
            leftPadding: 18 // as the cells
            width: Math.min(implicitWidth, cell.width - (arrow.visible ? 24 : 4))
            text: cell.text
            font.family: Qt.application.font.family
            font.pointSize: 9
            font.weight: Font.Medium
            color: Theme.color.on_surface_variant
            elide: Text.ElideRight
        }
        Kirigami.Icon { // the sorted column
            id: arrow
            visible: cell.model.sort !== undefined
            anchors { left: title.right; leftMargin: 4; verticalCenter: parent.verticalCenter }
            width: 16
            height: 16
            source: cell.model.sort === Qt.AscendingOrder ? "arrow-up" : "arrow-down"
            color: Theme.color.on_surface_variant
            isMask: true
            roundToIconSize: false
        }
    }

    // Rows scroll away below the titles.
    Rectangle { visible: !(root.syncView instanceof TreeView); parent: root; z: -1; anchors.fill: parent; color: Theme.color.background }
}
