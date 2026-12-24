// SPDX-License-Identifier: GPL-3.0-or-later
// Search fields are filled pills, all others are Material outlined fields.
import QtQuick
import QtQuick.Templates as T
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.TextField {
    id: root

    readonly property bool isSearch: "autoAccept" in root // only Kirigami's SearchField has it
    readonly property string label: isSearch || Kirigami.FormData.label !== "" ? "" : placeholderText // forms have their own labels
    readonly property int labelSpace: label !== "" ? 8 : 0

    implicitHeight: (isSearch ? 40 : 44) + labelSpace

    padding: 9
    topPadding: padding + labelSpace
    leftPadding: 14
    rightPadding: 14
    // Kirigami's password field moves the text to the edge when it has no left icon.
    Component.onCompleted: {
        if (leftPadding < 14) leftPadding = 14;
        if (labelSpace > 0) // keep the icons level with the text
            for (const row of children) if ("layoutDirection" in row) row.anchors.topMargin = labelSpace;
        for (const sibling of parent?.children ?? []) if (sibling instanceof Kirigami.InlineMessage) makeHint(sibling);
        if (isSearch) spaceBelow();
    }

    // Keeps the list clear of a search field in the page's header.
    function spaceBelow() {
        let page = parent;
        while (page && !(page instanceof Kirigami.ScrollablePage)) page = page.parent;
        if (page?.header) page.contentItem.anchors.topMargin = 8;
        if (page) styleSidebar(page);
    }

    // System Settings: a slightly wider sidebar with the same space on both sides.
    function styleSidebar(page) {
        let sidebar = page;
        while (sidebar && !("searchMode" in sidebar && "headerHeight" in sidebar)) sidebar = sidebar.parent;
        if (!sidebar) return;
        sidebar.implicitWidth = Qt.binding(() => sidebar.wideScreen ? 588 : 294);
        parent.anchors.leftMargin = 3;
        parent.anchors.rightMargin = 4;
        insetList(page);
        sidebar.pageStack.pagePushed.connect(insetList); // the second column
    }
    function insetList(page) {
        const view = page.contentItem;
        view.anchors.leftMargin = 5;
        view.anchors.rightMargin = Qt.binding(() => view.T.ScrollBar.vertical.visible ? 0 : 11); // the scrollbar has its own space
    }

    // A message beside a field is Material supporting text: small and plain.
    function makeHint(message) {
        const [icon, text] = message.contentItem.children;
        message.background.visible = false;
        message.leftPadding = message.topPadding = message.bottomPadding = 5;
        icon.visible = false;
        icon.width = 0;
        text.font.pointSize = 9;
        text.color = Qt.binding(() => message.type === Kirigami.MessageType.Error || message.type === Kirigami.MessageType.Warning
                                      ? Theme.color.error : Theme.color.on_surface_variant);
    }
    color: Theme.color.on_surface
    placeholderTextColor: isSearch || label === "" ? Theme.color.on_surface_variant : "transparent" // the box draws it as a label
    selectionColor: Theme.color.primary
    selectedTextColor: Theme.color.on_primary
    opacity: enabled ? 1 : 0.5

    background: Loader {
        sourceComponent: root.isSearch ? pill : outlined
    }

    readonly property FormCards cards: FormCards { control: root }

    Component {
        id: outlined
        OutlinedBox { field: root; label: root.label }
    }
    Component {
        id: pill
        Rectangle {
            implicitWidth: 200
            implicitHeight: 40
            radius: root.activeFocus ? 12 : height / 2
            color: root.hovered && !root.activeFocus ? Theme.color.surface_container_highest : Theme.color.surface_container_high
            border.width: 2
            border.color: root.activeFocus ? Theme.color.primary : Qt.alpha(Theme.color.primary, 0)
            Behavior on radius { NumberAnimation { duration: Motion.spatialDuration; easing.type: Easing.BezierSpline; easing.bezierCurve: Motion.spatial } }
            Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
            Behavior on border.color { ColorAnimation { duration: Motion.effectsDuration } }
        }
    }
}
