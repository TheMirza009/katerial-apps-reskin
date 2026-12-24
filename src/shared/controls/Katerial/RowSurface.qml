// SPDX-License-Identifier: GPL-3.0-or-later
// The shape behind list rows: large corners outside a group, small ones where rows touch.
// In a list the rows of a section form a group. In a table the first cell draws its whole row.
import QtQuick
import Katerial.Theme

Surface {
    id: root

    property int outerRadius: 17

    // LIST. Rows may be wrapped in another item, as in Plasma Search.
    readonly property Item row: control.ListView.view ? control : control.parent
    readonly property ListView list: row?.ListView.view ?? null
    readonly property bool first: table ? tableRow === 0 : entry ? entry.index === Math.min(...entries)
        : !list || row.ListView.previousSection !== row.ListView.section || row.y <= list.originY + (list.headerItem?.height ?? 0) + 1
    readonly property bool last: table ? tableRow === table.rows - 1 : entry ? entry.index === Math.max(...entries)
        : !list || row.ListView.nextSection !== row.ListView.section || row.y + row.height >= list.originY + list.contentHeight - (list.footerItem?.height ?? 0) - 1

    // SIDEBAR of an app, such as System Monitor's pages. Its rows sit in a column, each in an item of its own.
    readonly property Item entry: "drawerCollapsed" in control && "index" in (control.parent ?? {}) ? control.parent : null
    readonly property var entries: entry ? Array.from(entry.parent?.children ?? []).filter(item => "tAction" in item && item.visible).map(item => item.index) : []

    // TABLE
    readonly property TableView table: control.TableView.view
    readonly property int tableRow: table ? control["model"].row : -1
    readonly property bool lit: control.highlighted || control.down

    hovered: table ? pointer.hovered && pointer.rowUnder === tableRow : control.hovered
    HoverHandler {
        id: pointer
        readonly property int rowUnder: root.table ? root.table.cellAtPosition(point.position, true).y : -1
        parent: root.table ?? root
        enabled: root.table !== null && root.visible
    }

    visible: !table || control["model"].column === 0
    contentColor: control.highlighted ? Theme.color.on_secondary_container : Theme.color.on_surface
    implicitHeight: 40
    topLeftRadius: lit ? 23 : first ? outerRadius : 6
    bottomLeftRadius: lit ? 23 : last ? outerRadius : 6
    color: control.highlighted ? Theme.color.secondary_container : Theme.color.surface_container

    Component.onCompleted: {
        if (!table || !visible) return;
        control.z = -1; // below the row's other cells
        width = Qt.binding(() => Math.max(table.contentWidth, table.width - table.leftMargin - table.rightMargin));
    }
}
