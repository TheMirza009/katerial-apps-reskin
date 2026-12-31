// SPDX-License-Identifier: GPL-3.0-or-later
// The basic look, for KDE apps without a skin of their own: the same colours and rounder shapes on top of
// KDE's Breeze style. Sizes and positions stay Breeze's, so it never changes an app's layout: only KDE's
// message boxes and language windows are arranged as in the skin. Qt Quick apps get it too, because KDE paints their controls
// with this style.
#pragma once
#include "dialogs.h"
#include <QAbstractSpinBox>
#include <QDialog>
#include <QFontDatabase>
#include <QPainter>
#include <QProxyStyle>
#include <QStyleFactory>
#include <QStyleOption>

/// Gives variables back the values they had before the skin, which launch.sh kept as KATERIAL_OLD_<name>.
inline void restoreVariables(std::initializer_list<const char *> names) {
    for (const char *name : names) {
        const QByteArray old = qgetenv(QByteArray("KATERIAL_OLD_") + name);
        if (old.isEmpty()) qunsetenv(name);
        else qputenv(name, old);
    }
}

class BasicStyle : public QProxyStyle {
    Q_OBJECT
public:
    BasicStyle() : QProxyStyle(QStyleFactory::keys().contains("Breeze") ? "Breeze" : "Fusion") {
        theme(); // reads its variables before they go
        watchStart(this);
        QTimer::singleShot(0, this, [] { theme()->apply(); });

        // Programs that are opened from this app, such as from Konsole, must not get the look as well.
        restoreVariables({ "QT_PLUGIN_PATH", "QT_STYLE_OVERRIDE", "QT_QPA_PLATFORMTHEME" });
    }

    using QProxyStyle::polish;
    void polish(QWidget *widget) override {
        QProxyStyle::polish(widget);
        if (isMessage(widget) || widget->inherits("KMessageDialog")) widget->installEventFilter(this); // it is still empty now
        if (isLanguageWindow(widget)) {
            loadSymbols();
            orderButtons(widget);
            arrangeLanguages(widget);
            widget->installEventFilter(this); // a fallback language was added
        }
    }

    bool eventFilter(QObject *object, QEvent *event) override {
        if (event->type() == QEvent::LayoutRequest)
            if (auto *window = qobject_cast<QWidget *>(object); window && isLanguageWindow(window)) arrangeLanguages(window);
        auto *widget = event->type() == QEvent::Show ? qobject_cast<QWidget *>(object) : nullptr;
        if (widget && (isMessage(widget) || widget->inherits("KMessageDialog")) && !widget->property("katerialMessage").toBool()) {
            orderButtons(widget);
            arrangeMessage(widget, false);
            if (widget->property("katerialMessage").toBool()) {
                QPalette palette = widget->palette();
                palette.setColor(QPalette::Window, role("surface_container_high"));
                widget->setPalette(palette);
                fitMessage(widget);
            }
        }
        return QProxyStyle::eventFilter(object, event);
    }

    int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget, QStyleHintReturn *data) const override {
        if (hint == SH_DialogButtonLayout && widget && (isLanguageWindow(widget->window()) || isMessage(widget->window()) || widget->window()->inherits("KMessageDialog"))) return QDialogButtonBox::GnomeLayout;
        return QProxyStyle::styleHint(hint, option, widget, data);
    }

    void drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override {
        const Paint paint(painter, option);
        const QRectF rect(option->rect);
        switch (element) {
        case PE_PanelButtonCommand: {
            const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option);
            const bool flat = button && button->features.testFlag(QStyleOptionButton::Flat);
            QColor chosen = role("primary"); // the text button that the Enter key presses
            chosen.setAlphaF(button && isText(button, widget) && button->features.testFlag(QStyleOptionButton::DefaultButton) ? 0.12 : 0);
            const QColor fill = isMain(option, widget) ? role("primary") : flat ? chosen : role("surface_container_highest");
            return paint.shape(rect.adjusted(1, 1, -1, -1), pressed(option) ? pressedRadius : rect.height(), fill, role(isMain(option, widget) ? "on_primary" : button && isText(button, widget) ? "primary" : "on_surface"));
        }
        case PE_PanelButtonTool: {
            const bool chosen = option->state.testFlag(State_On);
            const QColor fill = chosen ? role("secondary_container") : option->state.testFlag(State_AutoRaise) ? Qt::transparent : role("surface_container_highest");
            return paint.shape(rect.adjusted(1, 1, -1, -1), pressed(option) ? pressedRadius : rect.height(), fill, role("on_surface"));
        }
        case PE_PanelLineEdit: {
            const auto *frame = qstyleoption_cast<const QStyleOptionFrame *>(option);
            if (frame && frame->lineWidth > 0) paintField(paint, option);
            return;
        }
        case PE_FrameLineEdit:
        case PE_FrameMenu:
        case PE_FrameTabWidget:
        case PE_FrameTabBarBase:
            return;
        case PE_FrameGroupBox:
            return paint->fillPath(roundedRect(rect, groupRadius), role("surface_container_high"));
        case PE_IndicatorCheckBox:
        case PE_IndicatorItemViewItemCheck:
            return paintCheck(paint, option);
        case PE_IndicatorRadioButton:
            return paintRadio(paint, option);
        case PE_PanelMenu:
            painter->setCompositionMode(QPainter::CompositionMode_Source);
            painter->fillRect(rect, widget && widget->testAttribute(Qt::WA_TranslucentBackground) ? QColor(Qt::transparent) : role("surface_container_high"));
            painter->setCompositionMode(QPainter::CompositionMode_SourceOver);
            return paint->fillPath(roundedRect(rect, menuRadius), role("surface_container_high"));
        case PE_IndicatorArrowDown: // on tool buttons with a menu
            return paint.arrow(rect, 0);
        case PE_PanelTipLabel:
            return paint->fillPath(roundedRect(rect, tipRadius), role("inverse_surface"));
        case PE_PanelItemViewRow: {
            QStyleOptionViewItem row(*qstyleoption_cast<const QStyleOptionViewItem *>(option));
            row.state &= ~State_Selected; // its cells are painted as selected
            return QProxyStyle::drawPrimitive(element, &row, painter, widget);
        }
        case PE_PanelItemViewItem:
            return paintItem(paint, option);
        case PE_FrameFocusRect:
            if (option->state.testFlag(State_KeyboardFocusChange)) paint->strokePath(roundedRect(rect.adjusted(1, 1, -1, -1), itemRadius), QPen(role("outline"), 1));
            return;
        default:
            QProxyStyle::drawPrimitive(element, option, painter, widget);
        }
    }

    void drawControl(ControlElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override {
        const Paint paint(painter, option);
        const QRectF rect(option->rect);
        switch (element) {
        case CE_PushButton:
            if (auto *button = qobject_cast<QPushButton *>(const_cast<QWidget *>(widget)); button && button->property("katerialSelect").toBool()) {
                paint->setRenderHint(QPainter::Antialiasing);
                return paintSelect(*painter, button);
            }
            break;
        case CE_PushButtonBevel: // Breeze would paint it itself
            if (const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option)) {
                QStyleOptionButton copy(*button);
                copy.features &= ~QStyleOptionButton::HasMenu; // the label has the arrow
                if (isText(button, widget)) return drawPrimitive(PE_PanelButtonCommand, &copy, painter, widget); // Qt leaves out flat ones
                return QCommonStyle::drawControl(element, &copy, painter, widget);
            }
            break;
        case CE_PushButtonLabel:
            if (const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option); button && (isMain(option, widget) || isText(button, widget))) {
                const QColor content = role(isMain(option, widget) ? "on_primary" : "primary");
                QStyleOptionButton copy(*button);
                copy.palette.setColor(QPalette::ButtonText, content);
                copy.palette.setColor(QPalette::WindowText, content); // Breeze has it on flat buttons
                if (!copy.icon.isNull()) copy.icon = inColour(copy.icon, copy.iconSize, painter->device()->devicePixelRatioF(), content);
                return QProxyStyle::drawControl(element, &copy, painter, widget);
            }
            break;
        case CE_MenuItem:
        case CE_MenuBarItem:
            if (const auto *item = qstyleoption_cast<const QStyleOptionMenuItem *>(option); item && item->state.testFlag(State_Selected)) {
                if (item->state.testFlag(State_Enabled) && item->menuItemType != QStyleOptionMenuItem::Separator)
                    paint.shape(element == CE_MenuItem ? rect.adjusted(3, 0, -3, 0) : rect.adjusted(1, 1, -1, -1), itemRadius, role("secondary_container"));
                QStyleOptionMenuItem copy(*item);
                copy.state &= ~(State_Selected | State_Sunken);
                return QProxyStyle::drawControl(element, &copy, painter, widget);
            }
            break;
        case CE_TabBarTabShape: {
            const bool selected = option->state.testFlag(State_Selected);
            return paint.shape(rect.adjusted(2, 2, -2, -2), itemRadius, selected ? role("secondary_container") : QColor(Qt::transparent), role("on_surface"));
        }
        case CE_ProgressBar: // Breeze would paint the parts itself
            if (const auto *bar = qstyleoption_cast<const QStyleOptionProgressBar *>(option); bar && isPlain(bar)) return QCommonStyle::drawControl(element, option, painter, widget);
            break;
        case CE_ProgressBarGroove:
            return paint.shape(QRectF(rect.left(), rect.center().y() - barHeight / 2, rect.width(), barHeight), barHeight, role("secondary_container"));
        case CE_ProgressBarContents:
            if (const auto *bar = qstyleoption_cast<const QStyleOptionProgressBar *>(option); bar && isPlain(bar)) {
                if (bar->progress > bar->minimum) paint.shape(QRectF(rect.left(), rect.center().y() - barHeight / 2, rect.width(), barHeight), barHeight, role("primary"));
                return;
            }
            break;
        default:
            break;
        }
        QProxyStyle::drawControl(element, option, painter, widget);
    }

    void drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget) const override {
        const Paint paint(painter, option);
        const QRectF rect(option->rect);
        const auto part = [&](SubControl name) { return QRectF(proxy()->subControlRect(control, option, name, widget)); };
        switch (control) {
        case CC_GroupBox: // Qt's own code uses drawPrimitive above, where Breeze would paint everything itself
            return QCommonStyle::drawComplexControl(control, option, painter, widget);
        case CC_ToolButton:
            if (const auto *button = qstyleoption_cast<const QStyleOptionToolButton *>(option); button && button->features.testFlag(QStyleOptionToolButton::HasMenu)
                && !button->features.testFlag(QStyleOptionToolButton::MenuButtonPopup)) {
                QStyleOptionToolButton copy(*button);
                copy.features &= ~QStyleOptionToolButton::HasMenu; // its arrow would be too large
                QCommonStyle::drawComplexControl(control, &copy, painter, widget);
                return paint.arrow(QRectF(rect.right() - 11, rect.bottom() - 9, 8, 8), 0, 0.8, false, 0.6);
            }
            return QCommonStyle::drawComplexControl(control, option, painter, widget);
        case CC_ComboBox: {
            const auto *combo = qstyleoption_cast<const QStyleOptionComboBox *>(option);
            if (!combo) break;
            if (combo->frame && combo->editable) paintField(paint, option);
            else if (combo->frame) paint.shape(rect.adjusted(1, 1, -1, -1), fieldRadius, role("surface_container_highest"), role("on_surface"));
            return paint.arrow(part(SC_ComboBoxArrow), 0);
        }
        case CC_SpinBox: {
            const auto *spin = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
            if (!spin) break;
            if (spin->frame) paintField(paint, option);
            if (spin->buttonSymbols == QAbstractSpinBox::NoButtons) return;
            for (const SubControl button : { SC_SpinBoxUp, SC_SpinBoxDown }) {
                const bool up = button == SC_SpinBoxUp;
                const bool works = spin->stepEnabled.testFlag(up ? QAbstractSpinBox::StepUpEnabled : QAbstractSpinBox::StepDownEnabled);
                paint.arrow(part(button), up ? 180 : 0, works ? 1 : 0.38, option->activeSubControls == button);
            }
            return;
        }
        case CC_Slider:
            if (const auto *slider = qstyleoption_cast<const QStyleOptionSlider *>(option)) {
                if (option->subControls.testFlag(SC_SliderTickmarks)) {
                    QStyleOptionSlider ticks(*slider);
                    ticks.subControls = SC_SliderTickmarks;
                    QProxyStyle::drawComplexControl(control, &ticks, painter, widget);
                }
                return paintSlider(paint, slider, part(SC_SliderGroove), part(SC_SliderHandle));
            }
            break;
        case CC_ScrollBar: {
            const auto *bar = qstyleoption_cast<const QStyleOptionSlider *>(option);
            if (!bar || bar->minimum == bar->maximum) return;
            const QRectF handle = part(SC_ScrollBarSlider);
            const bool active = option->state.testFlag(State_Sunken) || (option->state.testFlag(State_MouseOver) && option->activeSubControls == SC_ScrollBarSlider);
            const qreal width = option->state.testFlag(State_MouseOver) ? scrollWidth + 2 : scrollWidth;
            const QRectF thumb = bar->orientation == Qt::Vertical ? QRectF(handle.center().x() - width / 2, handle.top(), width, handle.height())
                                                                 : QRectF(handle.left(), handle.center().y() - width / 2, handle.width(), width);
            return paint.shape(thumb, width, role(active ? "outline" : "outline_variant"));
        }
        default:
            break;
        }
        QProxyStyle::drawComplexControl(control, option, painter, widget);
    }

private:
    static constexpr qreal pressedRadius = 8, fieldRadius = 12, itemRadius = 8, groupRadius = 12, menuRadius = 8, tipRadius = 6;
    static constexpr qreal barHeight = 4, scrollWidth = 6, trackWidth = 8, handleLength = 20, handleThickness = 4, handleSpace = 4;

    static bool loadSymbols() {
        static const int font = QFontDatabase::addApplicationFont(qEnvironmentVariable("KATERIAL_SHARED") + "/fonts/KaterialSymbols.ttf");
        return font >= 0;
    }

    static QColor role(const char *name) { return (*theme())(name); }
    static bool pressed(const QStyleOption *option) { return option->state.testFlag(State_Sunken); }
    static bool isPlain(const QStyleOptionProgressBar *bar) { return bar->state.testFlag(State_Horizontal) && bar->maximum > bar->minimum; }

    /// Filled with the main colour: the button that the Enter key presses, or one that is switched on.
    static bool isMain(const QStyleOption *option, const QWidget *widget) {
        const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option);
        if (!button || !button->state.testFlag(State_Enabled)) return false;
        if (widget && isArranged(widget->window())) return widget->property("katerialMain").toBool(); // not the one with the focus
        return button->state.testFlag(State_On) || (button->features.testFlag(QStyleOptionButton::DefaultButton) && !button->features.testFlag(QStyleOptionButton::Flat));
    }

    /// A dialog that is arranged as in the skin.
    static bool isArranged(const QWidget *window) { return isLanguageWindow(window) || window->property("katerialMessage").toBool(); }

    /// Puts the button that confirms at the edge, as Material 3 wants, instead of KDE's order. See styleHint.
    static void orderButtons(QWidget *window) {
        QEvent changed(QEvent::StyleChange); // the buttons only ask for their order then
        for (auto *actions : window->findChildren<QDialogButtonBox *>()) QCoreApplication::sendEvent(actions, &changed);
    }

    /// A text button of a dialog that is arranged as in the skin.
    static bool isText(const QStyleOptionButton *button, const QWidget *widget) {
        return button->features.testFlag(QStyleOptionButton::Flat) && button->state.testFlag(State_Enabled) && widget && isArranged(widget->window());
    }

    static QIcon inColour(const QIcon &icon, const QSize &size, qreal scale, const QColor &colour) {
        QPixmap picture = icon.pixmap(size, scale);
        QPainter painter(&picture);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(picture.rect(), colour);
        return picture;
    }

    /// Paints for one element, and leaves the painter as it was.
    class Paint {
    public:
        Paint(QPainter *painter, const QStyleOption *option) : painter(painter), option(option) {
            painter->save();
        }
        ~Paint() { painter->restore(); }

        // Smooth edges only for what is painted here: Breeze chooses for itself.
        QPainter *operator->() const {
            painter->setRenderHint(QPainter::Antialiasing);
            return painter;
        }

        /// With an "on" colour it also shows that the mouse is over it, or presses it.
        void shape(const QRectF &rect, qreal radius, QColor fill, const QColor &on = {}) const {
            const QPainterPath path = roundedRect(rect, radius);
            if (!option->state.testFlag(State_Enabled)) fill.setAlphaF(fill.alphaF() * 0.4f);
            (*this)->fillPath(path, fill);
            if (!on.isValid() || !option->state.testFlag(State_Enabled)) return;
            const float strength = option->state.testFlag(State_Sunken) ? 0.14f : option->state.testFlag(State_MouseOver) ? 0.08f : 0;
            (*this)->fillPath(path, QColor::fromRgbF(on.redF(), on.greenF(), on.blueF(), strength));
        }

        void arrow(const QRectF &rect, qreal turn, qreal opacity = 1, bool active = false, qreal size = 1) const {
            painter->save();
            painter->setOpacity(option->state.testFlag(State_Enabled) ? opacity : 0.38);
            painter->translate(rect.center());
            painter->rotate(turn);
            painter->scale(size, size);
            painter->setPen(QPen(role(active ? "primary" : "on_surface_variant"), 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            (*this)->drawPolyline(QPolygonF({ { -4, -2 }, { 0, 2 }, { 4, -2 } }));
            painter->restore();
        }

    private:
        QPainter *const painter;
        const QStyleOption *const option;
    };

    static void paintField(const Paint &paint, const QStyleOption *option) {
        const QRectF rect = QRectF(option->rect).adjusted(1, 1, -1, -1);
        paint.shape(rect, fieldRadius, role("surface_container_highest"));
        if (option->state.testFlag(State_HasFocus) && option->state.testFlag(State_Enabled))
            paint->strokePath(roundedRect(rect, fieldRadius), QPen(role("primary"), 2));
    }

    static QRectF squareIn(const QRectF &rect, qreal size) { return QRectF(rect.center() - QPointF(size, size) / 2, QSizeF(size, size)); }

    static void paintCheck(const Paint &paint, const QStyleOption *option) {
        const QRectF box = squareIn(option->rect, qMin(option->rect.width(), option->rect.height()) - 4);
        const bool partly = option->state.testFlag(State_NoChange), on = partly || option->state.testFlag(State_On);
        if (!option->state.testFlag(State_Enabled)) paint->setOpacity(0.4);
        const QPainterPath shape = roundedRect(box, 3);
        if (on) paint->fillPath(shape, role("primary"));
        paint->strokePath(shape, QPen(role(on || option->state.testFlag(State_MouseOver) ? "primary" : "on_surface_variant"), 2));
        if (!on) return;
        const auto at = [&box](qreal x, qreal y) { return QPointF(box.left() + x * box.width(), box.top() + y * box.height()); };
        paint->setPen(QPen(role("on_primary"), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        paint->drawPolyline(partly ? QPolygonF({ at(0.2, 0.5), at(0.8, 0.5) }) : QPolygonF({ at(0.18, 0.52), at(0.42, 0.76), at(0.84, 0.28) }));
    }

    static void paintRadio(const Paint &paint, const QStyleOption *option) {
        const QRectF circle = squareIn(option->rect, qMin(option->rect.width(), option->rect.height()) - 4);
        const bool on = option->state.testFlag(State_On);
        if (!option->state.testFlag(State_Enabled)) paint->setOpacity(0.4);
        paint->setPen(QPen(role(on || option->state.testFlag(State_MouseOver) ? "primary" : "on_surface_variant"), 2));
        paint->drawEllipse(circle);
        if (!on) return;
        paint->setPen(Qt::NoPen);
        paint->setBrush(role("primary"));
        paint->drawEllipse(squareIn(circle, circle.width() / 2));
    }

    // A row can be painted in several parts, one per column: only its ends are round.
    static void paintItem(const Paint &paint, const QStyleOption *option) {
        const auto *item = qstyleoption_cast<const QStyleOptionViewItem *>(option);
        if (!item) return;
        if (item->backgroundBrush.style() != Qt::NoBrush) paint->fillRect(item->rect, item->backgroundBrush);
        const bool selected = item->state.testFlag(State_Selected);
        if (!selected && !item->state.testFlag(State_MouseOver)) return;
        const bool rightToLeft = item->direction == Qt::RightToLeft;
        const bool starts = item->viewItemPosition != QStyleOptionViewItem::Middle && item->viewItemPosition != (rightToLeft ? QStyleOptionViewItem::Beginning : QStyleOptionViewItem::End);
        const bool ends = item->viewItemPosition != QStyleOptionViewItem::Middle && item->viewItemPosition != (rightToLeft ? QStyleOptionViewItem::End : QStyleOptionViewItem::Beginning);
        const qreal left = starts ? itemRadius : 0, right = ends ? itemRadius : 0;
        const QPainterPath shape = roundedRect(item->rect, left, right, right, left);
        if (selected) paint->fillPath(shape, role("secondary_container"));
        QColor hover = role("on_surface");
        hover.setAlphaF(0.08f);
        if (item->state.testFlag(State_MouseOver)) paint->fillPath(shape, hover);
    }

    // The track stops short of a thin handle, as in the skin.
    static void paintSlider(const Paint &paint, const QStyleOptionSlider *slider, QRectF groove, QRectF handle) {
        if (!slider->state.testFlag(State_Enabled)) paint->setOpacity(0.4);
        if (slider->orientation == Qt::Vertical) { // paint it lying down, with its start on the left
            paint->translate(groove.left(), groove.bottom());
            paint->rotate(-90);
            handle = QRectF(groove.bottom() - handle.bottom(), handle.left() - groove.left(), handle.height(), handle.width());
            groove = QRectF(0, 0, groove.height(), groove.width());
        }
        const bool startsLeft = slider->orientation == Qt::Horizontal ? !slider->upsideDown : slider->upsideDown;
        const qreal x = handle.center().x(), middle = groove.center().y(), gap = handleThickness / 2 + handleSpace;
        const auto track = [&](qreal from, qreal to, bool filled) {
            if (to > from) paint->fillPath(roundedRect(QRectF(from, middle - trackWidth / 2, to - from, trackWidth), trackWidth), role(filled ? "primary" : "secondary_container"));
        };
        track(groove.left(), x - gap, startsLeft);
        track(x + gap, groove.right(), !startsLeft);
        const qreal thickness = slider->state.testFlag(State_Sunken) ? handleThickness / 2 : handleThickness;
        paint->fillPath(roundedRect(QRectF(x - thickness / 2, middle - handleLength / 2, thickness, handleLength), thickness), role("primary"));
    }
};
