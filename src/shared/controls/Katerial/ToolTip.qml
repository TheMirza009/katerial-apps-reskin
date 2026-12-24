// SPDX-License-Identifier: GPL-3.0-or-later
// Material plain tooltip.
import QtQuick
import org.kde.desktop as Desktop
import Katerial.Theme

Desktop.ToolTip {
    id: root

    horizontalPadding: 10
    verticalPadding: 5

    contentItem: Text {
        text: root.text
        textFormat: Text.PlainText
        font.family: root.font.family
        font.pixelSize: 12
        color: Theme.color.inverse_on_surface
        wrapMode: Text.Wrap
        // The implicit width is that of one unwrapped line, so this does not loop.
        width: Math.min(implicitWidth, 240)
    }
    contentWidth: Math.min(contentItem.implicitWidth, 240)

    background: Rectangle {
        radius: 6
        color: Theme.color.inverse_surface
    }
}
