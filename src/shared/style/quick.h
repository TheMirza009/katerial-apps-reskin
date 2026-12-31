// SPDX-License-Identifier: GPL-3.0-or-later
// Gives the Qt Quick controls in shared/controls the wallpaper colours:
//   import Katerial.Theme  →  Theme.color.primary
#pragma once
#include "theme.h"
#include <Kirigami/Platform/Units>
#include <QQmlEngine>
#include <QQmlPropertyMap>

class QuickTheme : public QObject {
    Q_OBJECT
    Q_PROPERTY(QQmlPropertyMap *color READ color CONSTANT)
    Q_PROPERTY(qreal titleSize READ titleSize CONSTANT)
    Q_PROPERTY(qreal animationFactor READ animationFactor CONSTANT)
public:
    QuickTheme() {
        connect(theme(), &Theme::changed, this, &QuickTheme::update);
        update();
    }

    QQmlPropertyMap *color() { return colors; }
    /// The titles above cards, in points: 16px, and more when the user has a font larger than 11.
    static qreal titleSize() { return 12 * qMax(1.0, QFontInfo(QApplication::font()).pointSizeF() / 11); }
    static qreal animationFactor() { return ::animationFactor(); }

    // One object per engine: an app may run several. KDE's own components (messages,
    // dialogs) take corners and padding from Kirigami's units, so those are set here too.
    static void registerType() {
        qmlRegisterSingletonType<QuickTheme>("Katerial.Theme", 1, 0, "Theme", [](QQmlEngine *engine, QJSEngine *) -> QObject * {
            if (auto *units = engine->singletonInstance<Kirigami::Platform::Units *>("org.kde.kirigami.platform", "Units")) {
                units->setcornerRadius(dialogRadius);
                units->setLargeSpacing(largeSpacing);
                // Kirigami works it out again when the font changes.
                connect(units, &Kirigami::Platform::Units::largeSpacingChanged, units, [units] { units->setLargeSpacing(largeSpacing); });
            }
            return new QuickTheme;
        });
    }

    static constexpr qreal dialogRadius = 17;
    static constexpr int largeSpacing = 12; // KDE uses 8

private:
    void update() {
        for (auto it = theme()->roles().begin(); it != theme()->roles().end(); ++it) colors->insert(it.key(), it.value());
    }

    QQmlPropertyMap *colors = QQmlPropertyMap::create(this); // tells QML about each colour that changes
};
