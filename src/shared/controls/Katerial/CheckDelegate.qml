// SPDX-License-Identifier: GPL-3.0-or-later
// Rows of a list with a checkbox.
import QtQuick
import QtQuick.Templates as T
import org.kde.desktop as Desktop

Desktop.CheckDelegate {
    id: root

    verticalPadding: 4
    topPadding: verticalPadding
    bottomPadding: verticalPadding
    horizontalPadding: 14
    topInset: 1
    bottomInset: 1
    leftInset: 4
    rightInset: 4
    opacity: enabled ? 1 : 0.4

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    indicator: CheckIndicator {
        x: root.mirrored ? root.width - width - root.horizontalPadding : root.horizontalPadding
        y: root.display === T.AbstractButton.TextUnderIcon ? 0 : (root.height - height) / 2
        control: root
    }

    background: RowSurface { control: root }
}
