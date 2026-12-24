// SPDX-License-Identifier: GPL-3.0-or-later
// Curves from the ii shell's Appearance.animationCurves. Same values as style/motion.h.
pragma Singleton
import QtQuick
import Katerial.Theme

QtObject {
    readonly property list<real> spatial: [0.42, 1.67, 0.21, 0.90, 1, 1] // overshoots: shape and position
    readonly property int spatialDuration: 350 * Theme.animationFactor
    readonly property int effectsDuration: 200 * Theme.animationFactor // colour and hover
    readonly property list<real> enter: [0.05, 0.70, 0.10, 1.00, 1, 1]
    readonly property int enterDuration: 400 * Theme.animationFactor
}
