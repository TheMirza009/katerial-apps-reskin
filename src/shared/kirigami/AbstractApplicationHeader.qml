// SPDX-License-Identifier: GPL-3.0-or-later
// The bar with a page's title. It has the page's own colour, also while the page loads, and no line.
import QtQuick
import org.kde.kirigami as Kirigami
import org.kde.kirigami.templates as KT
import Katerial.Theme

KT.AbstractApplicationHeader {
    Kirigami.Theme.inherit: false
    Kirigami.Theme.colorSet: Kirigami.Theme.Header
    background: Rectangle { color: Theme.color.background }
}
