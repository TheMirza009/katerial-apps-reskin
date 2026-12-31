// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Katerial as Shared

Shared.ToolButton {
    id: root

    // The warning signs in the settings are red.
    Component.onCompleted: if (icon.color.a > 0) contentItem.color = Qt.binding(() => root.icon.color)
}
