// SPDX-License-Identifier: GPL-3.0-or-later
// Material dialog actions: text only, the confirming button filled and last.
import QtQuick
import QtQuick.Templates as T
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.DialogButtonBox {
    id: root

    buttonLayout: T.DialogButtonBox.GnomeLayout
    padding: 16
    delegate: Button {}

    // Apps add buttons of their own too, so style whatever is in the box.
    function styleButtons() {
        // Kirigami lists an app's own actions with Cancel last.
        const last = itemAt(count - 1);
        if (count > 1 && last?.icon.name.startsWith("dialog-cancel")) moveItem(count - 1, 0);
        for (let index = 0; index < count; ++index) {
            const button = itemAt(index);
            if (!(button instanceof T.Button)) continue;
            const role = button.T.DialogButtonBox.buttonRole;
            button.highlighted = Qt.binding(() => button.enabled && (role === T.DialogButtonBox.AcceptRole || role === T.DialogButtonBox.YesRole));
            button.display = T.AbstractButton.TextOnly;
        }
    }
    onCountChanged: Qt.callLater(styleButtons)
    Component.onCompleted: Qt.callLater(() => { styleButtons(); styleDialog(); })

    // Kirigami's own dialogs don't use Dialog.qml, so give them the same shape and spacing.
    function styleDialog() {
        let bar = parent, popup = bar?.parent;
        while (popup && !(bar instanceof T.Control && "bufferMode" in bar)) { bar = popup; popup = bar.parent; }
        if (!popup) return;
        bar.padding = 20;
        for (const part of popup.children) {
            if (part instanceof Kirigami.ShadowedRectangle) {
                part.radius = 28;
                part.color = Qt.binding(() => Theme.color.surface_container_high);
                part.border.width = 0;
            } else if ("dialog" in part) { // the title bar
                part.leftPadding = 20;
                part.topPadding = 14;
            } else if (part instanceof T.ScrollView) {
                const text = part.contentItem?.contentItem?.children[0];
                if (text && "leftPadding" in text) {
                    text.leftPadding = text.rightPadding = 20;
                    text.topPadding = 18;
                }
            }
        }
    }

    contentItem: ListView {
        implicitWidth: contentWidth
        implicitHeight: 36
        model: root.contentModel
        spacing: root.spacing
        orientation: ListView.Horizontal
        boundsBehavior: Flickable.StopAtBounds
    }
}
