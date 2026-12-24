// SPDX-License-Identifier: GPL-3.0-or-later
// Message bars: a filled container in the colour of the message, clear of the page's edges.
import QtQuick
import org.kde.kirigami as Kirigami
import org.kde.kirigami.templates as KT
import Katerial.Theme

KT.InlineMessage {
    id: root

    readonly property string role: type === Kirigami.MessageType.Error ? "error_container"
                                 : type === Kirigami.MessageType.Warning ? "tertiary_container" : "secondary_container"
    readonly property bool atEdge: position !== KT.InlineMessage.Position.Inline

    leftInset: atEdge ? 16 : 0
    rightInset: leftInset
    topInset: atEdge ? 4 : 0
    bottomInset: topInset
    leftPadding: leftInset + 12
    rightPadding: rightInset + 8
    topPadding: topInset + 8
    bottomPadding: bottomInset + 8

    Kirigami.Theme.inherit: false
    Kirigami.Theme.textColor: Theme.color["on_" + role]

    background: Rectangle {
        radius: 16
        color: Theme.color[root.role]
    }
}
