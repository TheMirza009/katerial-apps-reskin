// SPDX-License-Identifier: GPL-3.0-or-later
// Info Center's pages: their text, lists and values sit on cards. ScrollView makes one of these for
// every scroll area, and it finds out which page that is on. Does nothing in other apps.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

QtObject {
    id: root

    required property T.ScrollView view
    readonly property int pageSpace: 16 // around the cards
    readonly property int cardPadding: 16

    Component.onCompleted: if (Qt.application.name === "kinfocenter") Qt.callLater(style)

    function style() {
        const page = findPage();
        if (!page) return;
        if ("output" in page && view !== page.contentItem) styleOutput(page.contentItem);
        else if (view.parent instanceof GridLayout) styleList(page, view.parent);
        else if (view === page.contentItem) stylePage(page);
    }

    function findPage() {
        let item = view.parent;
        while (item && !(item instanceof Kirigami.Page)) item = item.parent;
        return item;
    }

    function find(item, matches) {
        for (const child of item?.children ?? []) {
            const found = matches(child) ? child : find(child, matches);
            if (found) return found;
        }
        return null;
    }

    function putOnCard(control, padding) {
        control.background = card.createObject(control);
        control.topPadding = control.bottomPadding = control.leftPadding = control.rightPadding = padding;
    }

    // THE TEXT OF A COMMAND, below a filter that slides in
    function styleOutput(column) {
        column.anchors.margins = pageSpace;
        column.anchors.topMargin = 4;
        column.clip = true;
        const filter = Array.from(column.children).find(child => child instanceof T.ToolBar);
        if (filter) filter.implicitHeight = 56; // KDE's is lower than our search field, which then showed below the title
        putOnCard(view, cardPadding);
        const text = find(view.contentItem, child => "textDocument" in child && child instanceof T.Control);
        if (!text) return;
        text.padding = 0;
        text.width = Qt.binding(() => view.availableWidth);
    }

    // SAMBA: two lists side by side, each with a title in the row above
    function styleList(page, grid) {
        page.horizontalPadding = pageSpace;
        page.topPadding = 4;
        grid.columnSpacing = pageSpace;
        putOnCard(view, 8);
        for (const title of grid.children) if (title instanceof Kirigami.Heading) styleTitle(title);
    }

    function styleTitle(title) {
        title.font.pointSize = Theme.titleSize;
        title.font.weight = Font.Medium;
        title.leftPadding = title.rightPadding = 4;
    }

    function stylePage(page) {
        const contents = find(view.contentItem, child => "flickable" in child && child.parent instanceof MouseArea)?.children ?? [];
        const text = Array.from(contents).find(child => "textDocument" in child);
        if (text) { // Memory
            page.leftPadding = page.rightPadding = page.bottomPadding = pageSpace;
            page.topPadding = 4;
            putOnCard(text, cardPadding);
        }
        for (const child of contents) if (child instanceof ColumnLayout) styleEnergy(child);
    }

    // ENERGY: a chart, and groups of values
    function styleEnergy(column) {
        const chart = find(column, child => "xDuration" in child && "yLabel" in child);
        if (!chart) return;
        const chartCard = Array.from(column.children).find(child => child instanceof Kirigami.AbstractCard);
        chartCard.Layout.leftMargin = chartCard.Layout.rightMargin = pageSpace - 28; // FormCards makes the page's sides wider for its own cards
        const buttons = chartCard.footer; // KDE only moves some to a second row in windows that are narrower than ours need
        buttons.columns = Qt.binding(() => {
            const needed = Array.from(buttons.children).reduce((sum, child) => sum + Math.max(child.implicitWidth, child.Layout.minimumWidth), 0);
            return needed + 4 * buttons.columnSpacing > chartCard.availableWidth ? 3 : 5;
        });
        chartCard.Layout.minimumHeight = Qt.binding(() => Kirigami.Units.gridUnit * (buttons.columns === 3 ? 17 : 12)); // room for the second row
        const theme = chart.children[0].theme;
        theme.backgroundVisible = theme.plotAreaBackgroundVisible = false;
        for (const lines of [theme.grid, theme.axisX, theme.axisY]) lines.mainColor = lines.subColor = Qt.binding(() => Theme.color.outline_variant);
        for (const form of column.children) if (form instanceof Kirigami.FormLayout) cards.createObject(form, { control: form.children[2] });
    }

    readonly property Component card: Rectangle {
        radius: 23
        color: Theme.color.surface_container
    }
    readonly property Component cards: FormCards {}
}
