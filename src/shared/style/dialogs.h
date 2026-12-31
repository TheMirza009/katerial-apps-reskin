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
#include <QStyle>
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

/// One of KDE's message boxes, which have their kind as a name, such as "warningTwoActions".
inline bool isMessage(const QWidget *widget) {
    if (widget->metaObject() != &QDialog::staticMetaObject) return false;
    const QString kind = widget->objectName();
    return kind == "error" || kind.startsWith("warning") || kind == "information" || kind.startsWith("question");
}

/// KDE's text with one style: closer paragraphs instead of empty lines, and file names in the text's own font, only stronger.
inline QString messageText(QString text) {
    if (!Qt::mightBeRichText(text)) return text;
    static const QRegularExpression gap("(?:<br\\s*/?>\\s*){2,}"), name("<(tt|code)\\b[^>]*>(.*?)</\\1>", QRegularExpression::DotMatchesEverythingOption), strong("</?(?:strong|b)>");
    text.remove(strong);
    text.replace(name, QString("<span style=\"color:%1; font-weight:500\">\\2</span>").arg((*theme())("on_surface").name()));
    static constexpr auto space = "<br/><span style=\"font-size:8px\"><br/></span>";
    return text.replace(gap, space);
}

/// A headline above the text, both from the same edge, and no icon. Only the last button, which confirms, is filled. The basic
/// look has no stylesheet for the text and the buttons, so they get their fonts here.
inline void arrangeMessage(QWidget *dialog, bool hasSheet) {
    auto *actions = dialog->findChild<QDialogButtonBox *>();
    QWidget *content = dialog->layout() ? dialog->layout()->itemAt(0)->widget() : nullptr;
    auto *column = content ? qobject_cast<QVBoxLayout *>(content->layout()) : nullptr;
    if (!actions || !column || dialog->property("katerialMessage").toBool()) return;
    dialog->setProperty("katerialMessage", true);
    static constexpr int padding = 24, width = 480; // Material 3 allows 280 to 560
    dialog->layout()->setContentsMargins(padding, padding, padding, padding);
    dialog->layout()->setSpacing(24);
    column->setSpacing(16);

    for (auto *row : content->findChildren<QHBoxLayout *>()) { // the space between the icon and the text
        row->setSpacing(0);
        for (int i = 0; i < row->count(); ++i)
            if (QSpacerItem *space = row->itemAt(i)->spacerItem(); space && space->sizeHint().width() > 0) space->changeSize(0, 0);
        row->invalidate();
    }
    for (QLabel *label : content->findChildren<QLabel *>()) {
        if (!label->pixmap().isNull()) {
            label->hide();
            continue;
        }
        label->setText(messageText(label->text()));
        label->setMinimumWidth(width - 2 * padding);
        if (hasSheet) { // it may have got its colour before the dialog was known as one
            label->style()->unpolish(label);
            label->style()->polish(label);
        } else { // body medium
            QFont font = label->font();
            font.setPixelSize(14);
            label->setFont(font);
            QPalette palette = label->palette();
            palette.setColor(QPalette::WindowText, (*theme())("on_surface_variant"));
            label->setPalette(palette);
        }
    }
    if (!dialog->windowTitle().isEmpty()) {
        auto *headline = new QLabel(dialog->windowTitle(), content);
        headline->setObjectName("katerialHeadline");
        headline->setWordWrap(true);
        if (!hasSheet) {
            QFont font = headline->font();
            font.setPixelSize(24);
            headline->setFont(font);
        }
        column->insertWidget(0, headline);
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
