// SPDX-License-Identifier: GPL-3.0-or-later
// Puts a card behind each group on Haruna's settings pages. Their rows are in a grid or column, not in a
// form as in other KDE apps, so shared/controls/Katerial/FormCards.qml cannot do it.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

QtObject {
    id: root

    required property T.ScrollView view
    readonly property int sidePadding: 16 // between a card's edge and its contents
    property Item grid

    Component.onCompleted: Qt.callLater(adopt)

    function adopt() {
        let page = view?.parent;
        while (page && !(page instanceof Kirigami.Page)) page = page.parent;
        if (!page || !("save" in page) || page.contentItem !== view) return;
        grid = view.contentItem instanceof ListView ? null : find(view.contentItem);
        if (!grid) { // a page that is only a list
            page.leftPadding = page.rightPadding = 8;
            return;
        }
        page.leftPadding = page.rightPadding = sidePadding + 12;
        page.topPadding = 24;
        page.bottomPadding = 24;
        if (grid instanceof GridLayout) grid.columnSpacing = 24;
        for (const row of grid.children) {
            if (row instanceof Kirigami.ListSectionHeader) styleTitle(row);
            else if (row instanceof Text) styleLabel(row);
            else if (row instanceof RowLayout && grid instanceof GridLayout) fillRow(row);
        }
        cards.createObject(grid.parent);
    }

    function find(item) {
        for (const child of item?.children ?? []) {
            const found = child instanceof GridLayout || child instanceof ColumnLayout ? child : find(child);
            if (found) return found;
        }
        return null;
    }

    function styleLabel(label) {
        label.color = Qt.binding(() => Theme.color.on_surface_variant);
        label.Layout.alignment = Qt.AlignLeft | Qt.AlignVCenter;
    }

    // The controls take all the space beside the labels, or the labels' column gets it.
    function fillRow(row) {
        row.Layout.fillWidth = true;
        if (!Array.from(row.children).some(child => child.Layout.fillWidth)) filler.createObject(row);
    }
    readonly property Component filler: Item { Layout.fillWidth: true }

    // Above its card, in line with the card's edge.
    function styleTitle(title) {
        title.leftPadding = title.rightPadding = 0;
        title.Layout.leftMargin = 4 - sidePadding;
        title.Layout.topMargin = title === grid.children[0] ? 0 : 20;
        title.Layout.bottomMargin = 8;
        for (const part of title.contentItem.children) {
            if (part instanceof Kirigami.Separator) part.opacity = 0;
            if (!(part instanceof Text)) continue;
            part.opacity = 1;
            part.font.pointSize = Theme.titleSize;
            part.font.weight = Font.Medium;
        }
    }

    // The rows between two titles. Empty items only fill a cell of the grid.
    function findGroups() {
        const groups = [[]];
        for (const row of grid?.children ?? []) {
            if (row instanceof Kirigami.ListSectionHeader) groups.push([]);
            else if (row.visible && row.height > 1 && (row instanceof Text || row instanceof T.Control || row.children.length > 0)) groups[groups.length - 1].push(row);
        }
        return groups.filter(group => group.length > 0);
    }

    readonly property Component cards: Item {
        z: -1
        Repeater {
            model: root.findGroups()
            Rectangle {
                required property var modelData
                x: root.grid.x - root.sidePadding
                y: root.grid.y + Math.min(...modelData.map(row => row.y)) - 12
                width: root.grid.width + 2 * root.sidePadding
                height: root.grid.y + Math.max(...modelData.map(row => row.y + row.height)) + 12 - y
                radius: 23
                color: Theme.color.surface_container
            }
        }
    }
}
