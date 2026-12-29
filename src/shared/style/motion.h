// SPDX-License-Identifier: GPL-3.0-or-later
// Motion, shape and drawing helpers for widgets.
// Curves and sizes follow the ii shell (Appearance.qml, SelectionGroupButton.qml).
#pragma once
#include "theme.h"
#include <QEasingCurve>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QVariantAnimation>
#include <QWidget>
#include <cmath>

// ── Control Panel ────────────────────────────────────────────────────────────

// Motion, from the shell's Appearance.animationCurves
struct Motion { int duration; QList<qreal> curve; };
inline const Motion spatial { 350, { 0.42, 1.67, 0.21, 0.90, 1, 1 } }; // overshoots: shape and position
inline const Motion effects { 200, { 0.34, 0.80, 0.34, 1.00, 1, 1 } }; // colour, hover, tab corners
inline const Motion enter   { 400, { 0.05, 0.70, 0.10, 1.00, 1, 1 } }; // pages and new rows
inline const Motion ripple  { 1200, { 0, 0, 0, 1, 1, 1 } };

// Shape
inline constexpr qreal innerRadius = 6;   // touching corners inside a group
inline constexpr qreal cardRadius  = 23;  // outer corners of a group of cards
inline constexpr int   cardGap     = 4;
inline constexpr int   groupPadding = 4;  // around the tab chips
inline constexpr int   buttonSize  = 40;
inline constexpr int   tabExtra    = 50;  // tab padding and margin in theme.qss.in
inline constexpr int   pageShift   = 30;  // Material "shared axis" distance

// Slider, from StyledSlider.qml
inline constexpr qreal trackHeight = 18, trackRadius = 6, handleHeight = 33, handleGap = 4;
inline constexpr int   sliderInset = 6;   // half the handle width in theme.qss.in

// ── Animation ────────────────────────────────────────────────────────────────

inline int lasting(const Motion &motion) { return qRound(motion.duration * animationFactor()); }

inline QEasingCurve easing(const Motion &motion) {
    QEasingCurve curve(QEasingCurve::BezierSpline);
    const auto &c = motion.curve;
    curve.addCubicBezierSegment({ c[0], c[1] }, { c[2], c[3] }, { c[4], c[5] });
    return curve;
}

/// Animated values belonging to one widget. Paint code asks for a value by key and
/// states where it should be; changes glide there and repaint the widget.
class Animator : public QObject {
public:
    explicit Animator(QWidget *widget) : QObject(widget), widget(widget) {}

    static Animator *of(QWidget *widget) {
        auto *found = dynamic_cast<Animator *>(widget->findChild<QObject *>("katerialAnimator", Qt::FindDirectChildrenOnly));
        if (found) return found;
        auto *created = new Animator(widget);
        created->setObjectName("katerialAnimator");
        return created;
    }

    qreal to(const QString &key, qreal target, const Motion &motion) {
        QVariantAnimation *&animation = values[key];
        if (!animation) { // first use: start in place
            animation = new QVariantAnimation(this);
            animation->setStartValue(target);
            animation->setEndValue(target);
            connect(animation, &QVariantAnimation::valueChanged, widget, qOverload<>(&QWidget::update));
            return target;
        }
        if (animation->endValue().toReal() != target) {
            const qreal now = value(animation);
            animation->stop();
            animation->setStartValue(now);
            animation->setEndValue(target);
            animation->setDuration(lasting(motion));
            animation->setEasingCurve(easing(motion));
            animation->start();
        }
        return value(animation);
    }

    // Moves without animating, for values under the user's finger.
    qreal snap(const QString &key, qreal target) {
        to(key, target, effects);
        QVariantAnimation *animation = values[key];
        animation->stop();
        animation->setStartValue(target);
        animation->setEndValue(target);
        return target;
    }

    void press(QPointF position, int index) {
        pressPosition = position;
        pressIndex = index;
        pressed = true;
        snap("ripple", 0);
        snap("rippleFade", 1);
        to("ripple", 1, ripple);
        widget->update();
    }

    void release() {
        if (!pressed) return;
        pressed = false;
        to("rippleFade", 0, { 600, ripple.curve });
        widget->update();
    }

    /// Paints the hover/press layer and the ripple inside shape.
    void paintState(QPainter &painter, const QPainterPath &shape, QColor color, bool hovered, int index = 0) {
        const qreal hover = to(QString("hover%1").arg(index), hovered ? 0.08 : 0, effects);
        color.setAlphaF(qBound(0.0, hover, 1.0));
        painter.fillPath(shape, color);
        if (index != pressIndex || !values.contains("ripple")) return;
        const qreal strength = 0.14 * value(values["rippleFade"]);
        if (strength <= 0) return;
        const QRectF bounds = shape.boundingRect();
        const qreal radius = qMax(1.0, std::hypot(bounds.width(), bounds.height()) * value(values["ripple"]));
        QRadialGradient gradient(pressPosition, radius);
        color.setAlphaF(strength);
        gradient.setColorAt(0, color);
        gradient.setColorAt(0.8, color);
        color.setAlphaF(0);
        gradient.setColorAt(1, color);
        painter.fillPath(shape, gradient);
    }

    bool pressed = false;
    int pressIndex = -1;
    QPointF pointer { -1, -1 };
    bool keyboardFocus = false;

private:
    static qreal value(const QVariantAnimation *animation) {
        return animation->state() == QAbstractAnimation::Running ? animation->currentValue().toReal()
                                                                 : animation->endValue().toReal();
    }
    QWidget *widget;
    QHash<QString, QVariantAnimation *> values;
    QPointF pressPosition;
};

// ── Drawing helpers ──────────────────────────────────────────────────────────

inline QPainterPath roundedRect(const QRectF &rect, qreal topLeft, qreal topRight, qreal bottomRight, qreal bottomLeft) {
    const qreal limit = qMin(rect.width(), rect.height()) / 2;
    const auto fit = [limit](qreal radius) { return qBound(0.0, radius, limit); };
    const qreal tl = fit(topLeft), tr = fit(topRight), br = fit(bottomRight), bl = fit(bottomLeft);
    QPainterPath path;
    path.moveTo(rect.left() + tl, rect.top());
    path.lineTo(rect.right() - tr, rect.top());
    path.arcTo(rect.right() - 2 * tr, rect.top(), 2 * tr, 2 * tr, 90, -90);
    path.lineTo(rect.right(), rect.bottom() - br);
    path.arcTo(rect.right() - 2 * br, rect.bottom() - 2 * br, 2 * br, 2 * br, 0, -90);
    path.lineTo(rect.left() + bl, rect.bottom());
    path.arcTo(rect.left(), rect.bottom() - 2 * bl, 2 * bl, 2 * bl, 270, -90);
    path.lineTo(rect.left(), rect.top() + tl);
    path.arcTo(rect.left(), rect.top(), 2 * tl, 2 * tl, 180, -90);
    path.closeSubpath();
    return path;
}

inline QPainterPath roundedRect(const QRectF &rect, qreal radius) {
    return roundedRect(rect, radius, radius, radius, radius);
}

/// Where a part of a widget goes in right-to-left languages, such as Arabic. Alignments are turned round by Qt.
inline QRectF mirrored(const QWidget *widget, const QRectF &part) {
    return widget->isRightToLeft() ? QRectF(widget->width() - part.right(), part.top(), part.width(), part.height()) : part;
}

// For widgets without text: everything painted after this is mirrored.
inline void mirrorAll(const QWidget *widget, QPainter &painter) {
    if (!widget->isRightToLeft()) return;
    painter.translate(widget->width(), 0);
    painter.scale(-1, 1);
}

/// Draws a Material Symbol by name; fill runs from 0 (outline) to 1 (solid).
inline void drawSymbol(QPainter &painter, const QRectF &rect, const QString &name, int size, const QColor &color, qreal fill = 0) {
    QFont font("Katerial Symbols");
    font.setPixelSize(size);
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setVariableAxis(QFont::Tag("FILL"), float(qBound(0.0, fill, 1.0)));
    painter.setFont(font);
    painter.setPen(color);
    painter.drawText(rect, Qt::AlignCenter | Qt::TextDontClip, name);
}

inline void drawFocus(QPainter &painter, const QPainterPath &shape) {
    painter.strokePath(shape, QPen((*theme())("secondary"), 2));
}

// ── Fades ────────────────────────────────────────────────────────────────────

/// Covers a widget with a picture, or its card colour, and fades away.
class Veil : public QWidget {
public:
    Veil(QWidget *parent, const QPixmap &picture, const Motion &motion, qreal hold) : QWidget(parent), picture(picture) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setGeometry(parent->rect());
        setObjectName("katerialVeil"); // the style keeps it the size of its parent
        auto *animation = new QVariantAnimation(this);
        animation->setStartValue(0.0);
        animation->setEndValue(1.0);
        animation->setDuration(lasting(motion));
        connect(animation, &QVariantAnimation::valueChanged, this, [this, hold](const QVariant &value) {
            opacity = qBound(0.0, (1 - value.toReal()) / (1 - hold), 1.0);
            update();
        });
        connect(animation, &QVariantAnimation::finished, this, &QObject::deleteLater);
        show();
        raise();
        animation->start();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setOpacity(opacity);
        if (picture.isNull()) painter.fillPath(roundedRect(rect(), innerRadius), (*theme())("surface_container_low"));
        else painter.drawPixmap(0, 0, picture);
    }

private:
    QPixmap picture;
    qreal opacity = 1;
};

inline void crossfade(QWidget *window, const QPixmap &before) {
    new Veil(window, before, enter, 0);
}

// ── Page change ──────────────────────────────────────────────────────────────

/// Covers the pages for a moment while the old one slides out and the new one slides in.
class PageTransition : public QWidget {
public:
    /// surface is the colour behind the pages.
    PageTransition(QWidget *stack, QWidget *from, QWidget *to, int direction, const QColor &surface)
        : QWidget(stack), surface(surface), before(picture(from)), next(to), direction(direction) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setGeometry(stack->rect());
        auto *animation = new QVariantAnimation(this);
        animation->setStartValue(0.0);
        animation->setEndValue(1.0);
        animation->setDuration(lasting(enter));
        animation->setEasingCurve(easing(enter));
        connect(animation, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
            progress = value.toReal();
            if (next) after = picture(next);
            update();
        });
        connect(animation, &QVariantAnimation::finished, this, &QObject::deleteLater);
        show();
        raise();
        animation->start();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), surface);
        painter.setOpacity(qBound(0.0, 1 - progress / 0.35, 1.0));
        painter.drawPixmap(QPointF(-direction * pageShift * progress, 0), before);
        painter.setOpacity(qBound(0.0, (progress - 0.35) / 0.65, 1.0));
        painter.drawPixmap(QPointF(direction * pageShift * (1 - progress), 0), after);
    }

private:
    QPixmap picture(QWidget *page) const { // grab() would fill it with the colour of the app's main window
        const qreal scale = page->devicePixelRatioF();
        QPixmap picture((QSizeF(page->size()) * scale).toSize());
        picture.setDevicePixelRatio(scale);
        picture.fill(surface);
        page->render(&picture, {}, {}, QWidget::DrawChildren);
        return picture;
    }

    const QColor surface;
    QPixmap before;
    QPointer<QWidget> next; // drawn live: its layout settles during the first frames
    QPixmap after;
    int direction;
    qreal progress = 0;
};
