// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

// No frame: lists sit straight on the page.
Desktop.ScrollView {
    id: root

    background: Item {}
    readonly property InfoPage infoPage: InfoPage { view: root }

    // Links in rich text keep the colour of the moment that Qt read the text, so it has to read it again.
    readonly property color linkColor: Theme.color.primary
    onLinkColorChanged: Qt.callLater(refreshLinks, root)
    function refreshLinks(item) {
        if (item instanceof Text && item.textFormat === Text.RichText) {
            item.textFormat = Text.PlainText;
            item.textFormat = Text.RichText;
        }
        for (const child of item.children) refreshLinks(child);
    }

    // GALLERIES: theme pictures are cards, the chosen one has an outline.
    Component.onCompleted: {
        for (const line of parent?.children ?? []) // no lines beside lists, as in Shortcuts
            if (line instanceof Kirigami.Separator) line.opacity = 0;
        if (contentItem instanceof TreeView) return styleTree();
        if (!(contentItem instanceof GridView)) return;
        contentItem.contentItem.childrenChanged.connect(() => Qt.callLater(styleTiles)); // later: tiles are still being filled
    }

    // TREES: System Monitor's tables. Their cells bring their own square backgrounds, so ours replace them.
    function styleTree() {
        root.anchors.leftMargin = root.anchors.rightMargin = 12;
        root.background.color = "transparent";
        const bar = Array.from(root.parent.parent?.children ?? []).find(item => item instanceof T.ToolBar);
        inCard = !!bar?.visible;
        if (bar?.background) { // the title bar inside a card
            bar.background.color = "transparent";
            for (const line of bar.background.children) line.opacity = 0;
        }
        contentItem.contentItem.childrenChanged.connect(() => Qt.callLater(styleCells));
        Qt.callLater(styleCells);
    }
    function styleCells() {
        for (const cell of contentItem.contentItem.children) {
            if (!("rowHovered" in cell) || cell.background instanceof TreeRow) continue;
            const old = cell.background;
            cell.background = treeRow.createObject(cell, { control: cell, inCard: Qt.binding(() => root.inCard) });
            old.destroy();
        }
    }
    readonly property Component treeRow: TreeRow {}
    property bool inCard: false

    function styleTiles() {
        for (const tile of contentItem.contentItem.children) {
            if (!("thumbnailAvailable" in tile)) continue;
            const frame = Array.from(tile.children).find(child => child instanceof Kirigami.ShadowedRectangle);
            if (!frame || frame.radius === 16) continue;
            const picture = frame.children[0];
            frame.radius = 16;
            frame.shadow.size = 0;
            frame.color = Qt.binding(() => tile.GridView.isCurrentItem ? Theme.color.primary
                                         : tile.hovered ? Theme.color.outline_variant : Theme.color.surface_container_high);
            picture.radius = 13;
            picture.color = Qt.binding(() => Theme.color.surface_container_high);
            keepOwnColors(picture);
        }
    }
    // The Colours page shows other colour schemes on our controls, so those must not use ours.
    function keepOwnColors(item) {
        for (const child of item.children) {
            if (child.Kirigami.Theme.inherit && !(child instanceof T.ItemDelegate)) {
                keepOwnColors(child);
            } else if (child instanceof T.Button) {
                child.background.color = Qt.binding(() => child.Kirigami.Theme.backgroundColor);
                child.contentItem.color = Qt.binding(() => child.Kirigami.Theme.textColor);
            } else if (child instanceof T.ItemDelegate) {
                child.background.color = Qt.binding(() => child.highlighted ? child.Kirigami.Theme.highlightColor : "transparent");
            } else {
                keepOwnColors(child);
            }
        }
    }

    T.ScrollBar.vertical: ScrollBar {
        parent: root
        x: root.mirrored ? 0 : root.width - width
        y: root.topPadding
        height: root.availableHeight
        active: root.T.ScrollBar.horizontal.active
    }
    T.ScrollBar.horizontal: ScrollBar {
        parent: root
        x: root.leftPadding
        y: root.height - height
        width: root.availableWidth
        active: root.T.ScrollBar.vertical.active
    }
}
