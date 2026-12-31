// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import org.kde.desktop as Desktop
import org.kde.kirigami as Kirigami
import Katerial.Theme

Desktop.Popup {
    background: Kirigami.ShadowedRectangle {
        radius: 16
        color: Theme.color.surface_container_high
        shadow { size: 10; yOffset: 2; color: Qt.rgba(0, 0, 0, 0.3) }
    }
}
