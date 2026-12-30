// SPDX-License-Identifier: GPL-3.0-or-later
// KDE's message boxes and its window for the language of an app as Material dialogs, for the skin and the basic look.
#pragma once
#include "motion.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QVBoxLayout>

// A field with its name on the outline
static constexpr int fieldTop = 8; // half the label's line, which rests on the outline
static constexpr int fieldRadius = 16, fieldFocusRadius = 4, fieldTextStart = 16, fieldLabelGap = 4;
static constexpr int fieldLabelSize = 12, fieldTextSize = 16;
static constexpr int selectHeight = 56; // with the half of its name above the box

/// The name of a tab or button as people see it: "&" marks its shortcut key, "&&" is a real one.
inline QString withoutShortcut(QString name) {
    static const QRegularExpression mark("&(.?)");
    return name.replace(mark, "\\1");
}

inline QString withoutColon(const QString &text) {
    return text.endsWith(':') ? text.chopped(1) : text;
}

// ── Message boxes ────────────────────────────────────────────────────────────

/// The symbol for one of KDE's message boxes, which have their kind as a name, such as "warningTwoActions". Empty for
/// other widgets.
inline QString messageSymbol(const QWidget *widget) {
    if (widget->metaObject() != &QDialog::staticMetaObject) return {};
    const QString kind = widget->objectName();
    return kind == "error" ? "error" : kind.startsWith("warning") ? "warning" : kind == "information" ? "info" : kind.startsWith("question") ? "help" : "";
}

/// An icon and a headline above the text. Only the last button, which confirms, is filled. Without a symbol the icon that KDE
/// chose is coloured. The basic look has no stylesheet for the text and the buttons, so they get their fonts here.
inline void arrangeMessage(QWidget *dialog, const QString &symbol, bool hasSheet) {
    auto *actions = dialog->findChild<QDialogButtonBox *>();
    QWidget *content = dialog->layout() ? dialog->layout()->itemAt(0)->widget() : nullptr;
    auto *column = content ? qobject_cast<QVBoxLayout *>(content->layout()) : nullptr;
    if (!actions || !column || dialog->property("katerialMessage").toBool()) return;
    dialog->setProperty("katerialMessage", true);
    static constexpr int padding = 20; // Material 3 has 20 and 16 for a mouse, in Compose's AlertDialog
    dialog->layout()->setContentsMargins(padding, padding, padding, padding);
    dialog->layout()->setSpacing(16);
    column->setSpacing(16);
    auto *top = new QVBoxLayout; // the icon and the headline are closer together
    top->setSpacing(4);
    column->insertLayout(0, top);

    const QList<QLabel *> labels = content->findChildren<QLabel *>();
    if (!dialog->windowTitle().isEmpty()) {
        auto *headline = new QLabel(dialog->windowTitle(), content);
        headline->setObjectName("katerialHeadline");
        headline->setWordWrap(true);
        headline->setAlignment(Qt::AlignCenter);
        if (!hasSheet) {
            QFont font = headline->font();
            font.setPixelSize(24);
            headline->setFont(font);
        }
        top->insertWidget(0, headline);
    }
    for (QLabel *label : labels) {
        if (label->pixmap().isNull()) {
            label->setMinimumWidth(440); // a dialog of 480. Material 3 allows 280 to 560
            if (!hasSheet) { // body medium
                QFont font = label->font();
                font.setPixelSize(14);
                label->setFont(font);
                QPalette palette = label->palette();
                palette.setColor(QPalette::WindowText, (*theme())("on_surface_variant"));
                label->setPalette(palette);
            }
            continue;
        }
        const qreal scale = dialog->devicePixelRatioF();
        static constexpr int size = 40; // a thin symbol looks too small above the headline
        QPixmap icon = label->pixmap().scaled(QSize(size, size) * scale, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        icon.setDevicePixelRatio(scale);
        if (!symbol.isEmpty()) icon.fill(Qt::transparent);
        QPainter painter(&icon);
        if (!symbol.isEmpty()) {
            const int symbolSize = symbol == "warning" ? size : size * 11 / 10; // the font has circles smaller than the triangle
            drawSymbol(painter, QRectF(0, 0, size, size), symbol, symbolSize, (*theme())(symbol == "error" ? "error" : "secondary"));
        } else {
            painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
            painter.fillRect(QRect(0, 0, size, size), (*theme())("secondary"));
        }
        painter.end();
        label->setPixmap(icon);
        label->setMinimumSize(0, 0);
        top->insertWidget(0, label, 0, Qt::AlignHCenter);
    }

    actions->layout()->setSpacing(8);
    QPushButton *last = nullptr;
    for (int i = 0; i < actions->layout()->count(); ++i) {
        auto *button = qobject_cast<QPushButton *>(actions->layout()->itemAt(i)->widget());
        if (!button) continue;
        button->setIcon({});
        button->setFlat(true);
        last = button;
        button->ensurePolished();
        QFont font = button->font(); // label large, in a small button of Material 3 Expressive
        if (!hasSheet) {
            font.setPixelSize(14);
            font.setWeight(QFont::Medium);
            button->setFont(font);
        }
        const int edge = hasSheet ? 0 : 2; // the basic look paints it 1px inside
        button->setFixedSize(qMax(58, QFontMetrics(font).horizontalAdvance(withoutShortcut(button->text())) + 2 * 16) + edge, qMax(40, QFontMetrics(font).height() + 16) + edge);
    }
    if (last) last->setFlat(false), last->setProperty("katerialMain", true);
}

/// Makes a dialog as large as its new contents. KDE fixed its size for the old ones.
inline void fitMessage(QWidget *dialog) {
    dialog->setMinimumSize(0, 0);
    dialog->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    dialog->adjustSize();
}

// ── Language ─────────────────────────────────────────────────────────────────

inline bool isLanguageWindow(const QWidget *widget) { return widget->inherits("KDEPrivate::KSwitchLanguageDialog"); }

/// An app's window for its language: every language is a Material 3 select, a field with its name on the outline. KDE has a
/// name beside a button, and makes them again for every fallback language.
inline void arrangeLanguages(QWidget *window) {
    if (!window->layout()) return;
    window->layout()->setContentsMargins(24, 24, 24, 24);
    window->layout()->setSpacing(16);
    for (auto *actions : window->findChildren<QDialogButtonBox *>())
        if (QPushButton *ok = actions->button(QDialogButtonBox::Ok)) ok->setProperty("katerialMain", true);
    for (auto *grid : window->findChildren<QGridLayout *>()) {
        grid->setSpacing(8);
        if (auto *row = qobject_cast<QBoxLayout *>(grid->parent())) row->setStretch(row->indexOf(static_cast<QLayoutItem *>(grid)), 1); // instead of the empty space beside it
        for (int i = 0; i < grid->count(); ++i) {
            QWidget *language = grid->itemAt(i)->widget();
            auto *button = language && language->inherits("KLanguageButton") ? language->findChild<QPushButton *>() : nullptr;
            if (!button || button->property("katerialSelect").toBool()) continue;
            int row, column, rows, columns;
            grid->getItemPosition(i, &row, &column, &rows, &columns);
            const auto beside = [grid, row](int column) { const QLayoutItem *item = column < 0 ? nullptr : grid->itemAtPosition(row, column); return item ? item->widget() : nullptr; };
            auto *name = qobject_cast<QLabel *>(beside(column - 1));
            if (!name) continue;
            button->setProperty("katerialSelect", true);
            button->setAccessibleName(withoutShortcut(withoutColon(name->text())));
            button->setMinimumHeight(selectHeight);
            name->hide();
            for (int other = 0; other < grid->columnCount(); ++other) grid->setColumnStretch(other, other == column); // as wide as the window
            grid->setAlignment(language, {});
            for (QWidget *wide : { language, static_cast<QWidget *>(button) }) wide->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            if (auto *remove = qobject_cast<QPushButton *>(beside(column + columns))) { // beside the box, which starts below the name
                remove->setFlat(true);
                remove->setFixedHeight(selectHeight - fieldTop);
                grid->setAlignment(remove, Qt::AlignBottom);
            }
        }
    }
    for (auto *add : window->findChildren<QPushButton *>(Qt::FindDirectChildrenOnly)) // less important than Cancel and OK: a text button
        if (add->icon().isNull() && !add->isFlat()) add->setFlat(true), add->setIcon(QIcon::fromTheme("list-add"));
}

/// A select, drawn as paintField. A button always has a value, so its name always rests on the outline.
inline void paintSelect(QPainter &painter, QPushButton *button) {
    Animator *animator = Animator::of(button);
    const bool active = button->hasFocus() || button->isDown();
    const qreal focus = animator->to("focus", active ? 1 : 0, effects), radius = animator->to("radius", active ? fieldFocusRadius : fieldRadius, spatial);
    const qreal width = 1 + focus;
    const QString name = button->accessibleName();
    const QRectF box = QRectF(button->rect()).adjusted(0, fieldTop, 0, 0);
    QFont font = button->font();
    painter.setRenderHint(QPainter::Antialiasing);
    font.setPixelSize(fieldLabelSize);
    painter.save();
    painter.setClipRegion(QRegion(button->rect()) - mirrored(button, QRectF(fieldTextStart - fieldLabelGap, 0, qRound(QFontMetricsF(font).horizontalAdvance(name)) + 2 * fieldLabelGap, 2 * fieldTop)).toRect());
    painter.strokePath(roundedRect(box.adjusted(width / 2, width / 2, -width / 2, -width / 2), radius),
                       QPen(mix((*theme())(button->underMouse() ? "on_surface" : "outline"), (*theme())("primary"), focus), width));
    painter.restore();
    painter.setFont(font);
    painter.setPen(mix((*theme())("on_surface_variant"), (*theme())("primary"), focus));
    painter.drawText(mirrored(button, QRectF(fieldTextStart, fieldTop - 12, box.width(), 24)), Qt::AlignLeft | Qt::AlignVCenter, name);
    painter.setFont(button->font());
    painter.setPen((*theme())("on_surface"));
    const QRectF value = mirrored(button, box.adjusted(fieldTextStart, 0, -44, 0));
    painter.drawText(value, Qt::AlignLeft | Qt::AlignVCenter, button->fontMetrics().elidedText(withoutShortcut(button->text()), Qt::ElideRight, int(value.width())));
    drawSymbol(painter, mirrored(button, QRectF(box.right() - 36, box.top(), 24, box.height())), "keyboard_arrow_down", 24, (*theme())("on_surface_variant"));
}
