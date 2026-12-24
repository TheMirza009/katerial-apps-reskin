// SPDX-License-Identifier: GPL-3.0-or-later
// Material 3 Expressive look and motion for KDE and Qt Widgets apps, loaded as a Qt style.
// It only paints and animates widgets. It never touches what an app does.
#include "motion.h"
#include "quick.h"
#include <KIconLoader>
#include <KIconTheme>
#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QMenu>
#include <QMouseEvent>
#include <QProgressBar>
#include <QProxyStyle>
#include <QPushButton>
#include <QRadioButton>
#include <QDialogButtonBox>
#include <QScrollArea>
#include <QSet>
#include <QSlider>
#include <QDateTimeEdit>
#include <QSpinBox>
#include <QSplitter>
#include <QStyledItemDelegate>
#include <QStylePlugin>
#include <QTabBar>
#include <QTabWidget>
#include <QToolButton>

static constexpr int startTime = 5000; // ms after which an app has survived its start
static constexpr int fullVolume = 100; // Volume Control marks this on its sliders

// Tab name to Material Symbol. Other names get defaultTabIcon.
static const QHash<QString, QString> tabIcons {
    { "Playback", "play_circle" }, { "Recording", "mic" }, { "Output Devices", "speaker" },
    { "Input Devices", "settings_voice" }, { "Configuration", "tune" },
    { "Status", "info" }, { "General", "tune" }, { "Wi-Fi", "wifi" }, { "Wi-Fi Security", "lock" },
    { "Wired", "lan" }, { "802.1x Security", "lock" }, { "DCB", "dns" }, { "IPv4", "counter_4" }, { "IPv6", "counter_6" },
    { "VPN", "vpn_key" }, { "WireGuard", "vpn_key" }, { "Bluetooth", "bluetooth" },
};
static const QString defaultTabIcon = "tune";

// Wi-Fi & Ethernet: the name field and the cards on the Status tab
static constexpr int columnWidth = 480, rowPadding = 18, rowHeight = 28, cardPadding = 8, headingHeight = 50, fieldHeight = 38;

// Material 3 outlined text field (md.comp.outlined-text-field). Text padding is in wifi-ethernet/theme.qss.in.
static constexpr int fieldTop = 8; // half the label's line, which rests on the outline
static constexpr int fieldSpaceBelow = 14;
static constexpr int fieldRadius = 16, fieldFocusRadius = 4, fieldTextStart = 16, fieldLabelGap = 4;
static constexpr int fieldLabelSize = 12, fieldTextSize = 16;

// System Settings' classic pages with loose settings, which get a card: the widget that lays them out
static const QSet<QString> loosePages { "ProxyDialogUI", "KWinScreenEdgesConfigUI", "tab" };
static const QSet<QString> outsideCard { "infoLabel", "monitor" }; // on Screen Edges
static constexpr int pageMargin = 16, formPadding = 16;

// ── Volume Control ───────────────────────────────────────────────────────────

/// The row a widget belongs to. Null in every other app.
inline QWidget *cardOf(QWidget *widget) {
    for (; widget; widget = widget->parentWidget())
        if (widget->inherits("StreamWidget") || widget->inherits("DeviceWidget") || widget->inherits("CardWidget")) return widget;
    return nullptr;
}

// ── Style ────────────────────────────────────────────────────────────────────

class KaterialStyle : public QProxyStyle {
    Q_OBJECT
public:
    KaterialStyle() : QProxyStyle("fusion") {
        // Despite its name, this is the way to change KDE's icon theme for one app.
        // QIcon::setThemeName would skip KDE's code that colours the icons.
        KIconTheme::forceThemeForTests("KaterialReskin");
        KIconLoader::global()->reconfigure({});
        QuickTheme::registerType();
        connect(theme(), &Theme::aboutToChange, this, [this] {
            before.clear();
            for (QWidget *window : QApplication::topLevelWidgets())
                if (window->isVisible() && window->windowType() != Qt::Popup) before.append({ window, window->grab() });
        });
        connect(theme(), &Theme::changed, this, [this] {
            for (const auto &[window, picture] : std::as_const(before)) new Veil(window, picture, enter, 0);
            before.clear();
        });
    }

    void polish(QApplication *application) override {
        QProxyStyle::polish(application);
        if (sheetScheduled) return;
        loadFonts();
        sheetScheduled = true;
        QTimer::singleShot(0, this, [] { theme()->apply(); });

        // Tells launch.sh that the app has started: it did not crash before this.
        const auto started = [] { QFile::remove(qEnvironmentVariable("KATERIAL_STARTING")); };
        QTimer::singleShot(startTime, this, started);
        connect(qApp, &QCoreApplication::aboutToQuit, this, started);
    }

    // Clicking a slider jumps there, as it does in the shell.
    int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget, QStyleHintReturn *data) const override {
        if (hint == SH_Slider_AbsoluteSetButtons) return Qt::LeftButton;
        if (hint == SH_UnderlineShortcut) return QGuiApplication::queryKeyboardModifiers().testFlag(Qt::AltModifier);
        if (hint == SH_DialogButtonLayout) return QDialogButtonBox::GnomeLayout; // the confirming button is last
        if (hint == SH_FormLayoutLabelAlignment) return Qt::AlignLeft | Qt::AlignVCenter;
        return QProxyStyle::styleHint(hint, option, widget, data);
    }

    void polish(QWidget *widget) override {
        QProxyStyle::polish(widget);
        if (widget->property("katerial").toBool()) return;
        const QString name = widget->objectName();
        const bool isCard = cardOf(widget) == widget;

        if (widget->inherits("ConnectionStatusWidget")) {
            widget->installEventFilter(this); // shown, or its details changed: see arrangeStatus
            return;
        }
        if (widget->inherits("ConnectionEditorTabWidget")) {
            arrangeName(widget);
            return;
        }
        if (qobject_cast<QDialogButtonBox *>(widget)) {
            widget->installEventFilter(this); // see arrangeActions
            return;
        }
        if (widget->inherits("KMessageDialog")) {
            arrangeMessage(widget);
            return;
        }
        if (widget->inherits("CustomTitle")) {
            widget->installEventFilter(this); // see paint
            return;
        }
        if (loosePages.contains(name) && isSettingsPage(widget)) {
            const int margin = pageMargin + formPadding;
            widget->layout()->setContentsMargins(margin, margin, margin, margin);
            widget->setProperty("katerialForm", true);
            widget->installEventFilter(this);
            return;
        }
        if (widget->inherits("KWin::KWinTabBoxConfigForm")) {
            widget->installEventFilter(this); // see eventFilter
            return;
        }
        if (widget->inherits("QTipLabel")) {
            makeTranslucent(widget);
            return;
        }
        if (auto *menu = qobject_cast<QMenu *>(widget))
            for (QAction *action : menu->actions()) // KDE's logo has colours, so menus get another icon
                if (action->icon().name() == "kde") action->setIcon(QIcon::fromTheme("about-kde"));
        if (auto *label = qobject_cast<QLabel *>(widget); label && label->buddy()) arrangeFieldLabel(label);
        if (auto *button = qobject_cast<QPushButton *>(widget); button && !button->text().isEmpty() && isBesideSplitter(button))
            button->setIcon({}); // Font Management: its row of buttons only fits without icons
        if (auto *combo = qobject_cast<QComboBox *>(widget)) {
            makeTranslucent(combo->view()->window());
            combo->view()->window()->installEventFilter(this);
            combo->setItemDelegate(new QStyledItemDelegate(combo)); // the default one ignores rounded items
        } else if (auto *button = qobject_cast<QToolButton *>(widget)) {
            if (cardOf(button) && name.endsWith("ToggleButton")) button->setFixedSize(buttonSize, buttonSize);
        } else if (auto *tabs = qobject_cast<QTabWidget *>(widget)) {
            watchPages(tabs);
        } else if (auto *spin = qobject_cast<QAbstractSpinBox *>(widget)) {
            const auto *date = qobject_cast<QDateTimeEdit *>(spin);
            if (!date || !date->calendarPopup()) spin->setButtonSymbols(QAbstractSpinBox::NoButtons); // arrow keys and scrolling still work
            return;
        } else if (qobject_cast<QMenu *>(widget)) {
            makeTranslucent(widget);
        } else if (isCard) {
            widget->layout()->setContentsMargins(16, 12, 16, 6); // the hidden separator adds the rest
            widget->parentWidget()->layout()->setSpacing(cardGap);
            if (auto *line = widget->findChild<QWidget *>("line")) line->setMaximumHeight(0);
        } else if (name == "iconImage" && cardOf(widget)) {
            widget->setFixedSize(buttonSize, buttonSize);
        } else if (!isPainted(widget) && name != "advancedWidget") {
            return;
        }

        widget->setProperty("katerial", true);
        widget->setAttribute(Qt::WA_Hover);
        if (qobject_cast<QAbstractButton *>(widget) || qobject_cast<QComboBox *>(widget) || qobject_cast<QTabBar *>(widget)
            || qobject_cast<QSlider *>(widget))
            widget->setCursor(Qt::PointingHandCursor);
        widget->installEventFilter(this);
    }

    // Widgets that get another style, such as the previews on the Application Style page, are no longer painted here.
    void unpolish(QWidget *widget) override {
        QProxyStyle::unpolish(widget);
        if (!isPainted(widget) && !qobject_cast<QComboBox *>(widget)) return;
        widget->removeEventFilter(this);
        widget->setProperty("katerial", {});
    }

    bool eventFilter(QObject *object, QEvent *event) override {
        auto *widget = qobject_cast<QWidget *>(object);
        if (!widget) return false;
        if (widget->inherits("ConnectionStatusWidget")) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeStatus(widget);
            return false;
        }
        if (auto *actions = qobject_cast<QDialogButtonBox *>(widget)) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeActions(actions);
            return false;
        }
        if (widget->inherits("KWin::KWinTabBoxConfigForm")) {
            if (event->type() == QEvent::Show) // the hidden tab too, as it decides the width as well
                for (QWidget *page : widget->parentWidget()->findChildren<QWidget *>(widget->objectName())) stackCards(page);
            return false;
        }
        switch (event->type()) {
        case QEvent::Paint:
            return paint(widget);
        case QEvent::HoverMove:
        case QEvent::HoverEnter:
            Animator::of(widget)->pointer = static_cast<QHoverEvent *>(event)->position();
            widget->update();
            break;
        case QEvent::HoverLeave:
            Animator::of(widget)->pointer = { -1, -1 };
            widget->update();
            break;
        case QEvent::MouseButtonPress: {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            const auto *bar = qobject_cast<QTabBar *>(widget);
            Animator::of(widget)->press(mouse->position(), bar ? bar->tabAt(mouse->pos()) : 0);
            break;
        }
        case QEvent::MouseButtonRelease:
            Animator::of(widget)->release();
            break;
        case QEvent::FocusIn: {
            const auto reason = static_cast<QFocusEvent *>(event)->reason();
            Animator::of(widget)->keyboardFocus = reason == Qt::TabFocusReason || reason == Qt::BacktabFocusReason;
            break;
        }
        case QEvent::FocusOut:
            Animator::of(widget)->keyboardFocus = false;
            break;
        case QEvent::Resize:
            if (auto *tabs = qobject_cast<QTabWidget *>(widget)) fitTabs(tabs);
            if (auto *veil = widget->findChild<QWidget *>("katerialVeil", Qt::FindDirectChildrenOnly)) veil->setGeometry(widget->rect());
            break;
        case QEvent::Show:
        case QEvent::Hide:
            visibilityChanged(widget, event);
            break;
        default:
            break;
        }
        return false;
    }

private:
    bool sheetScheduled = false;
    QList<std::pair<QWidget *, QPixmap>> before; // windows in the old colours
    QPointer<QWidget> settledPage; // the page on screen once a tab change is over

    // ── Set-up ───────────────────────────────────────────────────────────────

    // Only this app gets the fonts that come with the skin. An installed Google Sans Flex is used as it is.
    static void loadFonts() {
        const QString folder = qEnvironmentVariable("KATERIAL_SHARED") + "/fonts/", family = "Google Sans Flex";
        QFontDatabase::addApplicationFont(folder + "KaterialSymbols.ttf");
        if (!QFontDatabase::hasFamily(family)) QFontDatabase::addApplicationFont(folder + "GoogleSansFlex.ttf");
        QFont font = QApplication::font();
        if (font.family() == family) return;
        font.setFamily(family);
        QApplication::setFont(font);
    }

    static bool isPainted(QWidget *widget) {
        return qobject_cast<QTabBar *>(widget) || qobject_cast<QSlider *>(widget) || qobject_cast<QCheckBox *>(widget)
            || qobject_cast<QProgressBar *>(widget) || qobject_cast<QPushButton *>(widget) || qobject_cast<QRadioButton *>(widget)
            || (widget->objectName() == "nameLabel" && !widget->inherits("ElidingLabel") && cardOf(widget));
    }

    // Lets the stylesheet's rounded popup corners show what is behind them.
    static void makeTranslucent(QWidget *window) {
        window->setWindowFlags(window->windowFlags() | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
        window->setAttribute(Qt::WA_TranslucentBackground);
    }

    /// Cancel, Apply, OK: Qt would put Apply before Cancel.
    static void arrangeActions(QDialogButtonBox *box) {
        auto *row = qobject_cast<QBoxLayout *>(box->layout());
        QPushButton *apply = box->button(QDialogButtonBox::Apply), *cancel = box->button(QDialogButtonBox::Cancel);
        if (!row || !apply || !cancel || row->indexOf(apply) > row->indexOf(cancel)) return;
        row->removeWidget(apply);
        row->insertWidget(row->indexOf(cancel) + 1, apply);
        QWidget::setTabOrder(cancel, apply);
        if (QPushButton *ok = box->button(QDialogButtonBox::Ok)) QWidget::setTabOrder(apply, ok);
    }

    /// KDE's question and warning boxes as Material dialogs: a small icon and a headline above
    /// the text, and buttons without icons, of which only the last one is filled.
    static void arrangeMessage(QWidget *dialog) {
        auto *actions = dialog->findChild<QDialogButtonBox *>();
        QWidget *content = dialog->layout() ? dialog->layout()->itemAt(0)->widget() : nullptr;
        auto *column = content ? qobject_cast<QVBoxLayout *>(content->layout()) : nullptr;
        if (!actions || !column || dialog->property("katerialMessage").toBool()) return;
        dialog->setProperty("katerialMessage", true);
        dialog->layout()->setContentsMargins(24, 24, 24, 24);
        dialog->layout()->setSpacing(24);
        column->setSpacing(16);

        const QList<QLabel *> labels = content->findChildren<QLabel *>();
        if (!dialog->windowTitle().isEmpty()) {
            auto *headline = new QLabel(dialog->windowTitle(), content);
            headline->setObjectName("katerialHeadline");
            headline->setWordWrap(true);
            headline->setAlignment(Qt::AlignCenter);
            column->insertWidget(0, headline);
        }
        for (QLabel *label : labels) {
            if (label->pixmap().isNull()) {
                label->setMinimumWidth(312); // a dialog of 360
                continue;
            }
            const qreal scale = dialog->devicePixelRatioF();
            QPixmap icon = label->pixmap().scaled(QSize(24, 24) * scale, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            icon.setDevicePixelRatio(scale);
            QPainter tint(&icon);
            tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
            tint.fillRect(QRect(0, 0, 24, 24), (*theme())("secondary"));
            tint.end();
            label->setPixmap(icon);
            label->setMinimumSize(0, 0);
            column->insertWidget(0, label, 0, Qt::AlignHCenter);
        }

        actions->layout()->setSpacing(8);
        QPushButton *last = nullptr;
        for (int i = 0; i < actions->layout()->count(); ++i) {
            auto *button = qobject_cast<QPushButton *>(actions->layout()->itemAt(i)->widget());
            if (!button) continue;
            button->setIcon({});
            button->setFlat(true);
            last = button;
        }
        if (last) last->setFlat(false), last->setProperty("katerialMain", true);
    }

    /// Makes the connection name a centred Material text field, which draws its own label.
    void arrangeName(QWidget *editor) {
        auto *grid = qobject_cast<QGridLayout *>(editor->layout());
        auto *field = editor->findChild<QLineEdit *>("connectionName");
        auto *label = editor->findChild<QLabel *>("label", Qt::FindDirectChildrenOnly);
        if (!grid || !field || !label) return;
        grid->removeWidget(field);
        grid->removeWidget(label);
        label->hide();
        field->setAccessibleName(withoutColon(label->text()).remove('&'));
        field->setMaximumWidth(columnWidth);
        field->setAttribute(Qt::WA_Hover);
        field->installEventFilter(this);
        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 0, 0, fieldSpaceBelow);
        row->addStretch(1);
        row->addWidget(field, 100); // takes the space it may use, the rest is shared by the sides
        row->addStretch(1);
        grid->addLayout(row, 0, 0, 1, grid->columnCount());
    }

    // The label rests in a gap in the outline, and drops inside while the field is empty.
    static void paintField(QLineEdit *field) {
        Animator *animator = Animator::of(field);
        const bool focused = field->hasFocus();
        const qreal raised = animator->to("raised", focused || !field->text().isEmpty() ? 1 : 0, effects);
        const qreal focus = animator->to("focus", focused ? 1 : 0, effects);
        const qreal radius = animator->to("radius", focused ? fieldFocusRadius : fieldRadius, spatial);
        const QString label = field->accessibleName();
        QFont font = field->font();
        font.setPixelSize(fieldLabelSize);
        const qreal gap = (QFontMetricsF(font).horizontalAdvance(label) + 2 * fieldLabelGap) * raised;
        const qreal width = 1 + focus;
        const QRectF box = QRectF(field->rect()).adjusted(0, fieldTop, 0, 0);

        QPainter painter(field);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!field->isEnabled()) painter.setOpacity(0.38);
        painter.save();
        painter.setClipRegion(QRegion(field->rect()) - mirrored(field, QRectF(fieldTextStart - fieldLabelGap, 0, qRound(gap), 2 * fieldTop)).toRect());
        const QColor outline = (*theme())(field->underMouse() ? "on_surface" : "outline");
        painter.strokePath(roundedRect(box.adjusted(width / 2, width / 2, -width / 2, -width / 2), radius),
                           QPen(mix(outline, (*theme())("primary"), focus), width));
        painter.restore();
        font.setPixelSize(qRound(fieldTextSize + (fieldLabelSize - fieldTextSize) * raised));
        painter.setFont(font);
        painter.setPen(mix((*theme())("on_surface_variant"), (*theme())("primary"), focus));
        const qreal middle = box.center().y() + (fieldTop - box.center().y()) * raised;
        painter.drawText(mirrored(field, QRectF(fieldTextStart, middle - 12, box.width(), 24)), Qt::AlignLeft | Qt::AlignVCenter, label);
    }

    static QString withoutColon(const QString &text) {
        return text.endsWith(':') ? text.chopped(1) : text;
    }

    /// Lets the Status tab scroll in short windows, as KDE's Wi-Fi tab does.
    static void makeScrollable(QWidget *status) {
        QWidget *tab = status->parentWidget();
        auto *row = tab ? qobject_cast<QBoxLayout *>(tab->layout()) : nullptr;
        if (!row) return; // done already
        auto *area = new QScrollArea(tab);
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->setWidgetResizable(true);
        area->setAlignment(Qt::AlignHCenter);
        delete row->replaceWidget(status, area);
        row->setStretchFactor(area, 100); // over the spacers beside it
        area->setWidget(status);
    }

    /// Labels are level with their field. In the connection editor they also start on the left.
    static void arrangeFieldLabel(QLabel *label) {
        bool inEditor = false;
        for (QWidget *parent = label->parentWidget(); parent; parent = parent->parentWidget()) {
            if (parent->inherits("ConnectionStatusWidget")) return; // see arrangeStatus
            inEditor = inEditor || parent->inherits("ConnectionEditorTabWidget");
        }
        if (!inEditor) {
            const bool isTall = qobject_cast<QComboBox *>(label->buddy()) || qobject_cast<QAbstractSpinBox *>(label->buddy());
            if (isTall && isSettingsPage(label)) label->setMinimumHeight(fieldHeight);
            return;
        }
        label->setText(withoutColon(label->text()));
        label->setMinimumHeight(fieldHeight);
        label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        if (auto *form = qobject_cast<QFormLayout *>(label->parentWidget()->layout())) form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    /// Turns the network details into a list: name on the left, value on the right.
    void arrangeStatus(QWidget *status) {
        QTimer::singleShot(0, status, [status] { makeScrollable(status); }); // it can't move while being shown
        for (QFormLayout *form : status->findChildren<QFormLayout *>()) {
            form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
            form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            form->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
            form->setContentsMargins(rowPadding, 0, rowPadding, cardPadding);
            form->setVerticalSpacing(0);
            for (int row = 0; row < form->rowCount(); ++row) {
                const QLayoutItem *name = form->itemAt(row, QFormLayout::LabelRole), *item = form->itemAt(row, QFormLayout::FieldRole);
                auto *text = item ? qobject_cast<QLabel *>(item->widget()) : nullptr;
                if (!text) continue;
                if (name) {
                    text->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
                    text->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
                    text->setMinimumHeight(rowHeight);
                    if (auto *label = qobject_cast<QLabel *>(name->widget()); label && label->objectName() != "katerialName") {
                        label->setText(withoutColon(label->text()));
                        restyle(label, "katerialName");
                    }
                } else if (text->objectName() != "katerialHeading") { // a section title fills the whole row
                    restyle(text, "katerialHeading");
                    text->setFixedHeight(headingHeight);
                }
            }

            QWidget *page = form->parentWidget();
            if (!page || page->property("katerialStatus").toBool()) continue;
            page->setProperty("katerialStatus", true);
            page->installEventFilter(this);
            page->setMaximumWidth(columnWidth);
            if (auto *around = qobject_cast<QBoxLayout *>(page->parentWidget()->layout())) {
                around->setContentsMargins(0, 0, 0, 0);
                around->setStretchFactor(page, 100); // over the spacers beside it
            }
        }
    }

    // Gives a label its rules from theme.qss.in.
    static void restyle(QLabel *label, const char *name) {
        label->setObjectName(name);
        label->style()->unpolish(label);
        label->style()->polish(label);
        QEvent change(QEvent::StyleChange); // makes the label apply its new padding
        QCoreApplication::sendEvent(label, &change);
    }

    // One card behind the rows of each section.
    static void paintStatus(QWidget *page) {
        QPainter painter(page);
        painter.setRenderHint(QPainter::Antialiasing);
        for (const QFormLayout *form : page->findChildren<QFormLayout *>()) {
            QRect rows;
            for (int row = 0; row <= form->rowCount(); ++row) {
                const bool isRow = row < form->rowCount() && form->itemAt(row, QFormLayout::LabelRole) && form->itemAt(row, QFormLayout::FieldRole);
                if (isRow) {
                    rows |= form->itemAt(row, QFormLayout::FieldRole)->geometry();
                } else if (!rows.isNull()) { // the section ends here
                    const QRectF card(form->geometry().left(), rows.top() - cardPadding, form->geometry().width(), rows.height() + 2 * cardPadding);
                    painter.fillPath(roundedRect(card, cardRadius), (*theme())("surface_container"));
                    rows = {};
                }
            }
        }
    }

    void watchPages(QTabWidget *tabs) {
        QTimer::singleShot(800, tabs, [this, tabs] { settledPage = tabs->currentWidget(); });
        connect(tabs, &QTabWidget::currentChanged, this, [this, tabs](int index) {
            QWidget *next = tabs->widget(index);
            QWidget *stack = next ? next->parentWidget() : nullptr;
            const QPointer<QWidget> last = settledPage;
            settledPage = next;
            if (!stack || !last || last == next || !tabs->isVisible()) return;
            new PageTransition(stack, last, next, index > tabs->indexOf(last) ? 1 : -1);
        });
    }

    /// Shows icons only when the labels do not fit; the labels become tooltips.
    static void fitTabs(QTabWidget *tabs) {
        QTabBar *bar = tabs->tabBar();
        int needed = 2 * groupPadding;
        for (int index = 0; index < bar->count(); ++index)
            needed += bar->fontMetrics().horizontalAdvance(bar->tabText(index).remove('&')) + tabExtra;
        const bool compact = needed > tabs->width();
        if (bar->property("compact").toBool() == compact) return;
        bar->setProperty("compact", compact);
        for (int index = 0; index < bar->count(); ++index)
            bar->setTabToolTip(index, compact ? bar->tabText(index).remove('&') : QString());
        bar->style()->unpolish(bar);
        bar->style()->polish(bar);
        QEvent change(QEvent::StyleChange); // makes the bar measure its tabs again
        QApplication::sendEvent(bar, &change);
    }

    /// Grows rows in when an app starts playing or a section opens, but not on a tab change.
    void visibilityChanged(QWidget *widget, QEvent *event) {
        if (auto *combo = qobject_cast<QComboBox *>(widget->parentWidget())) combo->update();
        const bool isCard = cardOf(widget) == widget;
        if (isCard && widget->parentWidget()) // the group's outer corners may have moved
            for (QWidget *sibling : widget->parentWidget()->findChildren<QWidget *>(Qt::FindDirectChildrenOnly)) sibling->update();
        if (event->type() != QEvent::Show || event->spontaneous()) return;
        if (!isCard && widget->objectName() != "advancedWidget") return;
        // The app hides and shows every row whenever one is added.
        const bool isNew = !isCard || !widget->property("katerialSeen").toBool();
        widget->setProperty("katerialSeen", true);
        if (!isNew || !settledPage || !settledPage->isAncestorOf(widget)) return;

        auto *animation = new QVariantAnimation(widget);
        animation->setStartValue(0);
        animation->setEndValue(widget->sizeHint().height());
        animation->setDuration(lasting(enter));
        animation->setEasingCurve(easing(enter));
        connect(animation, &QVariantAnimation::valueChanged, widget, [widget](const QVariant &value) { widget->setMaximumHeight(value.toInt()); });
        connect(animation, &QVariantAnimation::finished, widget, [widget] { widget->setMaximumHeight(QWIDGETSIZE_MAX); });
        widget->setMaximumHeight(0);
        new Veil(widget, {}, enter, 0.5); // hides the squeezed contents while the row opens
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    }

    /// Task Switcher: its two columns do not fit beside the sidebar, so its cards become one column.
    static void stackCards(QWidget *page) {
        auto *grid = page->findChild<QGridLayout *>("gridLayout_5");
        if (!grid || page->property("katerialStacked").toBool()) return;
        page->setProperty("katerialStacked", true);
        while (QLayoutItem *item = grid->takeAt(0))
            if (item->spacerItem()) delete item;
        int row = 0;
        for (const char *name : { "groupBox_2", "groupBox_3", "groupBox", "groupBox_4" }) // look, content, filter, shortcuts
            if (auto *card = page->findChild<QWidget *>(name)) grid->addWidget(card, row++, 0);
        if (auto *line = page->findChild<QWidget *>("line_2")) line->hide();
    }

    static bool isBesideSplitter(const QWidget *widget) {
        if (!isSettingsPage(widget)) return false;
        while (widget && !qobject_cast<const QSplitter *>(widget)) widget = widget->parentWidget();
        return widget;
    }
    static bool isSettingsPage(const QWidget *widget) {
        while (widget && !widget->inherits("ModuleView")) widget = widget->parentWidget();
        return widget;
    }

    // ── Painting ─────────────────────────────────────────────────────────────

    /// Returns true when the widget has been painted here.
    bool paint(QWidget *widget) {
        if (widget->objectName() == "connectionName") return paintField(static_cast<QLineEdit *>(widget)), false; // Qt adds the text
        if (widget->property("katerialStatus").toBool()) return paintStatus(widget), true;
        if (widget->property("katerialForm").toBool()) return paintForm(widget), true;
        if (widget->inherits("CustomTitle")) return true; // only draws a line under the title
        if (auto *bar = qobject_cast<QTabBar *>(widget)) return paintTabs(bar), true;
        if (auto *slider = qobject_cast<QSlider *>(widget)) return paintSlider(slider), true;
        if (auto *button = qobject_cast<QToolButton *>(widget)) return paintButton(button);
        if (auto *button = qobject_cast<QPushButton *>(widget)) return paintPushButton(button), true;
        if (auto *radio = qobject_cast<QRadioButton *>(widget)) return paintRadio(radio), true;
        if (auto *box = qobject_cast<QCheckBox *>(widget)) return paintSwitch(box), true;
        if (auto *combo = qobject_cast<QComboBox *>(widget)) return paintCombo(combo), true;
        if (auto *meter = qobject_cast<QProgressBar *>(widget)) return paintMeter(meter), true;
        if (auto *label = qobject_cast<QLabel *>(widget))
            return label->objectName() == "iconImage" ? paintIcon(label) : paintName(label);
        if (cardOf(widget) == widget) return paintCard(widget), true;
        if (widget->inherits("QComboBoxPrivateContainer")) return paintPopup(widget), true;
        return false;
    }

    // One card behind a page's loose settings.
    static void paintForm(QWidget *page) {
        QRect settings;
        for (const QWidget *child : page->findChildren<QWidget *>(Qt::FindDirectChildrenOnly))
            if (child->isVisible() && !outsideCard.contains(child->objectName())) settings |= child->geometry();
        QPainter painter(page);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(settings.adjusted(-formPadding, -formPadding, formPadding, formPadding), cardRadius), (*theme())("surface_container"));
    }

    // Connected chips in a pill, like the material drawer's categories.
    static void paintTabs(QTabBar *bar) {
        Animator *animator = Animator::of(bar);
        QPainter painter(bar);
        painter.setRenderHint(QPainter::Antialiasing);
        const int last = bar->count() - 1;
        const bool mirror = bar->isRightToLeft();
        const auto chip = [bar, last, mirror](int index) { // the stylesheet's margins are inside tabRect
            return QRectF(bar->tabRect(index)).adjusted(index == (mirror ? last : 0) ? groupPadding : 1, groupPadding,
                                                        index == (mirror ? 0 : last) ? -groupPadding : -1, -groupPadding);
        };
        if (last < 0) return;
        const QRectF group = chip(0).united(chip(last)).adjusted(-groupPadding, -groupPadding, groupPadding, groupPadding);
        painter.fillPath(roundedRect(group, group.height() / 2), (*theme())("surface_container_low"));

        for (int index = 0; index <= last; ++index) {
            const QRectF rect = chip(index);
            const bool selected = index == bar->currentIndex();
            const qreal full = rect.height() / 2;
            const QString key = QString::number(index);
            const qreal left = animator->to("left" + key, selected || index == (mirror ? last : 0) ? full : innerRadius, effects);
            const qreal right = animator->to("right" + key, selected || index == (mirror ? 0 : last) ? full : innerRadius, effects);
            const qreal on = animator->to("selected" + key, selected ? 1 : 0, effects);
            const QPainterPath shape = roundedRect(rect, left, right, right, left);
            const QColor content = mix((*theme())("on_secondary_container"), (*theme())("on_primary"), on);

            painter.fillPath(shape, mix((*theme())("surface_container_high"), (*theme())("primary"), on));
            animator->paintState(painter, shape, content, rect.contains(animator->pointer), index);
            if (selected && bar->hasFocus() && animator->keyboardFocus) drawFocus(painter, shape);

            const bool compact = bar->property("compact").toBool();
            const QRectF iconRect = compact ? rect : QRectF(mirror ? rect.right() - 31 : rect.left() + 12, rect.top(), 19, rect.height());
            drawSymbol(painter, iconRect, tabIcons.value(bar->tabText(index).remove('&'), defaultTabIcon), 19, content, on);
            if (compact) continue;
            painter.setFont(bar->font());
            painter.setPen(content);
            painter.drawText(rect.adjusted(mirror ? 0 : 35, 0, mirror ? -35 : 0, 0), Qt::AlignLeft | Qt::AlignVCenter, bar->tabText(index).remove('&'));
        }
    }

    // Thick track, gap, thin handle, and a dot marking 100 %.
    static void paintSlider(QSlider *slider) {
        Animator *animator = Animator::of(slider);
        const qreal range = qMax(1, slider->maximum() - slider->minimum());
        const qreal span = slider->width() - 2 * sliderInset;
        const qreal target = (slider->sliderPosition() - slider->minimum()) / range;
        const qreal position = slider->isSliderDown() ? animator->snap("value", target) : animator->to("value", target, effects);
        const qreal handleWidth = animator->to("handle", slider->isSliderDown() ? 2 : 4, spatial);
        const qreal x = sliderInset + position * span;
        const qreal middle = slider->height() / 2.0, top = middle - trackHeight / 2;

        QWidget *card = cardOf(slider);
        const auto *mute = card ? card->findChild<QToolButton *>("muteToggleButton") : nullptr;
        const qreal silent = animator->to("muted", !slider->isEnabled() || (mute && mute->isChecked()) ? 1 : 0, effects);
        const QColor active = mix((*theme())("primary"), (*theme())("outline"), silent);

        QPainter painter(slider);
        mirrorAll(slider, painter);
        painter.setRenderHint(QPainter::Antialiasing);
        const qreal leftEnd = x - handleWidth / 2 - handleGap, rightStart = x + handleWidth / 2 + handleGap;
        if (leftEnd > 0)
            painter.fillPath(roundedRect(QRectF(0, top, leftEnd, trackHeight), trackRadius, 2, 2, trackRadius), active);
        if (rightStart < slider->width())
            painter.fillPath(roundedRect(QRectF(rightStart, top, slider->width() - rightStart, trackHeight), 2, trackRadius, trackRadius, 2),
                             (*theme())("secondary_container"));
        painter.fillPath(roundedRect(QRectF(x - handleWidth / 2, middle - handleHeight / 2, handleWidth, handleHeight), 2), active);

        if (slider->hasFocus() && animator->keyboardFocus)
            drawFocus(painter, roundedRect(QRectF(slider->rect()).adjusted(1, 1, -1, -1), 10));
        if (!card) return;
        const qreal dot = sliderInset + (fullVolume - slider->minimum()) / range * span;
        if (std::abs(dot - x) > handleGap + handleWidth) {
            painter.setPen(Qt::NoPen);
            painter.setBrush((*theme())(dot < x ? "on_primary" : "on_secondary_container"));
            painter.drawEllipse(QPointF(dot, middle), 2, 2);
        }
    }

    // Icons take the colour of the text beside them, so they stay readable on filled buttons.
    // Full-colour pictures from other themes keep theirs.
    static void drawIcon(QPainter &painter, const QRectF &rect, const QIcon &icon, const QColor &color) {
        QPixmap pixmap = icon.pixmap(rect.size().toSize(), painter.device()->devicePixelRatioF());
        if (KIconLoader::global()->iconPath(icon.name(), KIconLoader::Small, true).contains("/KaterialReskin/")) {
            QPainter tint(&pixmap);
            tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
            tint.fillRect(pixmap.rect(), color);
        }
        painter.drawPixmap(rect.topLeft(), pixmap);
    }

    // Pills that square off while pressed. The default button is filled, flat ones are Material text buttons.
    static void paintPushButton(QPushButton *button) {
        Animator *animator = Animator::of(button);
        const QRectF rect(button->rect());
        const bool filled = button->isChecked() || (button->isDefault() && !button->isFlat()) || button->property("katerialMain").toBool();
        const qreal on = animator->to("on", button->isEnabled() && filled ? 1 : 0, effects);
        const qreal radius = animator->to("radius", button->isDown() ? 10 : rect.height() / 2, spatial);
        const QPainterPath shape = roundedRect(rect, radius);
        const QColor content = mix((*theme())(button->isFlat() ? "primary" : "on_surface"), (*theme())("on_primary"), on);

        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!button->isEnabled()) painter.setOpacity(0.4);
        if (!button->isFlat() || on > 0) painter.fillPath(shape, mix((*theme())("surface_container_highest"), (*theme())("primary"), on));
        animator->paintState(painter, shape, content, button->isEnabled() && button->underMouse());
        const bool usesEnter = button->isFlat() && button->isDefault(); // pressed by the Enter key, though not filled
        if ((button->hasFocus() && animator->keyboardFocus) || usesEnter) drawFocus(painter, roundedRect(rect.adjusted(1, 1, -1, -1), radius));

        const QString text = button->text();
        const bool hasIcon = !button->icon().isNull();
        const int textWidth = button->fontMetrics().size(Qt::TextShowMnemonic, text).width();
        const qreal iconSpace = !hasIcon ? 0 : text.isEmpty() ? 18 : 26;
        const qreal arrowSpace = button->menu() && !text.isEmpty() ? 22 : 0;
        const qreal left = qMax(8.0, (rect.width() - textWidth - iconSpace - arrowSpace) / 2);
        if (hasIcon) drawIcon(painter, mirrored(button, QRectF(left, rect.center().y() - 9, 18, 18)), button->icon(), content);
        painter.setFont(button->font());
        painter.setPen(content);
        painter.drawText(mirrored(button, rect.adjusted(left + iconSpace, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft | Qt::TextHideMnemonic, text);
        if (arrowSpace > 0)
            drawSymbol(painter, mirrored(button, QRectF(left + iconSpace + textWidth + 4, 0, 18, rect.height())), "keyboard_arrow_down", 18, content);
    }

    static void paintRadio(QRadioButton *button) {
        Animator *animator = Animator::of(button);
        const qreal on = animator->to("on", button->isChecked() ? 1 : 0, effects);
        const qreal size = animator->to("size", button->isChecked() ? 10 : 0, spatial);
        const QPointF center(button->isRightToLeft() ? button->width() - 20 : 20, button->height() / 2.0);
        QPainterPath halo;
        halo.addEllipse(center, 16, 16);

        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!button->isEnabled()) painter.setOpacity(0.4);
        animator->paintState(painter, halo, (*theme())("on_surface"), button->underMouse());
        if (button->hasFocus() && animator->keyboardFocus) drawFocus(painter, halo);
        painter.setPen(QPen(mix((*theme())("on_surface_variant"), (*theme())("primary"), on), 2));
        painter.drawEllipse(center, 9, 9);
        painter.setPen(Qt::NoPen);
        painter.setBrush((*theme())("primary"));
        painter.drawEllipse(center, size / 2, size / 2);
        painter.setFont(button->font());
        painter.setPen((*theme())("on_surface"));
        painter.drawText(mirrored(button, button->rect().adjusted(40, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft | Qt::TextHideMnemonic, button->text());
    }

    // Toggles morph from a circle to a rounded square. Buttons with no known role keep Qt's look.
    static bool paintButton(QToolButton *button) {
        if (!cardOf(button)) return false;
        const QString name = button->objectName();
        const bool isMute = name == "muteToggleButton", isLock = name == "lockToggleButton";
        const bool isDefault = name == "defaultToggleButton", isDevice = name == "deviceButton";
        if (!isMute && !isLock && !isDefault && !isDevice) return false;

        Animator *animator = Animator::of(button);
        const bool checked = button->isChecked();
        const qreal on = animator->to("on", checked ? 1 : 0, effects);
        const QRectF rect(button->rect());
        const qreal radius = animator->to("radius", button->isDown() ? 8 : checked ? 12 : rect.height() / 2, spatial);
        const QPainterPath shape = roundedRect(rect, radius);
        const char *fill = isMute ? "error_container" : isLock ? "secondary_container" : "primary";
        const char *onFill = isMute ? "on_error_container" : isLock ? "on_secondary_container" : "on_primary";
        const QColor content = mix((*theme())("on_surface_variant"), (*theme())(onFill), on);

        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!button->isEnabled()) painter.setOpacity(0.4);
        painter.fillPath(shape, mix((*theme())("surface_container_highest"), (*theme())(fill), on));
        animator->paintState(painter, shape, content, button->isEnabled() && button->underMouse());
        if (button->hasFocus() && animator->keyboardFocus)
            drawFocus(painter, roundedRect(rect.adjusted(1, 1, -1, -1), radius));

        if (isDevice) {
            painter.setFont(button->font());
            painter.setPen((*theme())("on_surface"));
            painter.drawText(mirrored(button, rect.adjusted(16, 0, -32, 0)), Qt::AlignVCenter | Qt::AlignLeft,
                             button->fontMetrics().elidedText(button->text(), Qt::ElideRight, int(rect.width()) - 48));
            drawSymbol(painter, mirrored(button, QRectF(rect.right() - 32, 0, 24, rect.height())), "keyboard_arrow_down", 20, content);
        } else {
            const QString symbol = isMute ? (checked ? "volume_off" : "volume_up") : isLock ? (checked ? "lock" : "lock_open") : "check_circle";
            drawSymbol(painter, rect, symbol, 20, content, on);
        }
        return true;
    }

    // Material switch instead of a tick box.
    static void paintSwitch(QCheckBox *box) {
        Animator *animator = Animator::of(box);
        const qreal on = animator->to("on", box->isChecked() ? 1 : 0, effects);
        const qreal travel = animator->to("travel", box->isChecked() ? 1 : 0, spatial);
        const qreal size = animator->to("size", box->isDown() ? 18 : box->isChecked() ? 16 : 10, spatial);
        const QRectF track = mirrored(box, QRectF(1, box->height() / 2.0 - 11, 38, 22));

        QPainter painter(box);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!box->isEnabled()) painter.setOpacity(0.4);
        const QPainterPath shape = roundedRect(track, 11);
        painter.fillPath(shape, mix((*theme())("surface_container_highest"), (*theme())("primary"), on));
        painter.strokePath(shape, QPen(mix((*theme())("outline"), (*theme())("primary"), on), 2));
        animator->paintState(painter, shape, (*theme())("on_surface"), box->underMouse());
        painter.setPen(Qt::NoPen);
        painter.setBrush(mix((*theme())("outline"), (*theme())("on_primary"), on));
        const qreal knob = 11 + travel * 16;
        painter.drawEllipse(QPointF(box->isRightToLeft() ? track.right() - knob : track.left() + knob, track.center().y()), size / 2, size / 2);
        if (box->hasFocus() && animator->keyboardFocus) drawFocus(painter, roundedRect(track, 11));

        painter.setFont(box->font());
        painter.setPen((*theme())("on_surface"));
        painter.drawText(mirrored(box, box->rect().adjusted(50, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft, box->text().remove('&'));
    }

    static void paintCombo(QComboBox *combo) {
        Animator *animator = Animator::of(combo);
        const bool open = combo->view()->isVisible();
        const qreal turn = animator->to("turn", open ? 180 : 0, spatial);
        const QRectF rect(combo->rect());
        const QPainterPath shape = roundedRect(rect, animator->to("radius", open ? 8 : 12, spatial));

        QPainter painter(combo);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!combo->isEnabled()) painter.setOpacity(0.4);
        painter.fillPath(shape, (*theme())("surface_container_highest"));
        animator->paintState(painter, shape, (*theme())("on_surface"), combo->underMouse());
        if (combo->hasFocus() && animator->keyboardFocus) drawFocus(painter, roundedRect(rect.adjusted(1, 1, -1, -1), 12));
        painter.setFont(combo->font());
        painter.setPen((*theme())("on_surface"));
        if (!combo->isEditable()) painter.drawText(mirrored(combo, rect.adjusted(14, 0, -38, 0)), Qt::AlignVCenter | Qt::AlignLeft,
                         combo->fontMetrics().elidedText(combo->currentText(), Qt::ElideRight, int(rect.width()) - 52));
        painter.translate(combo->isRightToLeft() ? 22 : rect.right() - 22, rect.center().y());
        painter.rotate(turn);
        drawSymbol(painter, QRectF(-12, -12, 24, 24), "keyboard_arrow_down", 20, (*theme())("on_surface_variant"));
    }

    static void paintPopup(QWidget *popup) {
        QPainter painter(popup);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setCompositionMode(QPainter::CompositionMode_Source);
        painter.fillRect(popup->rect(), Qt::transparent);
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        painter.fillPath(roundedRect(popup->rect(), 16), (*theme())("surface_container_high"));
    }

    static void paintMeter(QProgressBar *meter) {
        const qreal level = Animator::of(meter)->to("level", meter->value() / qreal(qMax(1, meter->maximum())), { 90, effects.curve });
        const QRectF rect(0, meter->height() / 2.0 - 2, meter->width(), 4);
        QPainter painter(meter);
        mirrorAll(meter, painter);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(rect, 2), (*theme())("surface_container_highest"));
        if (level > 0.005)
            painter.fillPath(roundedRect(QRectF(0, rect.top(), qMax(4.0, rect.width() * level), 4), 2), (*theme())("tertiary"));
    }

    // The app shows the theme's sound card picture for apps without an icon.
    static bool isFallbackIcon(const QPixmap &pixmap) {
        return pixmap.isNull() || pixmap.toImage() == QIcon::fromTheme("audio-card").pixmap(pixmap.deviceIndependentSize().toSize()).toImage();
    }

    // Apps keep their own icon; devices, sound cards and system sounds get a symbol.
    static bool paintIcon(QLabel *label) {
        QWidget *card = cardOf(label);
        if (!card) return false;
        QString symbol;
        if (card->inherits("CardWidget")) symbol = "memory";
        else if (card->inherits("DeviceWidget")) {
            const auto *ports = card->findChild<QComboBox *>("portList");
            const QString port = ports ? ports->currentText() : QString();
            const bool isInput = card->parentWidget()->objectName() == "sourcesVBox";
            symbol = isInput ? "mic" : port.contains("HDMI") ? "monitor" : port.contains("Headphone") ? "headphones" : "speaker";
        } else if (const auto *device = card->findChild<QToolButton *>("deviceButton"); device && device->isHidden()) {
            symbol = "notifications"; // System Sounds is the only row without a device
        } else if (isFallbackIcon(label->pixmap())) {
            symbol = "music_note";
        }

        QPainter painter(label);
        painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        const QRectF rect(label->rect());
        painter.fillPath(roundedRect(rect, rect.height() / 2), (*theme())("secondary_container"));
        if (symbol.isEmpty())
            painter.drawPixmap(QRectF(rect.center() - QPointF(11, 11), QSizeF(22, 22)), label->pixmap(), QRectF(label->pixmap().rect()));
        else
            drawSymbol(painter, rect, symbol, 22, (*theme())("on_secondary_container"), 1);
        return true;
    }

    // Device names end in "…" instead of being cut off.
    static bool paintName(QLabel *label) {
        QPainter painter(label);
        painter.setFont(label->font());
        painter.setPen((*theme())("on_surface"));
        painter.drawText(label->rect(), Qt::AlignVCenter | Qt::AlignLeft,
                         label->fontMetrics().elidedText(label->text(), Qt::ElideRight, label->width()));
        return true;
    }

    // Cards form one group: large corners outside, small ones where they touch.
    static void paintCard(QWidget *card) {
        bool first = true, last = true, passed = false;
        const QLayout *siblings = card->parentWidget()->layout();
        for (int i = 0; i < siblings->count(); ++i) {
            QWidget *sibling = siblings->itemAt(i)->widget();
            if (sibling == card) passed = true;
            else if (sibling && !sibling->isHidden() && cardOf(sibling) == sibling) (passed ? last : first) = false;
        }
        Animator *animator = Animator::of(card);
        const qreal top = animator->to("top", first ? cardRadius : innerRadius, spatial);
        const qreal bottom = animator->to("bottom", last ? cardRadius : innerRadius, spatial);
        QPainter painter(card);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(card->rect(), top, top, bottom, bottom), (*theme())("surface_container_low"));
    }
};

class KaterialPlugin : public QStylePlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QStyleFactoryInterface_iid FILE "katerial.json")
public:
    QStyle *create(const QString &key) override { return key.toLower() == "katerial" ? new KaterialStyle : nullptr; }
};

#include "katerial.moc"