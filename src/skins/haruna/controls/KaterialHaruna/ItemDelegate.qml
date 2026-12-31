// SPDX-License-Identifier: GPL-3.0-or-later
// Rows have 8px corners, only those of the settings' sidebar are the same as in System Settings.
import QtQuick
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

Shared.ItemDelegate {
    id: root

    Component.onCompleted: {
        if (ListView.view && "pages" in ListView.view) return styleSidebar(ListView.view);
        if (!background || !("outerRadius" in background)) return;
        background.topLeftRadius = background.bottomLeftRadius = 8;
    }

    function styleSidebar(list) {
        if (list.topMargin === 0) {
            list.topMargin = list.bottomMargin = 8;
            Qt.callLater(list.positionViewAtBeginning);
        }
        const picture = findIcon(contentItem);
        if (!picture) return;
        picture.isMask = true;
        picture.color = Qt.binding(() => root.highlighted ? Theme.color.on_secondary_container : Theme.color.on_surface);
    }
    function findIcon(item) {
        for (const child of item?.children ?? []) {
            const found = child instanceof Kirigami.Icon ? child : findIcon(child);
            if (found) return found;
        }
        return null;
    }
}
