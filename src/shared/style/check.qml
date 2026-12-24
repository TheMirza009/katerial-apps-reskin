// SPDX-License-Identifier: GPL-3.0-or-later
// Loaded once after each build, to see that Qt and KDE still accept every restyled part.
import QtQuick
import QtQuick.Controls
import org.kde.kirigami as Kirigami
import Katerial.Theme

Item {
    // False when Qt or Kirigami silently used their own parts instead of ours.
    readonly property bool isOurs: "contentColor" in button && "isForm" in card && "atEdge" in message && Theme.color.primary.a === 1

    BusyIndicator {}
    Button { id: button }
    CheckBox {}
    CheckDelegate {}
    ComboBox {}
    Dialog {}
    DialogButtonBox {}
    HorizontalHeaderView {}
    ItemDelegate {}
    Menu { MenuItem {} }
    RadioButton {}
    ScrollBar {}
    ScrollView {}
    Slider {}
    SpinBox {}
    Switch {}
    TextField {}
    ToolBar {}
    ToolButton {}
    ToolTip {}
    Kirigami.FormLayout { TextField {} }
    Kirigami.AbstractApplicationHeader {}
    Kirigami.AbstractCard { id: card }
    Kirigami.InlineMessage { id: message }
}
