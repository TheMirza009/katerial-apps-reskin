// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import Katerial.Theme

T.ScrollBar {
    id: root

    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    padding: 3
    minimumSize: 0.08

    // Delayed, or the size is still wrong while the page is loading (QTBUG-106118).
    Binding on visible {
        delayed: true
        value: root.size > 0 && root.size < 1 && root.policy !== T.ScrollBar.AlwaysOff
    }

    contentItem: Rectangle {
        implicitWidth: 5
        implicitHeight: 5
        radius: 3
        color: root.pressed ? Theme.color.primary : root.hovered ? Theme.color.outline : Theme.color.outline_variant
        Behavior on color { ColorAnimation { duration: Motion.effectsDuration } }
    }
}
