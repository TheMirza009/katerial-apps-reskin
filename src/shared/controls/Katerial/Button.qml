// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import Katerial.Theme

T.Button {
    id: root

    readonly property bool filled: highlighted || checked
    readonly property bool tonal: (icon.name.startsWith("network-connect") || icon.name === "list-add") && display !== T.AbstractButton.IconOnly // main actions
    readonly property color contentColor: filled ? Theme.color.on_primary : tonal ? Theme.color.on_secondary_container : Theme.color.on_surface

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    readonly property FormCards cards: FormCards { control: root }

    padding: 8
    horizontalPadding: display === T.AbstractButton.IconOnly || text === "" ? 8 : 18 // round without text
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

    contentItem: ButtonContent { control: root; color: root.contentColor }

    background: Surface {
        control: root
        contentColor: root.contentColor
        implicitWidth: 36
        implicitHeight: 36
        topLeftRadius: root.down ? 10 : height / 2
        color: root.filled ? Theme.color.primary : root.tonal ? Theme.color.secondary_container : root.flat ? Qt.alpha(Theme.color.surface_container_highest, 0) : Theme.color.surface_container_highest
    }
}
