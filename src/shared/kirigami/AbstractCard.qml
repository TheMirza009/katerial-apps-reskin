// SPDX-License-Identifier: GPL-3.0-or-later
// Kirigami's cards. KDE's newer settings pages (Kirigami.Form) put each section in one,
// see KDE_KIRIGAMI_FORMS_STYLE in launch.sh; older ones use FormCards.qml.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import org.kde.kirigami.templates as KT
import Katerial
import Katerial.Theme

KT.AbstractCard {
    id: root

    readonly property bool isForm: "__assignedWidthForLabels" in (contentItem ?? {})

    // In narrow windows the labels are above their settings.
    readonly property bool collapsed: isForm && (parent?.parent?.parent?.parent?.__collapsed ?? false)

    background: Rectangle {
        radius: 23
        border.width: 0 // System Monitor copies it, and the default is a black line
        color: root.showClickFeedback && root.down ? Theme.color.surface_container_highest
             : root.showClickFeedback && root.hovered ? Theme.color.surface_container_high : Theme.color.surface_container
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    }

    Component.onCompleted: {
        if (!isForm) {
            if (Qt.application.name === "kinfocenter") {
                leftPadding = rightPadding = topPadding = bottomPadding = 16; // KDE's 8 is too tight for these corners
                if ("banner" in root) styleBanner(root.banner);
            }
            return Qt.callLater(hideLines, root);
        }
        // KDE leaves out the space beside the settings, so wide ones touch the card's edge.
        implicitWidth = Qt.binding(() => contentItem.implicitWidth + contentItem.__assignedWidthForLabels + 16);
        let page = parent;
        while (page && !(page instanceof Kirigami.ScrollablePage)) page = page.parent;
        if (page) page.leftPadding = page.rightPadding = 16;
        styleTitle();
        styleEntries();
    }
    Connections {
        target: root.isForm ? root.contentItem : null
        function onChildrenChanged() { root.styleEntries(); }
        function onLabelWidthChanged() { Qt.callLater(root.measureLabels); }
    }

    // The icon and title at the top of a card, such as a disk's in Info Center.
    function styleBanner(banner) {
        const row = Array.from(banner.children).find(child => child instanceof RowLayout);
        if (!row || banner.source.toString()) return;
        const [icon, title] = row.children;
        row.spacing = 12;
        banner.titleMinimumIconSize = icon.Layout.preferredWidth = icon.Layout.preferredHeight = 24;
        title.font.pointSize = Qt.binding(() => Math.max(12, Kirigami.Theme.defaultFont.pointSize * 1.2)); // 16px, or more with a large font
        title.font.weight = Font.Medium;
        banner.leftPadding = banner.topPadding = banner.rightPadding = 16;
        banner.bottomPadding = 0;
        banner.implicitHeight = Qt.binding(() => row.implicitHeight + 20); // KDE counts on its own, smaller padding
        if (root.footer) root.footer.leftPadding = root.footer.rightPadding = -12; // the buttons' icons line up with the text
    }

    // Space replaces the lines between a card's columns, as in System Monitor.
    property list<Item> watched: []
    function hideLines(item) {
        if (!watched.includes(item)) { // the columns load one by one
            watched.push(item);
            item.childrenChanged.connect(() => hideLines(item));
        }
        for (const child of item.children) {
            if (child instanceof Kirigami.Separator) child.opacity = 0;
            else if (child instanceof Loader || child instanceof RowLayout || child === root.contentItem) hideLines(child);
            else if (child instanceof T.Control) styleFace(child);
        }
    }

    // CHARTS: System Monitor's faces. KDE makes up a rainbow and saves it with the page, so only
    // what is drawn changes here, never the saved colours.
    readonly property list<color> chartColors: {
        const first = Theme.color.primary, second = Theme.color.tertiary;
        const turned = angle => Qt.hsla((first.hslHue + angle / 360 + 1) % 1, second.hslSaturation, first.hslLightness, 1);
        const colors = [first, second, turned(-60), turned(120)];
        return colors.concat(colors.map(color => Kirigami.ColorUtils.linearInterpolation(color, Theme.color.surface_container, 0.4)));
    }
    function styleFace(holder) {
        const face = holder.contentItem;
        if (!face) return holder.contentItemChanged.connect(() => styleFace(holder)); // it comes a little later
        if (!face.controller || !face.colorSource) return;
        face.colorSource.map = Qt.binding(() => {
            const map = {}, sensors = face.controller.highPrioritySensorIds;
            for (let i = 0; i < sensors.length; ++i) map[sensors[i]] = chartColors[i % chartColors.length];
            return map;
        });
        roundSquares(face);
    }
    function roundSquares(item) {
        if (item instanceof T.ScrollView || item instanceof T.ProgressBar) return; // no legend inside
        if (!watched.includes(item)) {
            watched.push(item);
            if ("indicator" in item && "maximumValueWidth" in item) { // one entry of a legend
                const loader = item.contentItem.children[0];
                const round = () => { if (loader.item instanceof Rectangle) loader.item.radius = 4; };
                loader.itemChanged.connect(round);
                return round();
            }
            item.childrenChanged.connect(() => roundSquares(item)); // legends are filled later
        }
        for (const child of item.children) roundSquares(child);
    }

    // The section's title sits above the card.
    function styleTitle() {
        const section = parent, title = section?.header;
        if (!title) return;
        section.spacing = 12;
        title.font.pointSize = 12; // 16px
        title.font.weight = Font.Medium;
        title.leftPadding = 4;
    }

    // Labels start at the card's left edge, as in the older forms. Space replaces the lines.
    function styleEntries() {
        for (const entry of contentItem.children) {
            if (!("__textLabelWidth" in entry)) {
                if (entry.children.length === 1) entry.children[0].opacity = 0;
                continue;
            }
            const label = entry.children[0];
            label.anchors.right = undefined;
            label.x = 12;
            label.color = Qt.binding(() => Theme.color.on_surface_variant);
            const option = entry.contentItem;
            if (option instanceof T.CheckBox || option instanceof T.RadioButton) // long options wrap inside the card
                option.Layout.maximumWidth = Qt.binding(() => root.width - (root.collapsed ? 0 : contentItem.__assignedWidthForLabels) - 36);
            fit(entry);
        }
        Qt.callLater(measureLabels);
    }

    // KDE measures the labels before they have their font, and leaves little space after them.
    function measureLabels() {
        const widths = Array.from(contentItem.children).map(entry => entry.__textLabelWidth ?? 0);
        const widest = Math.max(0, ...widths);
        const wanted = widest > 0 ? widest + 8 : 0;
        if (contentItem.labelWidth === wanted) return;
        contentItem.labelWidth = wanted;
        parent?.parent?.parent?.relayoutLabels(); // Form's layout, which lines up all groups
    }

    // Shrinks a row that cannot get narrower, such as the theme pictures, to stay inside the card.
    // Not for items as tall as the row: a shortcut's clear button is as wide as it is tall, so
    // shrinking it would change the row's width again, without end.
    function fit(entry) {
        const row = entry.contentItem;
        if (!(row instanceof RowLayout) || Array.from(row.children).some(child => child.Layout.fillWidth || child.Layout.fillHeight)) return;
        row.transformOrigin = Item.TopLeft;
        row.scale = Qt.binding(() => {
            const labels = root.collapsed ? 0 : contentItem.__assignedWidthForLabels;
            return Math.min(1, (root.width - labels - 32) / Math.max(1, row.implicitWidth));
        });
        row.parent.Layout.preferredHeight = Qt.binding(() => row.implicitHeight * row.scale);
    }
}
