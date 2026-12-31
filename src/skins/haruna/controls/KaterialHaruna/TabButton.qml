// SPDX-License-Identifier: GPL-3.0-or-later
// Pills. Haruna's playlist tabs bring their own contents.
import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial as Shared
import Katerial.Theme

T.TabButton {
    id: root

    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: Math.max(32, implicitContentHeight + 8)
    width: implicitWidth // or the tab bar gives all tabs the same width
    hoverEnabled: true

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    Component.onCompleted: {
        if (!("isActive" in root)) return;
        contentItem.children[0].Layout.leftMargin = 10; // clear of the round end
        for (const child of children) if (child instanceof Rectangle && child !== background) child.radius = 16; // fills while a tab is being closed
    }

    contentItem: Text {
        leftPadding: 14
        rightPadding: 14
        text: root.text
        font: root.font
        color: root.checked ? Theme.color.on_secondary_container : Theme.color.on_surface
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: height / 2
        color: root.checked ? Theme.color.secondary_container
             : root.hovered ? Theme.color.surface_container_highest : Theme.color.surface_container
        border { width: root.visualFocus ? 2 : 0; color: Theme.color.secondary }
        Behavior on color { ColorAnimation { duration: Shared.Motion.effectsDuration } }
    }
}
