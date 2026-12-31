// SPDX-License-Identifier: GPL-3.0-or-later
// Thick track, gap and thin handle, as in shared/controls/Katerial/Slider.qml.
import QtQuick
import QtQuick.Templates as T
import Katerial.Theme

Item {
    id: root

    required property T.Slider slider
    property int thickness: 18
    readonly property real middle: 2 + slider.position * (width - 4)

    Rectangle {
        y: (parent.height - height) / 2
        width: Math.max(0, root.middle - 6)
        height: root.thickness
        topLeftRadius: 6
        bottomLeftRadius: 6
        topRightRadius: 2
        bottomRightRadius: 2
        color: Theme.color.primary
    }
    Rectangle {
        x: root.middle + 6
        y: (parent.height - height) / 2
        width: Math.max(0, parent.width - x)
        height: root.thickness
        topLeftRadius: 2
        bottomLeftRadius: 2
        topRightRadius: 6
        bottomRightRadius: 6
        color: Theme.color.secondary_container
    }
    Rectangle {
        x: root.middle - width / 2
        width: root.slider.pressed ? 2 : 4
        height: parent.height
        radius: width / 2
        color: Theme.color.primary
    }
}
