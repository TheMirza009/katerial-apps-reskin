// SPDX-License-Identifier: GPL-3.0-or-later
// Haruna draws its seek bar and volume itself, inside a slider. This keeps their parts, which
// also handle the mouse, and gives them the look of the shared slider. The shared one is not used here:
// it takes every mouse button, but Haruna needs the right and middle ones for its chapters and resets.
import QtQuick
import org.kde.desktop as Desktop
import Katerial.Theme

Desktop.Slider {
    id: root

    implicitHeight: 36
    opacity: enabled ? 1 : 0.4

    // THE SLIDERS IN THE SETTINGS
    handle: Item {}
    background: SliderTrack {
        slider: root
        implicitWidth: 200
        implicitHeight: 33
        scale: root.mirrored ? -1 : 1

        MouseArea { // steps with the wheel, as KDE's own track does
            property int turned: 0
            anchors.fill: parent
            acceptedButtons: Qt.NoButton
            onWheel: wheel => {
                const before = root.value;
                turned += (wheel.angleDelta.y || -wheel.angleDelta.x) * (wheel.inverted ? -1 : 1);
                for (; turned >= 120; turned -= 120) root.increase();
                for (; turned <= -120; turned += 120) root.decrease();
                if (root.value !== before) root.moved();
            }
        }
    }

    Component.onCompleted: {
        if ("seekStarted" in root) styleSeekBar();
        else if ("m_mpv" in root && "label" in root) styleVolume();
    }

    // SEEK BAR
    function styleSeekBar() {
        const bar = background;
        bar.color = "transparent";
        for (const part of bar.children) {
            if (!(part instanceof Rectangle)) continue;
            if ("margin" in part) styleBubble(part);
            else if (!("startPosition" in part)) part.color = "transparent"; // the played part, drawn by our track
        }
        track.createObject(bar);
        bar.childrenChanged.connect(() => Qt.callLater(styleRanges));
        root.childrenChanged.connect(() => Qt.callLater(styleChapters));
        styleRanges();
        styleChapters();
    }
    function styleRanges() { // what has been loaded
        for (const range of background.children)
            if (range.objectName === "seekableRangeDelegate") range.color = Qt.binding(() => Qt.alpha(Theme.color.outline, 0.6));
    }
    function styleChapters() {
        for (const mark of children) {
            if (!("startTime" in mark) || mark.height === 6) continue;
            mark.height = 6;
            mark.y = Qt.binding(() => (root.height - 6) / 2);
            mark.radius = 1;
            mark.color = Qt.binding(() => mark.startTime < root.value ? Theme.color.on_primary : Theme.color.on_secondary_container);
        }
    }
    function styleBubble(bubble) { // the time and picture above the mouse
        bubble.color = Qt.binding(() => Theme.color.surface_container_high);
        bubble.border.width = 0;
        bubble.radius = 12;
        bubble.margin = 8;
        const time = Array.from(bubble.children[0].children).find(child => child instanceof Text);
        if (time) time.color = Qt.binding(() => Theme.color.on_surface);
    }

    // The bar is mirrored as a whole, and this with it.
    readonly property Component track: SliderTrack {
        slider: root
        anchors.fill: parent
        z: -1
        thickness: 14
    }

    // VOLUME
    function styleVolume() {
        const bar = background, fill = bar.children[0];
        bar.radius = 10;
        bar.color = Qt.binding(() => Theme.color.surface_container_highest);
        fill.radius = 10;
        fill.color = Qt.binding(() => Theme.color.secondary_container);
        fill.width = Qt.binding(() => root.position > 0 ? Math.max(20, root.position * bar.width) : 0); // round, also when it is short
        label.layer.enabled = false;
        label.color = Qt.binding(() => Theme.color.on_surface);
    }
}
