// SPDX-License-Identifier: GPL-3.0-or-later
// Puts a card behind each group of settings in the Kirigami.FormLayout that holds this
// control. Groups end at a separator. Does nothing outside a form.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

QtObject {
    id: root

    required property Item control
    property Item form
    readonly property int sidePadding: 16 // between a card's edge and its contents

    Component.onCompleted: Qt.callLater(adopt)

    function adopt() {
        let item = control.parent;
        while (item && !(item instanceof Kirigami.FormLayout)) item = item.parent;
        // Several fields share a form; the first one makes the cards.
        if (!item || item.children[1].children.length > 0) return;
        form = item;
        const grid = form.children[0], back = form.children[1]; // FormLayout's grid, and a helper that is always empty
        back.z = -1;
        const page = form.scrollablePage;
        if (page) {
            page.leftPadding = page.rightPadding = sidePadding + 12; // room for the card's sides
        }
        else form.Layout.leftMargin = form.Layout.rightMargin = sidePadding + 8;
        for (const row of rows()) letOptionsWrap(row instanceof RowLayout ? row.children : [row]);
        (page ?? form.parent).widthChanged.connect(() => Qt.callLater(fit));
        grid.wideImplicitWidthChanged.connect(() => Qt.callLater(fit));
        fit();
        grid.rowSpacing = rows().some(row => row instanceof TextInput) ? 10 : 6;
        for (const label of grid.buddies) {
            if (label.item.Kirigami.FormData.isSection) {
                styleTitle(label);
                continue;
            }
            const several = label.item.Kirigami.FormData.buddyFor !== label.item; // level with the first control of a column
            label.Layout.alignment = Qt.AlignLeft | (several ? Qt.AlignTop : Qt.AlignVCenter);
            label.color = Qt.binding(() => Theme.color.on_surface_variant);
        }
        for (const separator of rows().filter(row => row.Kirigami.FormData.isSection)) {
            if (separator instanceof Kirigami.Heading) { // the title itself, as on Info Center's Energy page
                styleTitle(separator);
                continue;
            }
            separator.opacity = 0;
            if (separator.Kirigami.FormData.label === "") separator.Layout.preferredHeight = 13; // or the cards touch
        }
        cards.createObject(back);
        const picture = Array.from(form.parent.children).find(sibling => sibling instanceof Kirigami.Icon);
        if (picture) frame(picture);
        else if (form.parent instanceof ColumnLayout && isBelowOthers()) form.Layout.topMargin = 28; // clear of the user's picture
        else if (page) page.topPadding = 16; // room for the first card's edge
        const all = rows().filter(row => row.visible), first = all[0];
        if (!first) return;
        if (!page) { // in a page's header or footer
            space(first, "topMargin", 16);
            space(all[all.length - 1], "bottomMargin", 20);
        }
        if (first.Kirigami.FormData.label === "" && !(first instanceof T.CheckBox)) first.Layout.preferredHeight = first.implicitHeight + 16; // the card starts below it
    }

    function isBelowOthers() { return Array.from(form.parent.children).find(sibling => sibling.visible) !== form; }

    // Section titles sit above their card, in line with its edge.
    function styleTitle(title) {
        title.Layout.alignment = Qt.AlignLeft | Qt.AlignBottom;
        title.Layout.leftMargin = 4 - sidePadding;
        title.font.pointSize = Theme.titleSize;
        title.font.weight = Font.Medium;
    }

    // Adds space above or below a row and its label.
    function space(row, side, size) {
        for (const cell of form.children[0].children) if (cell.item === row) cell.Layout[side] = size;
    }

    // Rows that would not fit get less space between label and field, so they stay side by side.
    function fit() {
        const grid = form.children[0];
        const contents = grid.wideImplicitWidth - grid.columnSpacing;
        const available = form.scrollablePage ? form.scrollablePage.width - 2 * (sidePadding + 12) : form.parent.width - 2 * (sidePadding + 8);
        const spacing = contents + 32 <= available ? 32 : 8;
        if (spacing === grid.columnSpacing) return;
        grid.wideImplicitWidth += spacing - grid.columnSpacing;
        grid.columnSpacing = spacing;
    }

    // Long options get narrower and wrap, instead of running out of the window.
    function letOptionsWrap(options) {
        for (const option of options) {
            if (!(option instanceof T.CheckBox || option instanceof T.RadioButton) || option.Layout.fillWidth || option.text === "") continue;
            option.Layout.fillWidth = true;
            option.Layout.preferredWidth = option.Layout.maximumWidth = Qt.binding(() => Math.ceil(option.implicitWidth) + 1); // rounded down, it would wrap
        }
    }

    function rows() { return Array.from(form.children).slice(2).filter(row => !(row instanceof Repeater)); }

    // The device's picture sits in a cookie.
    function frame(picture) {
        picture.Layout.preferredWidth = 56;
        picture.Layout.margins = 36;
        cookie.createObject(picture);
    }

    // Rows that only hold a button, and empty ones used as space.
    function isAction(row) {
        return row instanceof T.Button || (row.Kirigami.FormData.label === "" && !(row instanceof T.Control)
            && !(row instanceof Text) && (row.children.length === 0 || (row.children[0] instanceof T.Button && !(row.children[0] instanceof T.Switch))));
    }

    // The first and last row of each group. Buttons at its ends stay outside the card.
    function findGroups() {
        const found = [];
        let group = [];
        const close = () => {
            const start = group.findIndex(row => row.Kirigami.FormData.label !== "" || row instanceof T.CheckBox);
            const settings = start < 0 ? [] : group.slice(start).filter(row => !isAction(row));
            if (settings.length > 0) {
                const bottom = settings[settings.length - 1];
                if (group.indexOf(bottom) < group.length - 1) { // buttons start below the card
                    bottom.Layout.preferredHeight = bottom.implicitHeight + 16;
                    const label = form.children[0].buddies.find(buddy => buddy.item === bottom);
                    if (label) label.Layout.bottomMargin = 16;
                }
                found.push({ top: settings[0], bottom });
            }
            group = [];
        };
        for (const row of rows()) {
            if (row.Kirigami.FormData.isSection) close();
            else if (row.visible) group.push(row);
        }
        close();
        return found;
    }

    property Component cookie: Cookie {
        anchors.centerIn: parent
        z: -1
        width: 112
        height: 112
        color: Theme.color.secondary_container
    }

    property Component cards: Item {
        Repeater {
            model: root.findGroups()
            Rectangle {
                required property var modelData
                readonly property Item grid: root.form.children[0]
                x: grid.x - root.sidePadding
                readonly property Item label: grid.buddies.find(buddy => buddy.item === modelData.top) ?? null
                y: (label?.visible ? Math.min(label.y, modelData.top.y) : modelData.top.y) - 12 // labels may be above their field
                width: grid.width + 2 * root.sidePadding
                height: modelData.bottom.y + modelData.bottom.height + 12 - y
                radius: 23
                color: Theme.color.surface_container
            }
        }
    }
}
