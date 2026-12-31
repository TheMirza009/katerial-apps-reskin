// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Katerial as Shared
import Katerial.Theme

Shared.ToolBar {
    id: root

    Component.onCompleted: {
        if (parent && "isFloating" in parent) styleFooter(parent);
        else if (parent?.parent instanceof ListView) styleListFooter();
        else if (parent && "save" in parent) horizontalPadding = 12; // on the settings pages, in line with the rows
    }

    // THE CONTROLS below the video. In full screen, or if the user wants that, they float on it.
    function styleFooter(footer) {
        background.radius = Qt.binding(() => footer.isFloating ? 23 : 0);
        background.color = Qt.binding(() => footer.isFloating ? Qt.alpha(Theme.color.surface_container, 0.92) : Theme.color.background);
        horizontalPadding = Qt.binding(() => footer.isFloating ? 12 : 8);
        verticalPadding = Qt.binding(() => footer.isFloating ? 8 : 4);
    }

    // "Skip chapters" stays below the list of chapters, which moves behind it.
    function styleListFooter() {
        height = 44;
        background = bar.createObject(root);
        leftPadding = 14;
    }
    readonly property Component bar: Rectangle {
        bottomLeftRadius: 16
        bottomRightRadius: 16
        color: Theme.color.surface_container_high
    }
}
