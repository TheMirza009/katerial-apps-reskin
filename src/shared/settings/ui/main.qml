// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kcmutils as KCM
import org.kde.kirigami as Kirigami

KCM.SimpleKCM {
    id: root

    readonly property var settings: kcm.settings
    readonly property bool usesWallpaper: settings.source === "wallpaper" && kcm.noWallpaper === ""

    function choose(mainColour) {
        settings.source = "built-in";
        settings.mainColour = mainColour;
    }

    Kirigami.FormLayout {
        // ── Colours ──────────────────────────────────────────────────────────
        Item {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "Colours"
        }
        QQC2.RadioButton {
            Kirigami.FormData.label: "Mode:"
            text: "Same as the system"
            QQC2.ButtonGroup.group: modes
            checked: settings.mode === "system"
            onToggled: settings.mode = "system"
        }
        QQC2.RadioButton {
            text: "Light"
            QQC2.ButtonGroup.group: modes
            checked: settings.mode === "light"
            onToggled: settings.mode = "light"
        }
        QQC2.RadioButton {
            text: "Dark"
            QQC2.ButtonGroup.group: modes
            checked: settings.mode === "dark"
            onToggled: settings.mode = "dark"
        }

        QQC2.RadioButton {
            Kirigami.FormData.label: "Made from:"
            text: "The wallpaper"
            QQC2.ButtonGroup.group: sources
            enabled: kcm.noWallpaper === ""
            checked: root.usesWallpaper
            onToggled: settings.source = "wallpaper"
        }
        QQC2.RadioButton {
            text: "A main colour"
            QQC2.ButtonGroup.group: sources
            checked: !root.usesWallpaper
            onToggled: settings.source = "built-in"
        }
        QQC2.Label {
            Layout.maximumWidth: 360
            visible: kcm.noWallpaper !== ""
            text: kcm.noWallpaper
            font: Kirigami.Theme.smallFont
            wrapMode: Text.Wrap
        }
        RowLayout {
            Kirigami.FormData.label: "Main colour:"
            spacing: 8

            Repeater {
                model: [
                    { name: "Blue", colour: "" }, { name: "Violet", colour: "#7a5cc4" }, { name: "Pink", colour: "#b8487f" }, { name: "Red", colour: "#b84a3e" },
                    { name: "Orange", colour: "#b0671d" }, { name: "Green", colour: "#4a8a3c" }, { name: "Teal", colour: "#1f8a86" }
                ]
                Swatch {
                    required property var modelData
                    name: modelData.name
                    colour: modelData.colour || "#3a608f"
                    checked: !root.usesWallpaper && settings.mainColour === modelData.colour
                    onClicked: root.choose(modelData.colour)
                }
            }
            Swatch {
                id: own
                name: "Own colour…"
                icon.name: "color-picker"
                checked: !root.usesWallpaper && !Array.from(parent.children).some(swatch => swatch !== own && swatch.checked)
                colour: checked ? settings.mainColour : "transparent"
                onClicked: picker.open()
            }
        }

        // ── File icons ───────────────────────────────────────────────────────
        Item {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "File icons"
        }
        QQC2.Switch {
            Kirigami.FormData.label: "Material icons:"
            text: "Use them for files and folders"
            checked: settings.files
            onToggled: settings.files = checked
        }
        QQC2.Label {
            Layout.maximumWidth: 360
            text: "Only in apps that open with the skin. An app changes the next time you open it."
            font: Kirigami.Theme.smallFont
            wrapMode: Text.Wrap
        }
        QQC2.RadioButton {
            Kirigami.FormData.label: "Their colours:"
            text: "From the theme"
            QQC2.ButtonGroup.group: fileColours
            enabled: settings.files
            checked: settings.fileColours === "theme"
            onToggled: settings.fileColours = "theme"
        }
        QQC2.RadioButton {
            text: "KDE's own"
            QQC2.ButtonGroup.group: fileColours
            enabled: settings.files
            checked: settings.fileColours === "kde"
            onToggled: settings.fileColours = "kde"
        }
        QQC2.RadioButton {
            text: "One colour"
            QQC2.ButtonGroup.group: fileColours
            enabled: settings.files
            checked: settings.fileColours === "single"
            onToggled: settings.fileColours = "single"
        }

        // ── Default apps ─────────────────────────────────────────────────────
        Item {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "Default apps"
        }
        QQC2.Switch {
            Kirigami.FormData.label: "Always skinned:"
            text: "Open these apps with the skin"
            enabled: kcm.installed
            checked: settings.apps.length > 0
            onToggled: settings.apps = checked ? kcm.apps.map(app => app.id) : []
        }
        QQC2.Label {
            Layout.maximumWidth: 360
            text: !kcm.installed ? "Run install.sh to use this."
                : kcm.commandsAreUsed ? "An app changes the next time you open it. This page always stays in System Settings."
                : "This only works from your menu. Buttons and shortcuts open the normal apps, because ~/.local/bin does not come first in your PATH."
            font: Kirigami.Theme.smallFont
            wrapMode: Text.Wrap
        }
        Repeater {
            model: kcm.apps
            QQC2.CheckBox {
                required property var modelData
                text: modelData.name
                enabled: kcm.installed && settings.apps.length > 0
                checked: settings.apps.includes(modelData.id)
                onToggled: settings.apps = kcm.apps.map(app => app.id).filter(id => id === modelData.id ? checked : settings.apps.includes(id))
            }
        }

        // ── Basic look ───────────────────────────────────────────────────────
        Item {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "Other KDE apps"
        }
        QQC2.Switch {
            Kirigami.FormData.label: "Basic look:"
            text: "Give these apps the same colours and shapes"
            enabled: kcm.installed
            checked: settings.basic.length > 0
            onToggled: settings.basic = checked ? kcm.basicApps.map(app => app.id) : []
        }
        QQC2.Label {
            Layout.maximumWidth: 360
            text: "These apps have no skin of their own yet. The basic look does not change their layout."
            font: Kirigami.Theme.smallFont
            wrapMode: Text.Wrap
        }
        Repeater {
            model: kcm.basicApps
            QQC2.CheckBox {
                required property var modelData
                text: modelData.name
                enabled: kcm.installed && settings.basic.length > 0
                checked: settings.basic.includes(modelData.id)
                onToggled: settings.basic = kcm.basicApps.map(app => app.id).filter(id => id === modelData.id ? checked : settings.basic.includes(id))
            }
        }

        // ── About ────────────────────────────────────────────────────────────
        Item {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "About"
        }
        QQC2.Label {
            Kirigami.FormData.label: "Version:"
            text: kcm.version
        }
        QQC2.Label {
            Kirigami.FormData.label: "Author:"
            text: "Mirza AbdulMoeed"
        }
        Kirigami.UrlButton {
            Kirigami.FormData.label: "Source code:"
            text: "github.com/TheMirza009/material-reskin-for-kde"
            url: "https://" + text
        }
    }

    QQC2.ButtonGroup { id: modes }
    QQC2.ButtonGroup { id: sources }
    QQC2.ButtonGroup { id: fileColours }

    ColorDialog {
        id: picker
        selectedColor: settings.mainColour || "#3a608f"
        onAccepted: root.choose(selectedColor.toString())
    }
}
