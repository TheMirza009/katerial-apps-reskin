// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

Shared.ScrollView {
    id: root

    readonly property SettingsCards cards: SettingsCards { view: root }

    Component.onCompleted: {
        if (!(contentItem instanceof ListView) || !findPanel()) return;
        anchors.leftMargin = anchors.rightMargin = 8;
        contentItem.contentItem.childrenChanged.connect(() => Qt.callLater(styleRows));
        Qt.callLater(styleRows);
    }

    // The playlist and the transcript slide in over the video.
    function findPanel() {
        let item = parent;
        while (item && !("pageEdgeBorder" in item)) item = item.parent;
        return item;
    }

    // THE PLAYLIST'S ROWS are not controls, so only their colour and corners change.
    function styleRows() {
        for (const row of contentItem.contentItem.children) {
            const back = row.dragRect;
            if (!back || back.radius === 8) continue;
            back.radius = 8;
            back.color = Qt.binding(() => row.state === "Selected" || row.state === "Highlighted" ? Theme.color.secondary_container
                                        : row.state === "Hovered" ? Theme.color.surface_container_highest
                                        : Qt.alpha(Theme.color.surface_container, row.alpha < 1 ? 0.85 : 1));
        }
    }
}
