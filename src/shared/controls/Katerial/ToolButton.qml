// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.ToolButton {
    id: root

    readonly property bool tonal: icon.name === "list-add-symbolic" && display !== T.AbstractButton.IconOnly // "Pair Device…"
    readonly property color contentColor: checked || tonal ? Theme.color.on_secondary_container : Theme.color.on_surface

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    padding: 8
    horizontalPadding: display === T.AbstractButton.IconOnly || text === "" ? 8 : 14 // square without text
    opacity: enabled ? 1 : 0.4
    hoverEnabled: true

    Kirigami.MnemonicData.enabled: enabled && visible
    Kirigami.MnemonicData.controlType: Kirigami.MnemonicData.ActionElement
    Kirigami.MnemonicData.label: display !== T.AbstractButton.IconOnly ? text : ""
    Shortcut {
        sequence: root.Kirigami.MnemonicData.sequence
        onActivated: root.animateClick()
    }

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    contentItem: ButtonContent { control: root; color: root.contentColor; hasMenu: root.text !== "" && root.Accessible.role === Accessible.ButtonMenu }

    background: Surface {
        control: root
        contentColor: root.contentColor
        implicitWidth: 38
        implicitHeight: 38
        topLeftRadius: root.down ? 10 : root.checked ? 12 : height / 2
        color: root.checked || root.tonal ? Theme.color.secondary_container : Qt.alpha(Theme.color.surface_container_highest, 0)
    }
}
