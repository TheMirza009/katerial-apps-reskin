// SPDX-License-Identifier: GPL-3.0-or-later
// Material 3 Expressive look and motion for KDE and Qt Widgets apps, loaded as a Qt style.
// It only paints and animates widgets. It never touches what an app does.
#include "basic.h"
#include "dialogs.h"
#include "motion.h"
#include "quick.h"
#include <KIconLoader>
#include <KIconTheme>
#include <KLocalizedString>
#include <KSharedConfig>
#include <KSqueezedTextLabel>
#include <QFileInfo>
#include <QAbstractItemView>
#include <QCheckBox>
#include <QClipboard>
#include <QCommonStyle>
#include <QComboBox>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGridLayout>
#include <QGroupBox>
#include <QStackedWidget>
#include <QHeaderView>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QListView>
#include <QMainWindow>
#include <QMenu>
#include <QMouseEvent>
#include <QProcessEnvironment>
#include <QProgressBar>
#include <QProxyStyle>
#include <QPushButton>
#include <QRadioButton>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDockWidget>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSet>
#include <QShortcut>
#include <QSlider>
#include <QDateTimeEdit>
#include <QSpinBox>
#include <QSplitter>
#include <QStyledItemDelegate>
#include <QStylePlugin>
#include <QTabBar>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QTreeView>

static constexpr int fullVolume = 100; // Volume Control marks this on its sliders

// Tab name to Material Symbol. Other names get defaultTabIcon.
static const QHash<QString, QString> tabIcons {
    { "Playback", "play_circle" }, { "Recording", "mic" }, { "Output Devices", "speaker" },
    { "Input Devices", "settings_voice" }, { "Configuration", "tune" },
    { "Status", "info" }, { "General", "tune" }, { "Wi-Fi", "wifi" }, { "Wi-Fi Security", "lock" },
    { "Wired", "lan" }, { "802.1x Security", "lock" }, { "DCB", "dns" }, { "IPv4", "counter_4" }, { "IPv6", "counter_6" },
    { "VPN", "vpn_key" }, { "WireGuard", "vpn_key" }, { "Bluetooth", "bluetooth" },
    // Dolphin's settings
    { "Folders & Tabs", "tab" }, { "Previews", "preview" }, { "Confirmations", "check_circle" }, { "Panels", "view_sidebar" }, { "Status & Location bars", "toolbar" },
    { "Content Display", "description" }, { "Icons", "grid_view" }, { "Compact", "view_comfy_alt" }, { "Details", "view_list" }, { "Columns", "view_column" },
    // Konsole's settings and profiles. Other apps have tabs with the same names.
    { "konsole:General Settings", "settings" }, { "konsole:Semantic Integration", "terminal" }, { "konsole:Colour scheme & font", "palette" }, { "konsole:Color scheme & font", "palette" }, { "konsole:Cursor", "title" },
    { "konsole:Miscellaneous", "more_horiz" }, { "konsole:Complex Text Layout", "language" }, { "konsole:Badge Overlay", "sell" }, { "konsole:Text interaction", "touch_app" },
    { "konsole:Appearance", "palette" }, { "konsole:Behaviour", "touch_app" }, { "konsole:Behavior", "touch_app" }, { "konsole:Splits", "left_panel_open" },
};
static const QString defaultTabIcon = "tune";

// Settings windows: the icon KDE has for a page, and the symbol for it. Only symbols can be filled little by little.
static const QHash<QString, QString> pageSymbols {
    { "utilities-file-archiver", "settings" }, { "preferences-desktop-icons", "unarchive" }, { "preferences-plugin", "widgets" }, { "image", "image" },
    { "dolphin:org.kde.dolphin", "dashboard" }, { "dolphin:dolphin-settings-interface", "dashboard" }, { "dolphin:preferences-desktop-icons", "visibility" }, { "dolphin:dolphin-settings-view", "visibility" },
    { "dolphin:preferences-desktop-menu-edit", "list_alt" }, { "dolphin:preferences-desktop", "list_alt" }, { "dolphin:user-trash", "delete" }, { "dolphin:preferences-desktop-locale", "feedback" },
    { "konsole:utilities-terminal", "terminal" }, { "konsole:configure", "tune" }, { "konsole:memory", "memory" }, { "konsole:preferences-tabs", "tab" }, { "konsole:folder-temp", "folder" }, { "konsole:image-jpeg", "image" }, { "konsole:image-x-generic", "image" },
    { "konsole:kcolorchooser", "palette" }, { "konsole:color", "palette" }, { "konsole:colors", "palette" }, { "konsole:preferences-desktop-theme", "palette" }, { "konsole:preferences-desktop-color", "palette" }, { "konsole:color-schemes", "palette" }, { "konsole:preferences-scroll", "swap_vert" }, { "konsole:input-keyboard", "keyboard" }, { "konsole:input-mouse", "mouse" }, { "konsole:preferences-other", "more_horiz" },
};

// Menus: symbols for entries without a usable icon, by their name in the code
static const QHash<QString, QString> menuSymbols {
    { "archive", "folder_zip" }, { "ark_file", "draft" }, { "file", "draft" }, { "edit", "edit" }, { "view", "visibility" }, { "go", "explore" },
    { "tools", "build" }, { "settings", "settings" }, { "help", "help" }, { "no_entries", "block" }, { "replace_location", "edit" },
    { "Audio", "music_note" }, { "Document", "description" }, { "Image", "image" }, { "Video", "movie" }, { "Other", "more_horiz" }, { "basic_actions", "touch_app" },
    // Konsole
    { "bookmark", "bookmarks" }, { "plugins", "widgets" }, { "copy-input-to", "keyboard" }, { "send-signal", "send" }, { "toolbars_submenu_action", "toolbar" }, { "file-autosave", "save" },
    { "view-split", "left_panel_open" }, { "split-view-auto", "auto_awesome" }, { "split-view-auto-next-tab", "tab" }, { "equal-size-view", "balance" }, { "expand-active-view", "open_in_full" }, { "shrink-active-view", "zoom_in_map" },
    { "load-layout", "file_open" }, { "save-layout", "save" }, { "reset-font-size", "restart_alt" },
    { "sigstop-signal", "pause" }, { "sigcont-signal", "play_arrow" }, { "sighup-signal", "link_off" }, { "sigint-signal", "cancel" }, { "sigterm-signal", "stop" }, { "sigkill-signal", "block" }, { "sigusr1-signal", "person" }, { "sigusr2-signal", "person" },
    { "view_zoom_in", "zoom_in" }, { "view_zoom_out", "zoom_out" }, { "view_zoom_reset", "zoom_in_map" }, // Dolphin's own icons for them are black
};

// Wi-Fi & Ethernet: the name field and the cards on the Status tab
static constexpr int columnWidth = 480, rowPadding = 18, rowHeight = 28, cardPadding = 8, headingHeight = 50, fieldHeight = 38;

// Material 3 outlined text field (md.comp.outlined-text-field). Text padding is in wifi-ethernet/theme.qss.in.
static constexpr int fieldSpaceBelow = 14;

// System Settings' classic pages with loose settings, which get a card: the widget that lays them out
static const QSet<QString> loosePages { "ProxyDialogUI", "KWinScreenEdgesConfigUI", "tab" };
static const QSet<QString> outsideCard { "infoLabel", "monitor" }; // on Screen Edges
static constexpr int pageMargin = 16, formPadding = 16;

static constexpr int dialogSpace = 8, groupSpace = 12; // around the file dialog, and between its groups
static constexpr int placeRadius = 12; // of the rows in its list of places, until one is chosen
static constexpr int placeIcon = 20; // in its list of places
static constexpr int cardPageSpace = 16; // beside the cards of a settings page
static constexpr int cardTitleStart = 6, pageTextStart = 9; // where the text starts: on a card as in theme.qss.in, and on a page without cards
static constexpr int dolphinSpace = 8; // between and around the parts of Dolphin, as in theme.qss.in
static constexpr int fileRadius = 8; // the same when hovered and selected
static constexpr int titleHeight = 36, titleMargin = 14, titleTextStart = 6; // of its columns; the margin leaves room for the arrow
static constexpr int toolbarSize = buttonSize + 2 * dolphinSpace;
static constexpr int arkRadius = 14; // of the buttons in its toolbar, at rest
static constexpr int menuSpace = 6, menuRadius = 16, menuGap = 2; // around the entries of a menu, and between its groups
static constexpr int shortPath = 120; // Dolphin's path bar in a narrow window
static constexpr int zoomButton = 32; // in Dolphin's view menu
static constexpr int submenuGap = 4; // between a menu and the one it opens
static constexpr int menuIcon = 20, menuIconStart = 12, menuTextStart = 44, menuTextEnd = 16; // as the padding in ark/theme.qss.in
static constexpr int pageTileWidth = 92, pageTileHeight = 76, pageIcon = 28; // in the sidebar of a settings window
static constexpr int tabTitleHeight = 44; // the name of a tab above its page in a settings window, as in theme.qss.in
static constexpr int lowScreen = 800; // on a lower one the pages with tabs in a settings window scroll
static constexpr int propertiesWidth = 560, propertiesHeight = 750, propertiesPadding = 24, propertiesName = 116; // Dolphin's Properties window, as in Wayfinder
static constexpr int moreButton = 24; // at the end of its toolbar when it is too narrow, as in theme.qss.in

// ── Volume Control ───────────────────────────────────────────────────────────

/// The row a widget belongs to. Null in every other app.
inline QWidget *cardOf(QWidget *widget) {
    for (; widget; widget = widget->parentWidget())
        if (widget->inherits("StreamWidget") || widget->inherits("DeviceWidget") || widget->inherits("CardWidget")) return widget;
    return nullptr;
}

// ── File dialog ──────────────────────────────────────────────────────────────

/// KDE's open or save dialog around a widget. Null in every other window.
inline QWidget *fileDialogOf(QWidget *widget) {
    while (widget && !widget->inherits("KFileWidget")) widget = widget->parentWidget();
    return widget;
}

// ── Dolphin ──────────────────────────────────────────────────────────────────

/// Dolphin asks for some sizes and shapes without telling which widget they are for.
inline bool inDolphin() {
    static const bool is = QFileInfo(QCoreApplication::applicationFilePath()).fileName() == "dolphin";
    return is;
}

/// Ark's window has the same class name as those of many other apps.
inline bool inArk() {
    static const bool is = QFileInfo(QCoreApplication::applicationFilePath()).fileName() == "ark";
    return is;
}

/// Konsole's window has a class name of its own, but its settings and menus do not.
inline bool inKonsole() {
    static const bool is = QFileInfo(QCoreApplication::applicationFilePath()).fileName() == "konsole";
    return is;
}

/// Haruna's window is Qt Quick.
inline bool inHaruna() {
    static const bool is = QFileInfo(QCoreApplication::applicationFilePath()).fileName() == "haruna";
    return is;
}

/// Info Center is System Settings under another name, so the file of the program does not tell them apart.
inline bool inInfoCenter() { return QCoreApplication::applicationName() == "kinfocenter"; }

/// These apps have menus with a card around every group. See paintMenu.
inline bool hasCardMenus() { return inArk() || inDolphin() || inKonsole(); }

/// Dolphin's window with the properties of files.
inline bool isProperties(const QWidget *widget) { return inDolphin() && widget->inherits("KPropertiesDialog"); }

/// The files and the column titles are not widgets. They are drawn on the one that is in this class.
inline bool isFileArea(const QWidget *widget) {
    return widget && widget->parentWidget() && widget->parentWidget()->inherits("KItemListContainerViewport");
}

// ── Haruna ───────────────────────────────────────────────────────────────────

/// Haruna sets the colour scheme and style from its own settings, also at its start. They stay saved for the
/// normal Haruna, but here the skin's come back right after.
class LookKeeper : public QObject {
public:
    LookKeeper() : QObject(qApp) { qApp->installEventFilter(this); }

    /// Qt deletes the old style when an app sets another one.
    void watch(QStyle *own) {
        connect(own, &QObject::destroyed, this, [] {
            if (QCoreApplication::closingDown()) return;
            QTimer::singleShot(0, qApp, [] {
                QApplication::setStyle("Katerial");
                theme()->apply();
            });
        });
    }

    bool eventFilter(QObject *object, QEvent *event) override {
        if (object == qApp && event->type() == QEvent::DynamicPropertyChange && !busy
            && static_cast<QDynamicPropertyChangeEvent *>(event)->propertyName() == "KDE_COLOR_SCHEME_PATH") {
            busy = true; // our own change comes through here too
            QTimer::singleShot(0, this, [this] {
                theme()->applyColours();
                busy = false;
            });
        }
        return false;
    }

private:
    bool busy = false;
};

// ── Style ────────────────────────────────────────────────────────────────────

class KaterialStyle : public QProxyStyle {
    Q_OBJECT
public:
    KaterialStyle() : QProxyStyle("fusion") {
        // Despite its name, this is the way to change KDE's icon theme for one app.
        // QIcon::setThemeName would skip KDE's code that colours the icons.
        KIconTheme::forceThemeForTests(iconTheme());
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
        theme()->applyColours();
        sheetScheduled = true;
        QTimer::singleShot(0, this, [] {
            theme()->applySheet();
            if (qEnvironmentVariableIsSet("KATERIAL_OPENS_APPS")) leaveAppsAlone();
        });
        watchStart(this);
        if (inHaruna()) {
            static auto *keeper = new LookKeeper;
            keeper->watch(this);
        }
    }

    // Clicking a slider jumps there, as it does in the shell.
    int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget, QStyleHintReturn *data) const override {
        if (hint == SH_Slider_AbsoluteSetButtons) return Qt::LeftButton;
        if (hint == SH_UnderlineShortcut) return QGuiApplication::queryKeyboardModifiers().testFlag(Qt::AltModifier);
        if (hint == SH_DialogButtonLayout) return QDialogButtonBox::GnomeLayout; // the confirming button is last
        if (hint == SH_FormLayoutLabelAlignment) return Qt::AlignLeft | Qt::AlignVCenter;
        return QProxyStyle::styleHint(hint, option, widget, data);
    }

    // File dialog: its list of places draws rows without telling which widget they are in, so the
    // stylesheet cannot reach them. For the tree see joinTreeRow.
    void drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override {
        if (element == PE_PanelItemViewItem && isFileArea(widget)) return paintFile(option, painter);
        if (isPathArrow(element, widget)) return paintPathArrow(element, option, painter, widget);
        if (element == PE_IndicatorTabClose && (inDolphin() || inKonsole())) return paintTabClose(option, painter, widget);
        if (element == PE_PanelStatusBar && widget && widget->inherits("DolphinStatusBar")) return;
        if (element == PE_FrameLineEdit && widget && widget->inherits("Search::ChipBase")) {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing);
            painter->fillPath(roundedRect(option->rect, 8), (*theme())("secondary_container"));
            return painter->restore();
        }
        if (element == PE_FrameFocusRect && isFileArea(widget)) return paintFileFocus(option, painter);
        if (hasCardMenus() && (element == PE_IndicatorItemViewItemCheck || (element == PE_IndicatorCheckBox && qobject_cast<const QGroupBox *>(widget)))) return paintTick(option, painter);
        if (inArk() && paintArchiveRow(element, option, painter, widget)) return;
        if (element == PE_PanelItemViewRow && inInfoCenter() && isSettingsPage(widget)) return paintWholeRow(option, painter, widget);
        if (element == PE_PanelItemViewRow && widget && widget->inherits("KDirOperatorDetailView")) return joinTreeRow(option, painter, widget);
        const auto *item = element == PE_PanelItemViewItem ? qstyleoption_cast<const QStyleOptionViewItem *>(option) : nullptr;
        if (!item || widget || !item->widget || !item->widget->inherits("KFilePlacesView")) return QProxyStyle::drawPrimitive(element, option, painter, widget);
        const bool selected = item->state.testFlag(State_Selected);
        // The pills fade with the choice and the mouse. The rows have no widgets of their own, so the
        // view's viewport keeps the values, one for each row, found by where it is.
        auto *view = qobject_cast<QAbstractScrollArea *>(const_cast<QWidget *>(item->widget));
        Animator *animator = Animator::of(view ? view->viewport() : const_cast<QWidget *>(item->widget));
        const QString place = QString::number(item->rect.top());
        const qreal chosen = animator->to("s" + place, selected ? 1 : 0, effects), hovered = animator->to("h" + place, item->state.testFlag(State_MouseOver) ? 1 : 0, effects);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        // Rounder while chosen: a smaller radius at rest and under the mouse, which grows into a full pill
        const qreal full = item->rect.height() / 2.0;
        const QPainterPath pill = roundedRect(item->rect, placeRadius + (full - placeRadius) * chosen);
        painter->setOpacity(painter->opacity() * hovered * (1 - chosen));
        painter->fillPath(pill, (*theme())("surface_container_high"));
        painter->restore();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->setOpacity(painter->opacity() * chosen);
        painter->fillPath(pill, (*theme())("secondary_container"));
        painter->restore();
        // KDE places the icon, the name and the eject button in this same row next, 4px apart and 4px from
        // the edges. That is too tight for a pill, and it has no setting. The row is KDE's own copy, and it
        // restores the painter after each row. The name always starts at the same place, hence the shift.
        QRect &row = const_cast<QStyleOption *>(option)->rect;
        if (item->direction == Qt::RightToLeft) return row.adjust(4, 0, -2, 0);
        row.adjust(-4, 0, -9, 0);
        painter->translate(6, 0);
    }

    void drawControl(ControlElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override {
        if (element == CE_MenuItem && inDolphin() && widget && !qobject_cast<const QMenu *>(widget)) return paintZoomRow(option, painter, widget);
        if (element == CE_Header && inDolphin() && (!widget || isFileArea(widget))) return paintColumnTitle(option, painter); // no widget while it is dragged
        if (element == CE_RubberBand && inDolphin()) return paintSelectionBox(option, painter);
        QProxyStyle::drawControl(element, option, painter, widget);
    }

    // File dialog: KDE makes the icons in its list of places as large as fits, up to 64px. This leaves no
    // room for that, so they get the smallest size. A size that the user chose there is not affected.
    QSize sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &size, const QWidget *widget) const override {
        if (type == CT_HeaderSection && !widget && inDolphin()) return { size.width(), titleHeight };
        const QSize result = QProxyStyle::sizeFromContents(type, option, size, widget);
        const auto *item = type == CT_ItemViewItem ? qstyleoption_cast<const QStyleOptionViewItem *>(option) : nullptr;
        const bool measures = item && !item->widget && widget && widget->inherits("KFilePlacesView"); // real rows name their widget
        return measures ? result + QSize(0, QWIDGETSIZE_MAX) : result;
    }

    int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override {
        if (metric == PM_SmallIconSize && !option && !widget && places) return placeIcon; // the smallest size
        if (metric == PM_SplitterWidth && widget && widget->inherits("DolphinStatusBar")) return 1; // the text gets its margins from it
        if ((metric == PM_TabCloseIndicatorWidth || metric == PM_TabCloseIndicatorHeight) && inDolphin()) return metric == PM_TabCloseIndicatorWidth ? 24 : 24 + dolphinSpace; // see paintTabClose
        if (metric == PM_HeaderMargin && !widget && inDolphin()) return titleMargin;
        if (metric == PM_ToolBarExtensionExtent && hasCardMenus() && isMainToolbar(widget)) return buttonSize; // as its own three dots
        if (metric == PM_ToolBarExtensionExtent && (hasCardMenus() || fileDialogOf(const_cast<QWidget *>(widget)))) return moreButton;
        return QProxyStyle::pixelMetric(metric, option, widget);
    }

    // Ark: the icon in a chosen row keeps its colour. Qt would mix it with the row's.
    QPixmap generatedIconPixmap(QIcon::Mode mode, const QPixmap &pixmap, const QStyleOption *option) const override {
        return mode == QIcon::Selected && inArk() ? pixmap : QProxyStyle::generatedIconPixmap(mode, pixmap, option);
    }

    void polish(QWidget *widget) override {
        QProxyStyle::polish(widget);
        if (widget->property("katerial").toBool()) return;
        if (isTerminal(widget) || isFontSample(widget)) {
            keepFont(widget); // the stylesheet comes after this
            widget->installEventFilter(this); // see eventFilter
            if (isTerminal(widget)) return;
        }
        if (widget->inherits("KDEPrivate::KUrlNavigatorButtonBase")) { // draw themselves, with arrows
            if (widget->inherits("KDEPrivate::KUrlNavigatorButton")) widget->installEventFilter(this); // see paintCrumb
            return;
        }
        if (widget->inherits("KFilePlacesView")) places = widget; // see pixelMetric
        if (isPathText(widget)) {
            static_cast<QComboBox *>(widget)->setAccessibleName(QCoreApplication::translate("KFileWidget", "Location"));
            widget->installEventFilter(this);
        }
        if (widget->inherits("KFileWidget")) {
            widget->installEventFilter(this); // see arrangeFileDialog
            return;
        }
        if (isPathHalf(widget)) {
            static_cast<QSplitter *>(widget->parentWidget())->setHandleWidth(dolphinSpace);
            widget->setContentsMargins(0, 0, 0, 0);
            widget->installEventFilter(this); // see eventFilter
            return;
        }
        if (hasCardMenus()) { // their settings windows
            if (widget->inherits("KPageDialog") && !isProperties(widget) && widget->layout()) {
                widget->layout()->setContentsMargins(groupSpace, groupSpace, groupSpace, groupSpace);
                widget->installEventFilter(this); // see widenForTabs
            }
            if (auto *pages = qobject_cast<QListView *>(widget); pages && widget->inherits("KDEPrivate::KPageListView"))
                QTimer::singleShot(0, pages, [this, pages] { // KDE sets its own delegate after this
                    arrangePages(pages);
                    pages->viewport()->installEventFilter(this); // see paintChosenPage
                });
        }
        if (auto *radio = qobject_cast<QRadioButton *>(widget); radio && inDolphin() && radio->text().isEmpty())
            radio->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed); // the start folder's: else the folder is far away from it
        if (isProperties(widget)) {
            widget->installEventFilter(this); // its tabs are not there yet, see eventFilter
            return;
        }
        if (widget->inherits("Baloo::FileMetaDataWidget") && (isProperties(widget->window()) || isInPanel(widget))) widget->installEventFilter(this); // see arrangeDetails
        if (inArk()) {
            if (qobject_cast<QMainWindow *>(widget)) widget->setContentsMargins(dolphinSpace, 0, dolphinSpace, dolphinSpace);
            if (isMainToolbar(widget)) widget->installEventFilter(this); // see eventFilter
            if (auto *tree = qobject_cast<QTreeView *>(widget); tree && widget->inherits("ArchiveView")) { // moves the pixels, but the ends of a row stay
                connect(tree->horizontalScrollBar(), &QScrollBar::valueChanged, tree->viewport(), qOverload<>(&QWidget::update), Qt::UniqueConnection);
                for (QWidget *part = widget->parentWidget(); part; part = part->parentWidget()) { // space between messages, search, files and comment
                    if (auto *splitter = qobject_cast<QSplitter *>(part)) splitter->setHandleWidth(dolphinSpace);
                    else if (auto *column = qobject_cast<QVBoxLayout *>(part->layout())) {
                        column->setSpacing(dolphinSpace);
                        break;
                    }
                }
            }
            if (widget->inherits("KMessageWidget") || widget->inherits("WelcomeView")) widget->installEventFilter(this); // see eventFilter
            if (widget->inherits("KDirOperator") && widget->screen()->availableGeometry().height() >= 600) widget->setMinimumHeight(230); // else its window for adding files shows only three
        }
        if (inDolphin()) {
            if (qobject_cast<QSplitter *>(widget) && isMainToolbar(widget->parentWidget())) widget->setMinimumWidth(shortPath); // else the buttons after it are hidden early
            if (widget->inherits("DolphinMainWindow")) {
                widget->setContentsMargins(dolphinSpace, 0, dolphinSpace, dolphinSpace);
                widenPlaces(static_cast<QMainWindow *>(widget));
            }
            if (isMainToolbar(widget)) widget->installEventFilter(this); // see eventFilter
            if (widget->inherits("DolphinView")) {
                widget->setAttribute(Qt::WA_StyledBackground);
                widget->layout()->setContentsMargins(dolphinSpace, dolphinSpace, dolphinSpace, dolphinSpace);
            }
            if (auto *files = qobject_cast<QGraphicsView *>(widget); files && widget->inherits("KItemListContainerViewport") && !widget->property("katerialFiles").toBool()) {
                widget->setProperty("katerialFiles", true);
                files->scene()->setStyle(new FilesStyle); // the scene deletes it
            }
            if (widget->inherits("DolphinViewContainer")) static_cast<QGridLayout *>(widget->layout())->setVerticalSpacing(dolphinSpace); // between search, selection and files
            if (widget->inherits("DolphinStatusBar")) {
                widget->installEventFilter(this); // see placeStatus
                // Dolphin makes the text as high as the zoom slider, which is higher in a split view or tab that is opened later.
                if (auto *text = widget->findChild<QLabel *>()) text->setFixedHeight(qMax(30, text->fontMetrics().height()));
            }
            if (widget->inherits("StatusBarSpaceInfo")) widget->setFixedHeight(36); // as high as the zoom slider, for the same reason
            if (widget->inherits("KCapacityBar") && widget->parentWidget() && widget->parentWidget()->inherits("StatusBarSpaceInfo")) widget->installEventFilter(this); // see paintSpace
            if (widget->inherits("FoldersTabsSettingsPage")) QTimer::singleShot(0, widget, [widget] { makeTabScrollable(widget); }); // it can't move while being shown
            if (widget->inherits("SelectionMode::BottomBarContentsContainer") && widget->layout()) widget->layout()->setSpacing(dolphinSpace);
            if (isSelectionBar(widget) || panelSpace(widget) > 0) {
                widget->setAttribute(Qt::WA_StyledBackground);
                widget->installEventFilter(this);
                arrangeCard(widget);
            }
            if (isPathLine(widget)) widget->installEventFilter(this); // see eventFilter
            if (widget->inherits("DolphinTabPageSplitter")) static_cast<QSplitter *>(widget)->setHandleWidth(dolphinSpace);
        }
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
        if (auto *splitter = qobject_cast<QSplitter *>(widget); splitter && inInfoCenter()) { // USB Devices
            splitter->setHandleWidth(pageMargin);
            QTimer::singleShot(0, splitter, [splitter] { // it is not in its page yet. Padding of its own would shift it in right-to-left languages.
                if (auto *page = splitter->parentWidget(); page && page->layout() && isSettingsPage(page)) page->layout()->setContentsMargins(pageMargin, 4, pageMargin, pageMargin);
            });
        }
        if (qobject_cast<QDialogButtonBox *>(widget)) {
            widget->installEventFilter(this); // see arrangeActions
            return;
        }
        if (isLanguageWindow(widget)) {
            arrangeLanguages(widget);
            widget->installEventFilter(this); // a fallback language was added, see eventFilter
            return;
        }
        if (isMessage(widget)) {
            widget->setProperty("katerialDialog", true); // for the stylesheet
            widget->installEventFilter(this); // it is still empty now, see eventFilter
            return;
        }
        if (widget->inherits("KMessageDialog")) {
            widget->setProperty("katerialDialog", true);
            arrangeMessage(widget, true);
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
            if (isZoomButton(button)) button->setFixedSize(zoomButton, zoomButton); // Dolphin wants them as high as its text
        } else if (auto *tabs = qobject_cast<QTabWidget *>(widget)) {
            if (inKonsole() && !isTerminalTabs(tabs)) tabs->setDocumentMode(false); // in its settings: else they are as wide as the window
            if (!tabs->inherits("DolphinTabWidget") && !isTerminalTabs(tabs)) watchPages(tabs); // folders and terminals open at once
        } else if (auto *spin = qobject_cast<QAbstractSpinBox *>(widget)) {
            const auto *date = qobject_cast<QDateTimeEdit *>(spin);
            if (!date || !date->calendarPopup()) spin->setButtonSymbols(QAbstractSpinBox::NoButtons); // arrow keys and scrolling still work
            return;
        } else if (auto *menu = qobject_cast<QMenu *>(widget)) {
            makeTranslucent(menu);
            if (hasCardMenus() && !menu->property("katerialMenu").toBool()) {
                menu->setProperty("katerialMenu", true); // fitMenu makes Qt come here again
                connect(menu, &QMenu::aboutToShow, menu, [menu] {
                    spaceSubmenu(menu);
                    fitMenu(menu);
                });
            }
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
        if (isTerminal(widget) || isFontSample(widget)) return event->type() == QEvent::FontChange && !keepFont(widget);
        if (auto *menu = qobject_cast<QMenu *>(widget); menu && event->type() == QEvent::Show && hasCardMenus()) nameCopies(menu);
        if (event->type() == QEvent::Paint && widget->parentWidget() && widget->parentWidget()->inherits("KDEPrivate::KPageListView")) {
            paintChosenPage(static_cast<QListView *>(widget->parentWidget())); // the view adds its pages
            return false;
        }
        if (isProperties(widget)) {
            if (event->type() == QEvent::Show) arrangeProperties(widget);
            return false;
        }
        if (hasCardMenus() && widget->inherits("KPageDialog")) {
            if (event->type() == QEvent::Show) QTimer::singleShot(0, widget, [widget] { // its pages get their width at the same moment
                if (widget->screen()->availableGeometry().height() < lowScreen)
                    for (auto *tabs : widget->findChildren<QTabWidget *>()) {
                        if (auto *around = qobject_cast<QBoxLayout *>(tabs->parentWidget()->layout())) around->setStretchFactor(tabs, 100); // over the empty space below it
                        for (int index = 0; index < tabs->count(); ++index)
                            if (!qobject_cast<QScrollArea *>(tabs->widget(index))) makeTabScrollable(tabs->widget(index));
                    }
                spaceCards(widget);
                for (auto *pages : widget->findChildren<QStackedWidget *>()) // KDE adds a page when it is first opened
                    connect(pages, &QStackedWidget::currentChanged, widget, [widget] { spaceCards(widget); });
                widenForTabs(widget);
            });
            return false;
        }
        if (widget->inherits("Baloo::FileMetaDataWidget")) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeDetails(widget);
            return false;
        }
        if (widget->inherits("ConnectionStatusWidget")) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeStatus(widget);
            return false;
        }
        if (auto *actions = qobject_cast<QDialogButtonBox *>(widget)) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeActions(actions);
            return false;
        }
        if (widget->inherits("KDEPrivate::KUrlNavigatorButton")) {
            if (event->type() == QEvent::Paint) paintCrumb(widget); // KDE adds the text and the arrow
            return false;
        }
        if (isPathText(widget)) { // the path became text or chips: only text is a field, which needs room for its label
            if (event->type() == QEvent::Show || event->type() == QEvent::Hide) {
                QWidget *bar = widget->parentWidget();
                bar->setProperty("katerialText", event->type() == QEvent::Show);
                bar->style()->unpolish(bar);
                bar->style()->polish(bar);
            }
        }
        if (isMessage(widget)) {
            if (event->type() == QEvent::Show && !widget->property("katerialMessage").toBool()) {
                arrangeMessage(widget, true);
                if (widget->property("katerialMessage").toBool()) fitMessage(widget);
            }
            return false;
        }
        if (widget->inherits("KFileWidget")) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) arrangeFileDialog(widget);
            return false;
        }
        if (hasCardMenus() && widget->objectName() == "qt_toolbar_ext_button" && isMainToolbar(widget->parentWidget()) && opensHiddenButtons(event)) {
            if (event->type() != QEvent::MouseButtonRelease && event->type() != QEvent::KeyRelease) showHiddenButtons(static_cast<QToolButton *>(widget));
            return true;
        }
        if (isMainToolbar(widget)) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest) {
                // 8px above and below its buttons, which Qt puts in the middle. A margin would be the same on all four sides.
                const bool wide = static_cast<QToolBar *>(widget)->orientation() == Qt::Horizontal;
                widget->setMinimumSize(wide ? 0 : toolbarSize, wide ? toolbarSize : 0);
            }
            return false;
        }
        if (widget->inherits("WelcomeView")) {
            // Ark adds 6 or 2 to the size of the font in points, but a stylesheet's font has none, so its titles become tiny.
            if (event->type() == QEvent::Show || event->type() == QEvent::FontChange)
                QTimer::singleShot(0, widget, [widget] {
                    for (const char *name : { "labelTitle", "labelRecentFiles", "labelHelp" })
                        if (auto *title = widget->findChild<QLabel *>(name)) title->style()->unpolish(title), title->style()->polish(title);
                });
            return false;
        }
        if (isLanguageWindow(widget)) {
            if (event->type() == QEvent::LayoutRequest) arrangeLanguages(widget);
            return false;
        }
        if (inArk() && widget->inherits("KMessageWidget")) {
            if (event->type() == QEvent::Paint) paintMessage(widget);
            return event->type() == QEvent::Paint;
        }
        if (widget->inherits("DolphinStatusBar")) {
            const bool small = widget->parentWidget() && widget->parentWidget()->layout() && widget->parentWidget()->layout()->indexOf(widget) < 0;
            if (small && (event->type() == QEvent::Move || event->type() == QEvent::Resize)) placeStatus(widget);
            if (event->type() != QEvent::Paint) return false;
            if (small) paintStatusPill(widget);
            return true;
        }
        if (isSelectionBar(widget) || panelSpace(widget) > 0) {
            if (event->type() == QEvent::Show || event->type() == QEvent::LayoutRequest || event->type() == QEvent::PaletteChange) arrangeCard(widget);
            return false;
        }
        if (isPathLine(widget)) { // space instead of a line between the path bar and the files, when that is not in the toolbar
            if (event->type() == QEvent::Show)
                if (auto *files = widget->parentWidget()->findChild<QSplitter *>(QString(), Qt::FindDirectChildrenOnly)) files->setContentsMargins(0, dolphinSpace - 1, 0, 0);
            return event->type() == QEvent::Paint;
        }
        if (isPathHalf(widget)) { // Dolphin moves a path bar inwards while the view is split, away from the edge of its files
            if (event->type() == QEvent::ContentsRectChange) widget->setContentsMargins(0, 0, 0, 0);
            return false;
        }
        if (widget->inherits("KWin::KWinTabBoxConfigForm")) {
            if (event->type() == QEvent::Show) // the hidden tab too, as it decides the width as well
                for (QWidget *page : widget->parentWidget()->findChildren<QWidget *>(widget->objectName())) stackCards(page);
            return false;
        }
        switch (event->type()) {
        case QEvent::Paint:
            if (auto *button = qobject_cast<QToolButton *>(widget); button && isMainToolbar(button->parentWidget())) fitToolButton(button);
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
    /// Dolphin's files get the app's style through this one, because Qt's stylesheet code drops the arrows
    /// that fold out a folder: it expects them with other details than Dolphin gives.
    class FilesStyle : public QCommonStyle {
    public:
        void drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override {
            if (element == PE_IndicatorBranch) return paintFoldArrow(option, painter);
            QApplication::style()->drawPrimitive(element, option, painter, widget);
        }
        void drawControl(ControlElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const override { QApplication::style()->drawControl(element, option, painter, widget); }
        void drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget) const override { QApplication::style()->drawComplexControl(control, option, painter, widget); }
        QSize sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &size, const QWidget *widget) const override { return QApplication::style()->sizeFromContents(type, option, size, widget); }
        int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override { return QApplication::style()->pixelMetric(metric, option, widget); }
        int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget, QStyleHintReturn *data) const override { return QApplication::style()->styleHint(hint, option, widget, data); }
    };

    bool sheetScheduled = false;
    QList<std::pair<QWidget *, QPixmap>> before; // windows in the old colours
    QPointer<QWidget> settledPage; // the page on screen once a tab change is over
    QPointer<QWidget> places; // the file dialog's list of places, while there is one

    // ── Set-up ───────────────────────────────────────────────────────────────

    // A file manager opens other apps all day, and they must not get the skin. This runs after KDE has looked
    // at the style for the last time. The XDG folders stay: the app reads icons and settings from them again later.
    static void leaveAppsAlone() {
        restoreVariables({ "QT_PLUGIN_PATH", "QT_STYLE_OVERRIDE", "QT_QPA_PLATFORMTHEME", "QT_QUICK_CONTROLS_STYLE", "QML_IMPORT_PATH", "KDE_KIRIGAMI_FORMS_STYLE" });
        for (const char *name : { "KATERIAL_VIEW", "KATERIAL_HIGHLIGHT", "KATERIAL_OPENS_APPS" }) qunsetenv(name);
        if (!inKonsole()) return;
        // A terminal shows its variables to everything that runs in it. KDE has read the skin's settings by now, but it still looks
        // for icons in XDG_DATA_DIRS. For other programs that is only one more folder, with icon themes that they do not use.
        restoreVariables({ "XDG_CONFIG_DIRS" });
        for (const QString &name : QProcessEnvironment::systemEnvironment().keys())
            if (name.startsWith("KATERIAL_")) qunsetenv(name.toLatin1().constData());
    }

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
        return isSelectionButton(widget) || qobject_cast<QTabBar *>(widget) || qobject_cast<QSlider *>(widget) || qobject_cast<QCheckBox *>(widget)
            || qobject_cast<QProgressBar *>(widget) || qobject_cast<QPushButton *>(widget) || qobject_cast<QRadioButton *>(widget)
            || (widget->objectName() == "nameLabel" && !widget->inherits("ElidingLabel") && cardOf(widget));
    }

    /// The terminal in Konsole and in Dolphin's panel. Everything inside it belongs to the user's profile.
    static bool isTerminal(const QWidget *widget) { return widget->inherits("Konsole::TerminalDisplay"); }

    /// Konsole's tabs, and the bar with their names. Konsole paints the colours that people give to tabs itself, so the bar only
    /// gets a stylesheet.
    static bool isTerminalTabs(const QWidget *widget) { return widget->inherits("Konsole::TabbedViewContainer") || widget->inherits("Konsole::DetachableTabBar"); }

    /// The text in Konsole's window for choosing a font, which shows that font.
    static bool isFontSample(const QWidget *widget) { return inKonsole() && widget->inherits("QTextEdit") && widget->window()->inherits("Konsole::FontDialog"); }

    /// The stylesheet's font also reaches the terminal, which has the letters of its profile in place. The stylesheet has sizes in
    /// pixels and a profile has them in points, so this tells them apart. False when the profile's font had to be put back.
    static bool keepFont(QWidget *terminal) {
        const QVariant own = terminal->property("katerialFont");
        if (terminal->font().pixelSize() < 0) return terminal->setProperty("katerialFont", terminal->font()), true;
        if (!own.isValid()) return true;
        terminal->setFont(own.value<QFont>());
        return false;
    }

    // Lets the stylesheet's rounded popup corners show what is behind them.
    static void makeTranslucent(QWidget *window) {
        window->setWindowFlags(window->windowFlags() | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
        window->setAttribute(Qt::WA_TranslucentBackground);
    }

    /// Cancel, Apply, OK: Qt would put Apply before Cancel.
    static void arrangeActions(QDialogButtonBox *box) {
        auto *row = qobject_cast<QBoxLayout *>(box->layout());
        if (row && inInfoCenter() && isSettingsPage(box)) box->setContentsMargins(pageMargin, 0, pageMargin, pageMargin); // in line with the cards
        QPushButton *apply = box->button(QDialogButtonBox::Apply), *cancel = box->button(QDialogButtonBox::Cancel);
        if (!row || !apply || !cancel || row->indexOf(apply) > row->indexOf(cancel)) return;
        row->removeWidget(apply);
        row->insertWidget(row->indexOf(cancel) + 1, apply);
        QWidget::setTabOrder(cancel, apply);
        if (QPushButton *ok = box->button(QDialogButtonBox::Ok)) QWidget::setTabOrder(apply, ok);
    }

    /// The combo box in the path bar, which holds the path while it is text.
    static bool isPathText(const QWidget *widget) {
        return qobject_cast<const QComboBox *>(widget) && widget->parentWidget() && widget->parentWidget()->inherits("KUrlNavigator");
    }

    /// Ark only selects the name. This shows the whole row as chosen or under the mouse, in one shape as wide as the
    /// columns, or as the list when they do not fit. Qt asks for the row in parts, and for the current row without its widget.
    static bool paintArchiveRow(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) {
        const bool isFocus = element == PE_FrameFocusRect;
        const auto *tree = qobject_cast<const QTreeView *>(isFocus && !widget ? option->styleObject : widget);
        if (!tree || !tree->inherits("ArchiveView")) return false;
        if (element == PE_IndicatorBranch) return paintFoldArrow(option, painter), true;
        if (element != PE_PanelItemViewRow && !isFocus) return false;
        const QHeaderView *columns = tree->header();
        const int start = columns->offset(), width = tree->viewport()->width(); // in Arabic the columns start at the right
        const int left = tree->isRightToLeft() ? qMax(0, width - columns->length() + start) : 0;
        const int right = tree->isRightToLeft() ? width : qMin(width, columns->length() - start);
        const QRectF row(left, option->rect.top() + 1, right - left, option->rect.height() - 2);
        const QModelIndex index = tree->indexAt(row.center().toPoint()).siblingAtColumn(0);
        const bool selected = index.isValid() && tree->selectionModel()->isSelected(index);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        if (isFocus) { // where the arrow keys start from: clear enough without a line when it is the only chosen row
            const bool several = tree->selectionModel()->selectedRows().size() > 1;
            if (!selected || several)
                painter->strokePath(roundedRect(row.adjusted(0.5, 0.5, -0.5, -0.5), fileRadius), QPen((*theme())(selected ? "primary" : "outline_variant"), 1));
        } else if (selected || option->state.testFlag(State_MouseOver)) {
            painter->setClipRect(option->rect, Qt::IntersectClip);
            painter->fillPath(roundedRect(row, fileRadius), (*theme())(selected ? "secondary_container" : "surface_container_high"));
        }
        painter->restore();
        return true;
    }

    /// The stylesheet rounds the space before a name in the tree on its own. This closes the gap between the two.
    static void joinTreeRow(const QStyleOption *option, QPainter *painter, const QWidget *widget) {
        const auto *tree = qobject_cast<const QTreeView *>(widget);
        const bool selected = option->state.testFlag(State_Selected);
        if (!tree || (!selected && !option->state.testFlag(State_MouseOver))) return;
        const QRect name = tree->visualRect(tree->indexAt(option->rect.center()).siblingAtColumn(0)), space = option->rect;
        const bool mirror = widget->layoutDirection() == Qt::RightToLeft;
        if (mirror ? space.left() != name.right() + 1 : name.left() != space.right() + 1) return; // not that space
        const int half = space.width() / 2;
        painter->fillRect(mirror ? space.adjusted(-half, 0, -half, 0) : space.adjusted(half, 0, half, 0),
                          (*theme())(selected ? "secondary_container" : "surface_container_high"));
    }

    /// Info Center's USB devices: one shape as wide as the list. Qt asks for the row in parts, and each paints its piece.
    static void paintWholeRow(const QStyleOption *option, QPainter *painter, const QWidget *widget) {
        const auto *tree = qobject_cast<const QTreeView *>(widget);
        if (!tree) return;
        const bool selected = tree->selectionModel()->isSelected(tree->indexAt(option->rect.center())); // the state only tells it for some parts
        if (!selected && !option->state.testFlag(State_MouseOver)) return;
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->setClipRect(option->rect, Qt::IntersectClip);
        painter->fillPath(roundedRect(QRect(tree->header()->sectionViewportPosition(0), option->rect.top(), tree->header()->sectionSize(0), option->rect.height()), fileRadius), (*theme())(selected ? "secondary_container" : "surface_container_high"));
        painter->restore();
    }

    static bool hasPath(const QWidget *widget) {
        const QList<QWidget *> children = widget->findChildren<QWidget *>(Qt::FindDirectChildrenOnly);
        return std::any_of(children.begin(), children.end(), [](const QWidget *child) { return child->inherits("KUrlNavigator"); });
    }

    /// Dolphin: the first time, its list of places is as wide as the names that KDE has found by then. This is wide enough
    /// for the usual ones. Later, Dolphin has the width that the user left it with.
    static void widenPlaces(QMainWindow *window) {
        static constexpr int letters = 28;
        const auto isSaved = [](const KSharedConfigPtr &file, const char *group) { return file->group(group).hasKey("State"); };
        if (isSaved(KSharedConfig::openStateConfig(), "State") || isSaved(KSharedConfig::openConfig(), "MainWindow")) return;
        QTimer::singleShot(0, window, [window] {
            auto *places = window->findChild<QDockWidget *>("placesDock");
            if (places && places->isVisible()) window->resizeDocks({ places }, { places->fontMetrics().averageCharWidth() * letters }, Qt::Horizontal);
        });
    }

    /// Dolphin: the part of the toolbar with the path of one half of a split view.
    static bool isPathHalf(const QWidget *widget) {
        return inDolphin() && qobject_cast<const QSplitter *>(widget->parentWidget()) && hasPath(widget);
    }

    /// Dolphin: puts the small status text inside the card with the files. Dolphin puts it in its corner, so it is moved once each time.
    static void placeStatus(QWidget *status) {
        const bool mirror = status->isRightToLeft();
        const int edge = status->parentWidget()->width();
        if (mirror ? status->geometry().right() + 1 < edge : status->x() != 0) return;
        status->move(mirror ? edge - dolphinSpace - status->width() : dolphinSpace, status->y() - dolphinSpace);
    }

    static void paintStatusPill(QWidget *status) {
        const auto *text = status->findChild<QLabel *>();
        if (!text || text->text().isEmpty()) return;
        const QRectF pill(0, 0, status->width(), status->minimumHeight());
        QPainter painter(status);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(pill, pill.height() / 2), (*theme())("surface_container_high"));
    }

    /// Dolphin: the bars above and below the files in selection mode, and the text in the first one.
    static bool isSelectionBar(const QWidget *widget) {
        const auto isBar = [](const QWidget *bar) { return bar && (bar->inherits("SelectionMode::TopBar") || bar->inherits("SelectionMode::BottomBar")); };
        if (isBar(widget)) return true;
        if (!qobject_cast<const QLabel *>(widget)) return false;
        while (widget && !isBar(widget)) widget = widget->parentWidget();
        return widget;
    }

    /// Most buttons below the files in selection mode are tool buttons. They are painted as in the toolbar.
    static bool isSelectionButton(const QWidget *widget) {
        return qobject_cast<const QToolButton *>(widget) && widget->parentWidget() && widget->parentWidget()->inherits("SelectionMode::BottomBarContentsContainer");
    }

    /// The space inside Dolphin's side panels that are cards. 0 for other widgets.
    static int panelSpace(const QWidget *widget) {
        return widget->inherits("InformationPanel") ? 16 : widget->inherits("FoldersPanel") ? dolphinSpace : 0;
    }

    /// Dolphin fills its selection bars with a colour of its own, again after every change of colours, and makes the panels'
    /// layouts when they are first shown.
    static void arrangeCard(QWidget *card) {
        const int space = panelSpace(card);
        if (space == 0 && card->autoFillBackground()) card->setAutoFillBackground(false);
        const QMargins margins(space, space, space, space);
        if (space > 0 && card->layout() && card->layout()->contentsMargins() != margins) card->layout()->setContentsMargins(margins);
        if (card->inherits("FoldersPanel")) { // no stripes
            QPalette palette;
            palette.setColor(QPalette::AlternateBase, (*theme())("surface_container_low"));
            for (const auto *files : card->findChildren<QGraphicsView *>())
                if (files->scene() && files->scene()->palette().color(QPalette::AlternateBase) != palette.color(QPalette::AlternateBase))
                    files->scene()->setPalette(palette);
        }
    }

    static bool isPathLine(const QWidget *widget) {
        return widget->metaObject() == &QFrame::staticMetaObject && widget->parentWidget() && widget->parentWidget()->inherits("DolphinTabPage");
    }

    static bool isMainToolbar(const QWidget *widget) {
        return qobject_cast<const QToolBar *>(widget) && widget->parentWidget() && (widget->parentWidget()->inherits("DolphinMainWindow") || widget->parentWidget()->inherits("Konsole::MainWindow") || (inArk() && widget->parentWidget()->inherits("KXmlGuiWindow")));
    }

    /// Qt's button at the end of a toolbar that is too narrow. In a main window Qt would unfold a second row below, which
    /// pushes everything down and has another button with three dots in it. A menu shows the same buttons without that.
    static bool opensHiddenButtons(const QEvent *event) {
        switch (event->type()) {
        case QEvent::MouseButtonPress:
        case QEvent::MouseButtonDblClick:
        case QEvent::MouseButtonRelease: return static_cast<const QMouseEvent *>(event)->button() == Qt::LeftButton;
        case QEvent::KeyPress:
        case QEvent::KeyRelease: {
            const int key = static_cast<const QKeyEvent *>(event)->key();
            return key == Qt::Key_Space || key == Qt::Key_Return || key == Qt::Key_Enter || key == Qt::Key_Select;
        }
        default: return false;
        }
    }

    /// KDE makes the app's menu again before every key or mouse press on its button. A key that no button knows opens nothing.
    static QMenu *menuOfHidden(QToolButton *button) {
        QKeyEvent press(QEvent::KeyPress, Qt::Key_F35, Qt::NoModifier);
        QCoreApplication::sendEvent(button, &press);
        return button->menu();
    }

    static void showHiddenButtons(QToolButton *more) {
        const auto *bar = static_cast<QToolBar *>(more->parentWidget());
        auto *menu = new QMenu(more);
        QMenu *appMenu = nullptr;
        for (QAction *action : bar->actions()) {
            auto *button = qobject_cast<QToolButton *>(bar->widgetForAction(action));
            if (!action->isVisible() || !button || button->isVisible()) continue;
            if (action->inherits("KHamburgerMenu")) appMenu = menuOfHidden(button); // it can't be an entry itself
            else menu->addAction(action);
        }
        if (appMenu) {
            emit appMenu->aboutToShow(); // KDE adds its last icons now
            if (!menu->isEmpty()) menu->addSeparator();
            menu->addActions(appMenu->actions());
        }
        connect(menu, &QMenu::aboutToHide, menu, &QObject::deleteLater);
        const int x = more->isRightToLeft() ? 0 : more->width() - menu->sizeHint().width();
        menu->popup(more->mapToGlobal(QPoint(x, more->height())));
    }

    /// The pages in the sidebar of a settings window: an icon above a name. KDE leaves no space between them.
    class PageTiles : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;
        QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override {
            const QFontMetrics metrics(nameFont(option.font));
            const int width = metrics.size(0, index.data().toString()).width();
            return { qMax(pageTileWidth, width + 24), qMax(pageTileHeight, pageIcon + metrics.height() + 28) };
        }
        void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
            const bool selected = option.state.testFlag(State_Selected), hovered = option.state.testFlag(State_MouseOver);
            const QRectF tile(option.rect);
            const QFont font = nameFont(option.font);
            auto *list = static_cast<const QAbstractItemView *>(option.widget);
            const qreal on = Animator::of(list->viewport())->to("page" + QString::number(index.row()), selected ? 1 : 0, effects);
            const QColor content = mix((*theme())("on_surface_variant"), (*theme())("on_secondary_container"), on);
            const int text = QFontMetrics(font).height();
            const qreal top = tile.center().y() - (pageIcon + 6 + text) / 2.0;
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing);
            if (hovered && !selected) painter->fillPath(roundedRect(tile, menuRadius), (*theme())("surface_container_high"));
            const QRectF place(tile.center().x() - pageIcon / 2.0, top, pageIcon, pageIcon);
            const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
            if (const QString symbol = pageSymbols.value((inDolphin() ? "dolphin:" : inKonsole() ? "konsole:" : "") + icon.name()); !symbol.isEmpty()) drawSymbol(*painter, place, symbol, pageIcon, content, on);
            else drawIcon(*painter, place, icon, content);
            painter->setFont(font);
            painter->setPen(content);
            painter->drawText(QRectF(tile.left(), top + pageIcon + 6, tile.width(), text), Qt::AlignCenter, index.data().toString());
            if (option.state.testFlag(State_HasFocus) && option.state.testFlag(State_KeyboardFocusChange)) drawFocus(*painter, roundedRect(tile.adjusted(1, 1, -1, -1), menuRadius));
            painter->restore();
        }
    private:
        static QFont nameFont(QFont font) {
            font.setWeight(QFont::Medium);
            return font;
        }
    };

    /// Behind the pages: the highlight glides to the chosen one. The icon of that page fills meanwhile, see PageTiles.
    static void paintChosenPage(QListView *pages) {
        const QModelIndex chosen = pages->currentIndex();
        if (!chosen.isValid() || !dynamic_cast<PageTiles *>(pages->itemDelegate())) return;
        const qreal row = Animator::of(pages->viewport())->to("chosen", chosen.row(), spatial); // rows, so that scrolling does not move it
        const QRectF tile(pages->visualRect(chosen));
        const qreal step = tile.height() + 2 * pages->spacing();
        QPainter painter(pages->viewport());
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(tile.translated(0, (row - chosen.row()) * step), menuRadius), (*theme())("secondary_container"));
    }

    // ── Dolphin's Properties ─────────────────────────────────────────────────

    /// One line of text that is shortened in the middle, so a long file name keeps its ending.
    class Headline : public QLabel {
    public:
        using QLabel::QLabel;
        QSize minimumSizeHint() const override { return { 0, qMax(32, QLabel::minimumSizeHint().height()) }; }
    protected:
        void paintEvent(QPaintEvent *) override {
            QPainter painter(this);
            painter.setPen((*theme())("on_surface"));
            painter.drawText(contentsRect(), Qt::AlignVCenter | (isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignAbsolute, fontMetrics().elidedText(text(), Qt::ElideMiddle, contentsRect().width()));
        }
    };

    /// As Wayfinder's: the file's name as a headline, tabs with a line under the chosen one, names and values on the left,
    /// the folder in a box with a copy button, and text buttons.
    void arrangeProperties(QWidget *dialog) {
        auto *column = qobject_cast<QBoxLayout *>(dialog->layout());
        auto *tabs = dialog->findChild<QTabWidget *>();
        if (!column || !tabs || dialog->property("katerialProperties").toBool()) return;
        dialog->setProperty("katerialProperties", true);
        column->setContentsMargins(propertiesPadding, propertiesPadding, propertiesPadding, propertiesPadding - dolphinSpace);
        column->setSpacing(dolphinSpace);
        tabs->setDocumentMode(true); // the tabs are as wide as the window
        tabs->tabBar()->setExpanding(true);
        tabs->tabBar()->setUsesScrollButtons(false); // they get shorter instead
        tabs->tabBar()->setElideMode(Qt::ElideRight);
        for (QWidget *line : dialog->findChildren<QWidget *>())
            if (line->inherits("KSeparator")) line->setFixedHeight(9); // 4px above and below it, see theme.qss.in
        if (auto *sums = dialog->findChild<QWidget *>("ChecksumsWidget")) arrangeChecksums(sums);
        for (auto *group : dialog->findChildren<QGroupBox *>()) arrangePermissions(group);
        for (auto *actions : dialog->findChildren<QDialogButtonBox *>()) {
            if (actions->layout()) actions->layout()->setContentsMargins(0, dolphinSpace, 0, 0);
            for (QAbstractButton *button : actions->buttons()) makeTextButton(qobject_cast<QPushButton *>(button));
        }
        if (auto *general = dialog->findChild<QWidget *>("KFilePropsPluginWidget")) arrangeGeneral(general, column);
        for (QWidget *part : dialog->findChildren<QWidget *>()) { // else they measure themselves with KDE's sizes
            part->ensurePolished();
            QEvent change(QEvent::StyleChange); // makes a label apply its new padding
            if (qobject_cast<QLabel *>(part)) QCoreApplication::sendEvent(part, &change);
        }
        const QSize screen = dialog->screen()->availableSize() - QSize(0, 6 * dolphinSpace); // room for a title bar
        const auto measure = [dialog, column, &screen] { // Qt remembers the sizes of all parts until they are told
            for (QWidget *part : dialog->findChildren<QWidget *>()) part->updateGeometry();
            for (QLayout *part : dialog->findChildren<QLayout *>()) part->invalidate();
            dialog->setMinimumSize(qMin(propertiesWidth, screen.width()), 0); // KDE fixed it for its own layout
            return column->minimumSize().height();
        };
        if (measure() > screen.height()) { // a folder on a small screen
            makeGeneralScrollable(dialog->findChild<QWidget *>("KFilePropsPluginWidget"));
            measure();
        }
        column->activate();
        // High enough for the details of a video, so it is the same for every file.
        dialog->resize(dialog->sizeHint().expandedTo({ propertiesWidth, propertiesHeight }).boundedTo(screen));
    }

    /// Around its rows and not around the page, because KDE puts the page itself in a new tab once more.
    static void makeGeneralScrollable(QWidget *general) {
        auto *grid = general ? general->findChild<QGridLayout *>("gridLayout") : nullptr;
        auto *around = general ? qobject_cast<QBoxLayout *>(general->layout()) : nullptr;
        if (!grid || !around || around->indexOf(grid) < 0) return;
        around->removeItem(grid);
        grid->setParent(nullptr);
        auto *rows = new QWidget;
        rows->setLayout(grid);
        grid->setContentsMargins(0, 0, groupSpace, 0); // room for the scrollbar
        auto *area = new QScrollArea;
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->setWidgetResizable(true);
        area->setFrameShape(QFrame::NoFrame);
        area->setWidget(rows);
        around->insertWidget(0, area, 1000); // over the empty space at the end
        area->show();
    }

    static void makeTextButton(QPushButton *button) {
        if (!button) return;
        button->setIcon({});
        button->setFlat(true);
    }

    /// A name in front of a value: calmer, and without the colon. The colours are in theme.qss.in.
    static void nameOfValue(QLabel *label) {
        label->setText(withoutColon(label->text()));
        if (label->property("katerialName").toBool()) return;
        label->setProperty("katerialName", true);
        label->style()->unpolish(label);
        label->style()->polish(label);
    }

    static void arrangeChecksums(QWidget *page) {
        if (page->layout()) page->layout()->setContentsMargins(0, groupSpace, 0, 0);
        for (QPushButton *button : page->findChildren<QPushButton *>()) makeTextButton(button);
        auto *sums = page->findChild<QWidget *>("calculateWidget");
        if (auto *form = sums ? qobject_cast<QFormLayout *>(sums->layout()) : nullptr) arrangeNames(form, 32);
    }

    static void arrangePermissions(QGroupBox *group) {
        auto *form = qobject_cast<QFormLayout *>(group->layout());
        if (!form) return;
        if (QLayout *around = group->parentWidget()->layout()) around->setContentsMargins(0, dolphinSpace, 0, 0);
        for (QPushButton *button : group->findChildren<QPushButton *>()) {
            makeTextButton(button);
            button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        }
        arrangeNames(form, fieldHeight);
    }

    /// Names in a column as wide as on the first tab, each in the middle of its row.
    static void arrangeNames(QFormLayout *form, int height) {
        form->setContentsMargins(0, 0, 0, 0);
        form->setHorizontalSpacing(groupSpace);
        form->setVerticalSpacing(4);
        for (int row = 0; row < form->rowCount(); ++row) {
            const QLayoutItem *item = form->itemAt(row, QFormLayout::LabelRole);
            auto *name = item ? qobject_cast<QLabel *>(item->widget()) : nullptr;
            if (!name) continue;
            nameOfValue(name);
            const QLayoutItem *value = form->itemAt(row, QFormLayout::FieldRole);
            const bool isText = value && qobject_cast<QLabel *>(value->widget());
            name->setMinimumSize(propertiesName, isText ? 0 : height);
            name->setAlignment(Qt::AlignLeading | Qt::AlignVCenter);
        }
    }

    /// Dolphin's panel with information about the chosen file.
    static bool isInPanel(const QWidget *widget) {
        while (widget && !widget->inherits("InformationPanel")) widget = widget->parentWidget();
        return widget;
    }

    /// What KDE knows about a file: a tab in Properties, and Dolphin's information panel. It is filled later, and again after every
    /// change.
    static void arrangeDetails(QWidget *details) {
        auto *grid = qobject_cast<QGridLayout *>(details->layout());
        if (!grid) return;
        static constexpr int spacing = 4, spacer = 3; // KDE has narrow empty columns between the names and values, and after them
        if (grid->horizontalSpacing() != spacing) {
            grid->setHorizontalSpacing(spacing);
            grid->setVerticalSpacing(0);
            grid->setContentsMargins(0, dolphinSpace, 0, 0);
            for (int column = 0; column < grid->columnCount(); ++column) grid->setColumnStretch(column, column == 2); // the values
        }
        const auto start = (details->isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignAbsolute | Qt::AlignTop;
        int names = 0; // the panel is narrow: names only get the width of their longest word
        for (int i = 0; i < grid->count(); ++i) {
            int row, column, rows, columns;
            grid->getItemPosition(i, &row, &column, &rows, &columns);
            QWidget *part = grid->itemAt(i)->widget();
            if (part && part->inherits("KRatingWidget") && grid->itemAt(i)->alignment() != Qt::AlignVCenter) grid->setAlignment(part, Qt::AlignVCenter);
            auto *label = qobject_cast<QLabel *>(part);
            if (label && column == 0)
                for (const QString &word : withoutShortcut(withoutColon(label->text())).split(' ')) names = qMax(names, label->fontMetrics().horizontalAdvance(word) + 1);
            if (label && grid->itemAt(i)->alignment()) grid->setAlignment(label, {}); // KDE sets it again when it moves the rows
            if (!label || label->alignment() == start) continue; // done already
            label->setIndent(0);
            label->setAlignment(start);
            if (column == 0) nameOfValue(label);
        }
        const int width = isInPanel(details) ? names : propertiesName + groupSpace - 2 * spacing - spacer; // as on the first tab
        if (grid->columnMinimumWidth(0) != width) grid->setColumnMinimumWidth(0, width);
    }

    /// The first tab, which KDE has as a grid: names in the first column, values in the second.
    void arrangeGeneral(QWidget *page, QBoxLayout *column) {
        auto *grid = page->findChild<QGridLayout *>("gridLayout");
        auto *nameLine = page->findChild<QLayout *>("fileNameLayout"), *iconLine = page->findChild<QLayout *>("iconLayout");
        auto *name = page->findChild<QLineEdit *>("fileNameLineEdit");
        auto *fixedName = page->findChild<QLabel *>("fileNameLabel");
        if (!grid || !nameLine || !iconLine || !name || !fixedName) return;
        const bool canRename = !name->isHidden();
        const auto start = (page->isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignAbsolute; // else a date in Urdu stands on the other side

        auto *headline = new Headline(canRename ? name->text() : fixedName->text());
        headline->setObjectName("katerialHeadline");
        headline->setToolTip(headline->text());
        column->insertWidget(0, headline);
        headline->show();

        // NAME: the picture of a file goes, the button to choose a folder's icon moves beside the name
        if (auto *picture = page->findChild<QWidget *>("iconLabel")) picture->hide();
        fixedName->hide(); // the headline is the same
        if (canRename) {
            if (auto *icon = page->findChild<QPushButton *>("iconButton"); icon && !icon->isHidden()) {
                iconLine->removeWidget(icon);
                nameLine->addWidget(icon);
                nameLine->setSpacing(dolphinSpace);
                icon->setFixedSize(buttonSize, 33);
            }
            grid->removeItem(iconLine);
            delete iconLine;
            auto *title = new QLabel(i18ndc("dolphin", "@label", "Name"));
            grid->addWidget(title, 0, 0);
            title->show(); // the window is measured before Qt shows new parts
        }
        if (auto *line = page->findChild<QWidget *>("kseparator_2")) line->hide(); // the tabs have a line

        // FOLDER: last of its group, over the whole width
        auto *folder = page->findChild<KSqueezedTextLabel *>("locationLabel");
        auto *folderName = page->findChild<QLabel *>("locationLabel_Left");
        QWidget *box = folder && folderName && !folder->isHidden() ? makePathBox(folder, folderName) : nullptr;
        if (box) {
            static constexpr int from = 5, to = 13; // its row, and that of the last date
            struct Item { QLayoutItem *item; int row, column, rows, columns; };
            QList<Item> moved;
            for (int i = grid->count() - 1; i >= 0; --i) {
                Item item;
                grid->getItemPosition(i, &item.row, &item.column, &item.rows, &item.columns);
                if (item.row > from && item.row <= to) item.item = grid->takeAt(i), moved.append(item);
            }
            for (const Item &item : std::as_const(moved)) {
                if (QLayout *layout = item.item->layout()) grid->addLayout(layout, item.row - 1, item.column, item.rows, item.columns);
                else grid->addItem(item.item, item.row - 1, item.column, item.rows, item.columns);
            }
            grid->addWidget(box, to, 0, 1, 2);
            box->show();
        }

        if (auto *around = qobject_cast<QBoxLayout *>(page->layout())) {
            around->setContentsMargins(0, dolphinSpace, 0, 0);
            around->addStretch(1); // else the rows share the space that is left
        }
        for (QHBoxLayout *line : grid->findChildren<QHBoxLayout *>()) // empty space in a row with nothing else keeps it open
            for (int i = 0; i < line->count(); ++i)
                if (QSpacerItem *space = line->itemAt(i)->spacerItem()) space->changeSize(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), line->invalidate();
        grid->setHorizontalSpacing(groupSpace);
        grid->setVerticalSpacing(0); // hidden rows would leave gaps, so the texts have their space themselves
        grid->setColumnMinimumWidth(0, propertiesName);
        for (QLabel *label : page->findChildren<QLabel *>()) {
            const int index = grid->indexOf(label);
            int row, place = 1, rows, columns;
            if (index >= 0) grid->getItemPosition(index, &row, &place, &rows, &columns);
            const bool isName = place == 0 || label == folderName;
            label->setIndent(0);
            label->setAlignment(start | (label == folder || label->objectName().startsWith("defaultHandler") ? Qt::AlignVCenter : Qt::AlignTop));
            if (index >= 0) grid->setAlignment(label, {});
            if (isName) nameOfValue(label);
        }
        if (canRename) static_cast<QLabel *>(grid->itemAtPosition(0, 0)->widget())->setAlignment(start | Qt::AlignVCenter);
        for (const char *button : { "configureMimeBtn", "calculateSizeBtn", "stopCalculateSizeBtn", "sizeDetailsBtn" }) makeTextButton(page->findChild<QPushButton *>(button));
        if (auto *space = page->findChild<QWidget *>("capacityBar")) {
            space->setMinimumHeight(40);
            space->installEventFilter(this); // see paintSpace
        }
    }

    static QWidget *makePathBox(KSqueezedTextLabel *path, QLabel *name) {
        auto *group = new QWidget;
        auto *column = new QVBoxLayout(group);
        column->setContentsMargins(0, 2, 0, dolphinSpace);
        column->setSpacing(0);
        auto *box = new QFrame;
        box->setObjectName("katerialPath");
        box->setFixedHeight(42);
        auto *row = new QHBoxLayout(box);
        if (QGuiApplication::isRightToLeft()) row->setContentsMargins(4, 0, groupSpace, 0); // Qt does not turn margins round
        else row->setContentsMargins(groupSpace, 0, 4, 0);
        row->setSpacing(dolphinSpace);
        auto *copy = new QToolButton;
        const QIcon symbol = QIcon::fromTheme("edit-copy"), done = QIcon::fromTheme("dialog-ok-apply");
        copy->setIcon(symbol);
        copy->setIconSize({ 16, 16 });
        copy->setCursor(Qt::PointingHandCursor);
        copy->setToolTip(i18ndc("dolphin", "@action:incontextmenu", "Copy Location"));
        copy->setAccessibleName(copy->toolTip());
        connect(copy, &QToolButton::clicked, copy, [copy, path, symbol, done] {
            QGuiApplication::clipboard()->setText(path->fullText());
            copy->setIcon(done);
            QTimer::singleShot(1500, copy, [copy, symbol] { copy->setIcon(symbol); });
        });
        path->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        row->addWidget(path, 1);
        row->addWidget(copy);
        column->addWidget(name);
        column->addWidget(box);
        return group;
    }

    // Material 3's primary tabs: names in the main colour, and a line that glides below the chosen one.
    static void paintPrimaryTabs(QTabBar *bar) {
        if (bar->count() == 0) return;
        Animator *animator = Animator::of(bar);
        QPainter painter(bar);
        painter.setRenderHint(QPainter::Antialiasing);
        QFont font = bar->font();
        font.setWeight(QFont::Medium);
        const QFontMetrics metrics(font);
        const QColor content = (*theme())("primary");
        painter.fillRect(QRectF(0, bar->height() - 1, bar->width(), 1), (*theme())("outline_variant"));
        const auto line = [bar, &metrics](int index) {
            const QRectF tab(bar->tabRect(qBound(0, index, bar->count() - 1)));
            const qreal width = qMin<qreal>(tab.width() - 16, metrics.horizontalAdvance(withoutShortcut(bar->tabText(qBound(0, index, bar->count() - 1)))));
            return QRectF(tab.center().x() - width / 2, bar->height() - 3, width, 3);
        };
        for (int index = 0; index < bar->count(); ++index) {
            const QRectF tab = bar->tabRect(index);
            const QPainterPath shape = roundedRect(tab.adjusted(0, 0, 0, -1), dolphinSpace, dolphinSpace, 0, 0);
            animator->paintState(painter, shape, content, tab.contains(animator->pointer), index);
            if (index == bar->currentIndex() && bar->hasFocus() && animator->keyboardFocus) drawFocus(painter, roundedRect(tab.adjusted(2, 2, -2, -4), dolphinSpace));
            painter.setFont(font);
            painter.setPen(content);
            painter.drawText(tab, Qt::AlignCenter, metrics.elidedText(withoutShortcut(bar->tabText(index)), Qt::ElideRight, int(tab.width()) - 16));
        }
        const qreal chosen = qBound(0.0, animator->to("chosen", bar->currentIndex(), enter), bar->count() - 1.0); // between two tabs while it moves
        const QRectF from = line(int(chosen)), to = line(int(chosen) + 1);
        const qreal part = chosen - int(chosen);
        painter.fillPath(roundedRect(QRectF(from.left() + (to.left() - from.left()) * part, from.top(), from.width() + (to.width() - from.width()) * part, from.height()), 3, 3, 0, 0), content);
    }

    /// How full the drive is: the text as the other values, with a thin bar below it.
    /// How full a disk is. In Properties it has a text above it, in Dolphin's status bar the text is beside it.
    static void paintSpace(QWidget *space) {
        QPainter painter(space);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen((*theme())("on_surface"));
        const QRectF text(0, 7, space->width(), space->fontMetrics().height());
        const bool alone = space->parentWidget()->inherits("StatusBarSpaceInfo");
        if (!alone) painter.drawText(text, (space->isRightToLeft() ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignAbsolute | Qt::AlignVCenter, space->property("text").toString());
        const QRectF track(0, alone ? (space->height() - 4) / 2 : text.bottom() + 8, space->width(), 4);
        painter.fillPath(roundedRect(track, 2), (*theme())("secondary_container"));
        const int percent = qBound(0, space->property("value").toInt(), 100);
        const qreal used = track.width() * percent / 100;
        if (used >= 4) painter.fillPath(roundedRect(mirrored(space, QRectF(0, track.top(), used, 4)), 2), (*theme())(alone && percent >= 95 ? "error" : "primary")); // nearly full: red, as in the Places panel
    }

    static void arrangePages(QListView *pages) {
        if (dynamic_cast<PageTiles *>(pages->itemDelegate())) return;
        pages->setItemDelegate(new PageTiles(pages));
        pages->setSpacing(4);
        int width = 0;
        for (int row = 0; pages->model() && row < pages->model()->rowCount(); ++row) width = qMax(width, pages->sizeHintForIndex(pages->model()->index(row, 0)).width());
        pages->setFixedWidth(width + 2 * (4 + groupSpace)); // KDE made it as wide as its own tiles
    }

    /// Where a button in Dolphin's toolbar has its text: Dolphin hides it on less important buttons.
    static QString toolButtonText(const QToolButton *button) {
        const QAction *action = button->defaultAction();
        switch (button->toolButtonStyle()) {
        case Qt::ToolButtonTextOnly: return "text";
        case Qt::ToolButtonTextUnderIcon: return "under";
        case Qt::ToolButtonTextBesideIcon: return !button->text().isEmpty() && (!action || action->priority() >= QAction::NormalPriority) ? "beside" : "";
        default: return "";
        }
    }

    /// Dolphin: buttons with text or an arrow are wider, and both can change while it is open. See theme.qss.in.
    static void fitToolButton(QToolButton *button) {
        const QString parts = toolButtonText(button) + (button->popupMode() == QToolButton::MenuButtonPopup ? " arrow" : "");
        if (button->property("katerialParts").toString() == parts) return;
        button->setProperty("katerialParts", parts);
        QTimer::singleShot(0, button, [button] {
            button->style()->unpolish(button);
            button->style()->polish(button);
            button->updateGeometry();
        });
    }

    /// Name and File type draw their own label on the outline, as the connection name in Wi-Fi does.
    static void arrangeLabels(QFormLayout *form) {
        for (int row = 0; row < form->rowCount(); ++row) {
            const QLayoutItem *name = form->itemAt(row, QFormLayout::LabelRole), *item = form->itemAt(row, QFormLayout::FieldRole);
            auto *label = name ? qobject_cast<QLabel *>(name->widget()) : nullptr;
            auto *combo = item ? qobject_cast<QComboBox *>(item->widget()) : nullptr;
            if (!label || !combo || label->isHidden()) continue;
            combo->setAccessibleName(withoutShortcut(withoutColon(label->text())));
            combo->setAttribute(Qt::WA_Hover);
            label->hide();
            if (label->property("katerialKey").toBool()) continue;
            label->setProperty("katerialKey", true); // a hidden label loses its shortcut, such as Alt+N
            connect(new QShortcut(QKeySequence::mnemonic(label->text()), combo), &QShortcut::activated, combo, [combo] { combo->setFocus(Qt::ShortcutFocusReason); });
        }
        form->setHorizontalSpacing(0);
    }

    /// Space around and between the parts of the file dialog, and Open or Save at the far right. KDE makes these layouts
    /// again when an app adds its own choices to the dialog.
    static void arrangeFileDialog(QWidget *dialog) {
        const QMargins space(dialogSpace, dialogSpace, dialogSpace, dialogSpace);
        if (dialog->layout() && dialog->layout()->contentsMargins() != space) dialog->layout()->setContentsMargins(space);
        if (auto *splitter = dialog->findChild<QSplitter *>(QString(), Qt::FindDirectChildrenOnly)) splitter->setHandleWidth(dialogSpace);
        const auto *toolbar = dialog->findChild<QWidget *>("KFileWidget::toolbar");
        QLayout *column = toolbar ? toolbar->parentWidget()->layout() : nullptr;
        for (int i = 0; column && i < column->count(); ++i) {
            // From top to bottom: the toolbar, the path, the files, the name and type, and Open and Cancel.
            const QWidget *part = column->itemAt(i)->widget();
            const bool isPath = part && hasPath(part);
            QLayout *inner = isPath ? part->layout() : column->itemAt(i)->layout();
            const QMargins gaps(0, isPath ? dialogSpace : qobject_cast<QFormLayout *>(inner) ? groupSpace : 0, 0,
                                isPath ? dialogSpace : i + 1 < column->count() ? groupSpace : 0);
            if (inner && inner->contentsMargins() != gaps) inner->setContentsMargins(gaps); // the same edges for all
            if (auto *form = qobject_cast<QFormLayout *>(inner)) arrangeLabels(form);
            auto *row = qobject_cast<QHBoxLayout *>(column->itemAt(i)->layout());
            if (!row || row->count() < 2) continue;
            auto *confirm = qobject_cast<QPushButton *>(row->itemAt(row->count() - 2)->widget());
            auto *last = qobject_cast<QPushButton *>(row->itemAt(row->count() - 1)->widget());
            if (!confirm || !last || last->property("katerialConfirm").toBool()) continue;
            confirm->setProperty("katerialConfirm", true);
            row->removeWidget(confirm);
            row->addWidget(confirm);
        }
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
        field->setAccessibleName(withoutShortcut(withoutColon(label->text())));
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

    /// Dolphin's settings: lets the longest tab scroll in short windows. Else its controls cover each other.
    static void makeTabScrollable(QWidget *page) {
        QWidget *stack = page->parentWidget();
        auto *tabs = stack ? qobject_cast<QTabWidget *>(stack->parentWidget()) : nullptr;
        const int index = tabs ? tabs->indexOf(page) : -1;
        if (index < 0) return; // done already
        const int current = tabs->currentIndex();
        const QString name = tabs->tabText(index);
        const QIcon icon = tabs->tabIcon(index);
        auto *area = new QScrollArea(tabs);
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->setWidgetResizable(true);
        area->setFrameShape(QFrame::NoFrame);
        tabs->removeTab(index);
        area->setWidget(page);
        area->setMinimumWidth(page->minimumSizeHint().width() + 16); // it can't scroll sideways: the scrollbar and its space
        tabs->insertTab(index, area, icon, name);
        tabs->setCurrentIndex(current);
        page->show();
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
            if (isTall && (isSettingsPage(label) || fileDialogOf(label))) label->setMinimumHeight(fieldHeight);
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
            new PageTransition(stack, last, next, index > tabs->indexOf(last) ? 1 : -1, (*theme())(isProperties(tabs->window()) ? "surface_container_high" : "background"));
        });
    }

    /// The tabs inside the pages of a settings window, in the apps whose sidebar has our tiles.
    static bool isSettingsTabs(const QWidget *widget) {
        return hasCardMenus() && qobject_cast<const QTabWidget *>(widget) && widget->window()->inherits("KPageDialog") && !isProperties(widget->window());
    }

    /// How wide a row of tabs is with all its names.
    static int tabsWidth(const QTabBar *bar) {
        int width = 2 * groupPadding;
        for (int index = 0; index < bar->count(); ++index)
            width += bar->fontMetrics().horizontalAdvance(withoutShortcut(bar->tabText(index))) + tabExtra + (bar->tabIcon(index).isNull() ? 0 : bar->iconSize().width() + 4); // Qt keeps room for KDE's own icon
        return width;
    }

    /// A settings window opens wide enough for the names of all tabs, also those on other pages, unless the screen is too small.
    static void widenForTabs(QWidget *window) {
        int needed = 0;
        for (auto *tabs : window->findChildren<QTabWidget *>()) {
            tabs->tabBar()->ensurePolished();
            needed = qMax(needed, tabsWidth(tabs->tabBar()));
        }
        const auto *pages = window->findChild<QListView *>();
        if (needed == 0 || !pages) return;
        const QMargins margins = window->layout() ? window->layout()->contentsMargins() : QMargins();
        const int width = qMin(needed + pages->width() + margins.left() + margins.right() + 2 * groupSpace, window->screen()->availableGeometry().width());
        if (window->minimumWidth() >= width) return;
        window->setMinimumWidth(width);
        if (window->width() < width) window->resize(width, window->height());
    }

    /// The name of the open tab above its page, because the tabs may only show icons. The space for it is in theme.qss.in.
    static void paintTabTitle(QTabWidget *tabs) {
        const QTabBar *bar = tabs->tabBar();
        QPainter painter(tabs);
        QFont font = tabs->font();
        font.setPixelSize(qRound(font.pixelSize() * 18 / 14.0));
        font.setWeight(QFont::Medium);
        painter.setFont(font);
        painter.setPen((*theme())("on_surface"));
        painter.drawText(mirrored(tabs, QRectF(9, bar->geometry().bottom() + 1, tabs->width() - 18, tabTitleHeight)), Qt::AlignLeft | Qt::AlignVCenter, withoutShortcut(bar->tabText(bar->currentIndex())));
    }

    /// Shows icons only when the labels do not fit; the labels become tooltips.
    static void fitTabs(QTabWidget *tabs) {
        if (tabs->inherits("DolphinTabWidget") || isTerminalTabs(tabs) || isProperties(tabs->window())) return; // its tabs shrink and scroll, and would all have the same icon
        QTabBar *bar = tabs->tabBar();
        const bool compact = tabsWidth(bar) > tabs->width();
        if (bar->property("compact").toBool() == compact) return;
        bar->setProperty("compact", compact);
        for (int index = 0; index < bar->count(); ++index)
            bar->setTabToolTip(index, compact ? withoutShortcut(bar->tabText(index)) : QString());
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

    /// Some pages of KDE's settings windows have no margin, so their cards would touch the list of pages. The
    /// heading over a page starts where the text of the page starts.
    static void spaceCards(QWidget *dialog) {
        bool cards = false; // on the open page
        for (auto *pages : dialog->findChildren<QStackedWidget *>()) {
            if (!pages->inherits("KPageStackedWidget")) continue;
            for (int index = 0; index < pages->count(); ++index) {
                QWidget *page = pages->widget(index);
                if (!page->layout() || !page->findChild<QGroupBox *>(QString(), Qt::FindDirectChildrenOnly)) continue;
                QMargins space = page->layout()->contentsMargins();
                space.setLeft(std::max(space.left(), cardPageSpace));
                space.setRight(std::max(space.right(), cardPageSpace));
                page->layout()->setContentsMargins(space);
                cards = cards || page == pages->currentWidget();
            }
        }
        if (auto *title = dialog->findChild<QWidget *>("KPageView::TitleWidget")) {
            const bool mirrored = QGuiApplication::isRightToLeft();
            const int start = cards ? cardPageSpace + cardTitleStart : pageTextStart;
            title->setContentsMargins(mirrored ? 0 : start, 0, mirrored ? start : 0, 0);
        }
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
        if (widget->inherits("KCapacityBar")) return paintSpace(widget), true;
        if (widget->inherits("CustomTitle")) return true; // only draws a line under the title
        if (isTerminalTabs(widget)) return false;
        if (isSettingsTabs(widget)) return paintTabTitle(static_cast<QTabWidget *>(widget)), true;
        if (auto *bar = qobject_cast<QTabBar *>(widget)) return isProperties(bar->window()) ? paintPrimaryTabs(bar) : paintTabs(bar), true;
        if (auto *slider = qobject_cast<QSlider *>(widget)) return paintSlider(slider), true;
        if (isSelectionButton(widget)) return paintToolbarButton(static_cast<QToolButton *>(widget)), true;
        if (auto *button = qobject_cast<QToolButton *>(widget)) return paintButton(button);
        if (auto *button = qobject_cast<QPushButton *>(widget)) return paintPushButton(button), true;
        if (auto *radio = qobject_cast<QRadioButton *>(widget)) return paintRadio(radio), true;
        if (auto *box = qobject_cast<QCheckBox *>(widget)) return box->window()->property("katerialMessage").toBool() ? paintCheckBox(box) : paintSwitch(box), true;
        if (auto *combo = qobject_cast<QComboBox *>(widget)) return paintCombo(combo), true;
        if (auto *meter = qobject_cast<QProgressBar *>(widget)) return paintMeter(meter), true;
        if (auto *label = qobject_cast<QLabel *>(widget))
            return label->objectName() == "iconImage" ? paintIcon(label) : paintName(label);
        if (auto *menu = qobject_cast<QMenu *>(widget)) return hasCardMenus() && paintMenu(menu);
        if (cardOf(widget) == widget) return paintCard(widget), true;
        if (widget->inherits("QComboBoxPrivateContainer")) return paintPopup(widget), true;
        return false;
    }

    /// The open menu with the entry that opened this one, if there is one.
    static QMenu *parentMenu(const QMenu *menu) {
        for (QObject *owner : menu->menuAction()->associatedObjects())
            if (auto *parent = qobject_cast<QMenu *>(owner); parent && parent->isVisible()) return parent;
        return nullptr;
    }

    /// Qt opens a submenu at the entry of its parent, over the edge. See-through sides leave a gap between the two. This also works
    /// on Wayland, where the desktop chooses the place and may refuse a menu that does not touch its parent.
    static void spaceSubmenu(QMenu *menu) {
        const int side = parentMenu(menu) ? menuSpace + submenuGap : 0;
        if (menu->contentsMargins().left() == side) return;
        menu->setContentsMargins(side, 0, side, 0);
        QEvent change(QEvent::FontChange); // makes Qt place the entries again
        QCoreApplication::sendEvent(menu, &change);
    }

    /// A long menu, such as the folders of the path, gets lower rows when it fits on the screen with them. Otherwise Qt would put
    /// only its last entries in a second column.
    static void fitMenu(QMenu *menu) {
        static constexpr int normal = 10, separator = 14; // see theme.qss.in
        int rows = 0, lines = 0;
        for (const QAction *action : menu->actions())
            if (action->isVisible()) ++(action->isSeparator() ? lines : rows);
        const int room = menu->screen()->availableGeometry().height() - 2 * dialogSpace - lines * separator;
        int padding = normal;
        for (int less : { normal, 7, 4 })
            if (rows * (menu->fontMetrics().height() + 2 * less) <= room) {
                padding = less;
                break;
            }
        const QString sheet = padding == normal ? QString() : QString("QMenu::item { padding: %1px 36px %1px 44px; }").arg(padding);
        if (menu->styleSheet() != sheet) menu->setStyleSheet(sheet);
    }

    /// KDE fills "More" and its submenus with copies that have no name in the code. The original has the same text.
    static void nameCopies(const QMenu *menu) {
        QHash<QString, QAction *> unnamed;
        for (QAction *action : menu->actions())
            if (action->menu() && action->icon().isNull() && action->objectName().isEmpty()) unnamed.insert(action->text(), action);
        if (unnamed.isEmpty()) return;
        for (const QWidget *widget : QApplication::allWidgets())
            for (const QAction *action : widget->actions())
                if (QAction *copy = unnamed.value(action->text()); copy && menuSymbols.contains(action->objectName())) copy->setProperty("katerialOriginal", action->objectName());
    }

    /// The icon of an entry. A submenu without one gets that of its first entry, such as a drive for "Devices".
    static QIcon menuIconOf(const QAction *action) {
        if (!action->icon().isNull()) return action->isIconVisibleInMenu() ? action->icon() : QIcon();
        return action->menu() && !action->menu()->isEmpty() ? action->menu()->actions().constFirst()->icon() : QIcon();
    }

    /// A picture that belongs to the entry, such as the colours of a colour scheme. Other icons have a name.
    static bool hasPicture(const QAction *action) { return !action->icon().isNull() && action->icon().name().isEmpty() && action->isIconVisibleInMenu(); }

    /// The symbol of an entry that can be on or off, or that has no icon.
    static QString menuSymbol(const QMenu *menu, const QAction *action, const QStyleOptionMenuItem &option) {
        if (hasPicture(action)) return menuSymbols.value(action->objectName());
        if (option.checkType == QStyleOptionMenuItem::Exclusive) return option.checked ? "radio_button_checked" : "radio_button_unchecked";
        if (option.checkType == QStyleOptionMenuItem::NonExclusive) return option.checked ? "check_box" : "check_box_outline_blank";
        if (action->icon().name() == "none") return "draft"; // Dolphin: a new empty file
        if (action->icon().name() == "emblem-symbolic-link") return "link"; // the icon is made for the corner of a file
        if (!action->icon().isNull() && action->isIconVisibleInMenu()) return {};
        if (menu->inherits("KDEPrivate::KUrlNavigatorMenu")) return action->menu() ? "more_horiz" : "folder"; // the folders of the path
        if (menu->menuAction()->objectName() == "ark_file_open_recent") return action->isEnabled() ? "folder_zip" : "block";
        const QString original = action->property("katerialOriginal").toString(); // see nameCopies
        return menuSymbols.value(original.isEmpty() ? action->objectName() : original);
    }

    /// Every group of entries is a card, as in Material 3 Expressive, so no lines are needed. Icons, names, shortcuts and arrows
    /// are lined up. A menu that is too high for the screen gets more columns. Qt paints one that scrolls, as it adds arrows for that.
    static bool paintMenu(QMenu *menu) {
        struct Entry { QAction *action; QRect rect; };
        QList<QList<Entry>> groups(1);
        int leftmost = menu->width(), rightmost = 0;
        const auto isBeside = [](const QList<Entry> &a, const QList<Entry> &b) { return a.last().rect.left() != b.first().rect.left(); };
        for (QAction *action : menu->actions()) {
            const QRect rect = menu->actionGeometry(action);
            if (!action->isVisible() || rect.isEmpty()) continue;
            if (rect.top() < 0 || rect.bottom() >= menu->height()) return false;
            leftmost = qMin(leftmost, rect.left()), rightmost = qMax(rightmost, rect.right());
            if (!groups.last().isEmpty() && groups.last().last().rect.left() != rect.left()) groups.append(QList<Entry>());
            if (!action->isSeparator()) groups.last().append({ action, rect });
            else if (!groups.last().isEmpty()) groups.append(QList<Entry>());
        }
        if (groups.last().isEmpty()) groups.removeLast();

        struct Options : QMenu { using QMenu::initStyleOption; }; // the text with its shortcut, as Qt shows it
        Animator *animator = Animator::of(menu);
        const bool submenu = parentMenu(menu); // lighter, to stand out where it has to cover another menu
        const int side = menu->contentsMargins().left(); // see spaceSubmenu
        const bool mirror = menu->isRightToLeft(), showsKeys = QGuiApplication::queryKeyboardModifiers().testFlag(Qt::AltModifier);
        const int textFlags = Qt::AlignVCenter | (showsKeys ? Qt::TextShowMnemonic : Qt::TextHideMnemonic);
        QPainter painter(menu);
        painter.setRenderHint(QPainter::Antialiasing);
        for (int group = 0; group < groups.size(); ++group) {
            const bool first = group == 0 || isBeside(groups[group - 1], groups[group]), last = group == groups.size() - 1 || isBeside(groups[group], groups[group + 1]);
            const QRect column = groups[group].first().rect;
            const int left = column.left() == leftmost ? side : column.left() - menuGap, right = column.right() == rightmost ? menu->width() - side : column.right() + 1 + menuGap;
            const qreal top = first ? 0 : (groups[group - 1].last().rect.bottom() + 1 + groups[group].first().rect.top() + menuGap) / 2.0;
            const qreal bottom = last ? menu->height() : (groups[group].last().rect.bottom() + 1 + groups[group + 1].first().rect.top() - menuGap) / 2.0;
            const qreal above = first ? menuRadius : innerRadius, below = last ? menuRadius : innerRadius;
            painter.setOpacity(1);
            painter.fillPath(roundedRect(QRectF(left, top, right - left, bottom - top), above, above, below, below), (*theme())(submenu ? "surface_container_highest" : "surface_container_high"));

            for (const auto &[action, rect] : std::as_const(groups[group])) {
                if (menu->childAt(rect.center())) continue; // a widget, such as the colours for a folder, paints itself
                QStyleOptionMenuItem option;
                (menu->*(&Options::initStyleOption))(&option, action);
                const bool enabled = action->isEnabled(), selected = enabled && option.state.testFlag(State_Selected);
                const qreal on = animator->to(QString("entry %1 %2").arg(rect.left()).arg(rect.top()), selected ? 1 : 0, effects);
                const auto place = [rect = QRectF(rect), mirror](qreal left, qreal width) { // from the side where reading starts
                    return QRectF(mirror ? rect.right() - left - width : rect.left() + left, rect.top(), width, rect.height());
                };
                const QColor name = mix((*theme())("on_surface"), (*theme())("on_secondary_container"), on);
                const QColor detail = mix((*theme())("on_surface_variant"), (*theme())("on_secondary_container"), on);
                painter.setOpacity(on);
                painter.fillPath(roundedRect(rect, menuRadius - menuSpace), (*theme())("secondary_container"));
                painter.setOpacity(enabled ? 1 : 0.38);

                const QRectF icon = place(menuIconStart, menuIcon);
                if (const QString symbol = menuSymbol(menu, action, option); !symbol.isEmpty()) drawSymbol(painter, icon, symbol, menuIcon, detail, option.checked);
                else if (const QIcon own = menuIconOf(action); !own.isNull()) drawIcon(painter, QRectF(icon.left(), icon.center().y() - menuIcon / 2.0, menuIcon, menuIcon), own, detail);

                const bool opens = action->menu();
                const qreal end = opens ? 36 : menuTextEnd, width = rect.width() - menuTextStart - end;
                painter.setFont(option.font);
                painter.setPen(name);
                painter.drawText(place(menuTextStart, width), textFlags | Qt::AlignLeft, option.text.section('\t', 0, 0));
                painter.setPen(detail);
                painter.drawText(place(menuTextStart, width), textFlags | Qt::AlignRight, option.text.section('\t', 1));
                if (option.checked && hasPicture(action)) drawSymbol(painter, place(rect.width() - 30, 20), "check", 20, detail);
                if (opens) drawSymbol(painter, place(rect.width() - 30, 20), mirror ? "chevron_left" : "chevron_right", 20, detail);
            }
        }
        return true;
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
        const bool ofFolders = bar->inherits("DolphinTabBar"); // with the folder's own icon, a close button, and calmer colours
        const int last = bar->count() - 1;
        const bool mirror = bar->isRightToLeft();
        const auto chip = [bar, last, mirror, ofFolders](int index) { // the stylesheet's margins are inside tabRect
            if (ofFolders) return QRectF(bar->tabRect(index)).adjusted(1, 0, -1, -dolphinSpace);
            return QRectF(bar->tabRect(index)).adjusted(index == (mirror ? last : 0) ? groupPadding : 1, groupPadding,
                                                        index == (mirror ? 0 : last) ? -groupPadding : -1, -groupPadding);
        };
        if (last < 0) return;
        const QRectF group = chip(0).united(chip(last)).adjusted(-groupPadding, -groupPadding, groupPadding, groupPadding);
        if (!ofFolders) painter.fillPath(roundedRect(group, group.height() / 2), (*theme())("surface_container_low"));

        for (int index = 0; index <= last; ++index) {
            const QRectF rect = chip(index);
            const bool selected = index == bar->currentIndex();
            const qreal full = rect.height() / 2;
            const QString key = QString::number(index);
            const qreal left = animator->to("left" + key, selected || index == (mirror ? last : 0) ? full : innerRadius, effects);
            const qreal right = animator->to("right" + key, selected || index == (mirror ? 0 : last) ? full : innerRadius, effects);
            const qreal on = animator->to("selected" + key, selected ? 1 : 0, effects);
            const QPainterPath shape = roundedRect(rect, left, right, right, left);
            const QColor content = ofFolders ? mix((*theme())("on_surface_variant"), (*theme())("on_secondary_container"), on)
                                             : mix((*theme())("on_secondary_container"), (*theme())("on_primary"), on);

            painter.fillPath(shape, ofFolders ? mix((*theme())("surface_container"), (*theme())("secondary_container"), on)
                                              : mix((*theme())("surface_container_high"), (*theme())("primary"), on));
            animator->paintState(painter, shape, content, rect.contains(animator->pointer), index);
            if (selected && bar->hasFocus() && animator->keyboardFocus) drawFocus(painter, shape);

            if (ofFolders) {
                const QRectF icon(mirror ? rect.right() - 30 : rect.left() + 12, rect.center().y() - 9, 18, 18);
                drawIcon(painter, icon, bar->tabIcon(index), content);
                QRectF name = mirror ? QRectF(rect.left() + 12, rect.top(), icon.left() - 8 - rect.left() - 12, rect.height())
                                     : QRectF(icon.right() + 8, rect.top(), rect.right() - 12 - icon.right() - 8, rect.height());
                for (const auto side : { QTabBar::LeftSide, QTabBar::RightSide }) {
                    const QWidget *close = bar->tabButton(index, side);
                    if (!close || !close->isVisible()) continue;
                    if (close->geometry().center().x() > name.center().x()) name.setRight(qMin(name.right(), close->x() - 4.0));
                    else name.setLeft(qMax(name.left(), close->geometry().right() + 5.0));
                }
                painter.setFont(bar->font());
                painter.setPen(content);
                painter.drawText(name, Qt::AlignLeft | Qt::AlignVCenter, bar->fontMetrics().elidedText(withoutShortcut(bar->tabText(index)), bar->elideMode(), int(name.width())));
                continue;
            }
            const bool compact = bar->property("compact").toBool();
            const QRectF iconRect = compact ? rect : QRectF(mirror ? rect.right() - 31 : rect.left() + 12, rect.top(), 19, rect.height());
            const QString name = withoutShortcut(bar->tabText(index));
            drawSymbol(painter, iconRect, tabIcons.value(inKonsole() ? "konsole:" + name : name, tabIcons.value(name, defaultTabIcon)), 19, content, on);
            if (compact) continue;
            painter.setFont(bar->font());
            painter.setPen(content);
            painter.drawText(rect.adjusted(mirror ? 0 : 35, 0, mirror ? -35 : 0, 0), Qt::AlignLeft | Qt::AlignVCenter, withoutShortcut(bar->tabText(index)));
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

    /// The one of our icon themes that is chosen on the Material Reskin page; see icons/draw_icons.cpp.
    static QString iconTheme() {
        const KConfig file("katerialreskinrc", KConfig::SimpleConfig);
        const KConfigGroup settings = file.group("Icons");
        if (!settings.readEntry("Files", true)) return "KaterialReskin";
        const QString colours = settings.readEntry("FileColours", "theme");
        return colours == "kde" ? "KaterialReskinKde" : colours == "single" ? "KaterialReskinSingle" : "KaterialReskinTheme";
    }

    /// Dolphin: 1px above and below leaves 2px between two rows. Never rounder than a pill.
    static QPainterPath fileShape(const QStyleOption *option, qreal inset = 0) {
        const QRectF rect = QRectF(option->rect).adjusted(inset, 1 + inset, -inset, -1 - inset);
        return roundedRect(rect, qMin<qreal>(fileRadius, rect.height() / 2));
    }

    // Dolphin: it draws a selected file first, and then the hover on top of it, which it fades itself.
    static void paintFile(const QStyleOption *option, QPainter *painter) {
        const bool selected = option->state.testFlag(State_Selected), hovered = option->state.testFlag(State_MouseOver);
        if (!selected && !hovered) return; // only the current file: see paintFileFocus
        QColor fill = (*theme())(!hovered ? "secondary_container" : selected ? "on_secondary_container" : "surface_container_high");
        if (hovered && selected) fill.setAlphaF(0.08);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillPath(fileShape(option), fill);
        painter->restore();
    }

    // Dolphin: the current file, which the arrow keys start from. A faint line unless it is also selected.
    static void paintFileFocus(const QStyleOption *option, QPainter *painter) {
        const bool selected = option->state.testFlag(State_Selected);
        const qreal width = selected ? 2 : 1;
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->strokePath(fileShape(option, width / 2), QPen((*theme())(selected ? "primary" : "outline_variant"), width));
        painter->restore();
    }

    // Dolphin: folds out a folder in Details. It also asks for lines between the rows, which are left out.
    static void paintFoldArrow(const QStyleOption *option, QPainter *painter) {
        if (!option->state.testFlag(State_Children)) return;
        const QString symbol = option->state.testFlag(State_Open) ? "keyboard_arrow_down" : QGuiApplication::isRightToLeft() ? "chevron_left" : "chevron_right";
        painter->save();
        drawSymbol(*painter, option->rect, symbol, 18, (*theme())("on_surface_variant"));
        painter->restore();
    }

    // Ark: a message above the files or below the comment, as a card in the colour of its kind.
    static void paintMessage(QWidget *message) {
        static constexpr const char *fills[] { "primary_container", "secondary_container", "tertiary_container", "error_container" }; // in the order of KMessageWidget::MessageType
        QPainter painter(message);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(roundedRect(message->rect(), 12), (*theme())(fills[qBound(0, message->property("messageType").toInt(), 3)]));
    }

    // Ark: the tick boxes in its list of plugins (in Dolphin in its list of menu entries) and in the title of "Extraction into subfolder".
    static void paintTick(const QStyleOption *option, QPainter *painter) {
        const bool on = option->state.testFlag(State_On);
        QRectF box(0, 0, 16, 16);
        box.moveCenter(QRectF(option->rect).center());
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        const QPainterPath shape = roundedRect(box.adjusted(1, 1, -1, -1), 3);
        if (on) painter->fillPath(shape, (*theme())("primary"));
        painter->strokePath(shape, QPen((*theme())(on ? "primary" : "on_surface_variant"), 2));
        if (on) drawSymbol(*painter, box, "check", 14, (*theme())("on_primary"));
        painter->restore();
    }

    static void paintTabClose(const QStyleOption *option, QPainter *painter, const QWidget *tabs) {
        QRectF circle(0, 0, 24, 24);
        const auto *bar = qobject_cast<const QTabBar *>(tabs); // Qt's stylesheet code names the bar instead of the button
        QPointF space(0, -dolphinSpace / 2.0); // between the tabs and the contents, which is part of the tabs
        if (bar && bar->shape() == QTabBar::RoundedSouth) space = { 0, dolphinSpace / 2.0 };
        else if (bar && bar->shape() == QTabBar::RoundedWest) space = { -dolphinSpace / 2.0, 0 };
        else if (bar && bar->shape() == QTabBar::RoundedEast) space = { dolphinSpace / 2.0, 0 };
        circle.moveCenter(QRectF(option->rect).center() + space);
        QColor layer = (*theme())("on_surface");
        layer.setAlphaF(option->state.testFlag(State_Sunken) ? 0.12 : option->state.testFlag(State_MouseOver) ? 0.08 : 0);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillPath(roundedRect(circle, 12), layer);
        drawSymbol(*painter, circle, "close", 16, (*theme())("on_surface_variant"));
        painter->restore();
    }

    static void paintSelectionBox(const QStyleOption *option, QPainter *painter) {
        const QPainterPath shape = roundedRect(QRectF(option->rect).adjusted(0.5, 0.5, -0.5, -0.5), 4);
        QColor fill = (*theme())("primary");
        fill.setAlphaF(0.12);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillPath(shape, fill);
        painter->strokePath(shape, QPen((*theme())("primary"), 1));
        painter->restore();
    }

    // Dolphin: a column title in Details. The files scroll behind it, so it needs a background.
    static void paintColumnTitle(const QStyleOption *option, QPainter *painter) {
        painter->fillRect(option->rect, (*theme())("surface_container_lowest"));
        const auto *title = qstyleoption_cast<const QStyleOptionHeader *>(option);
        if (!title || title->text.isEmpty()) return; // the space beside the columns
        const QRect column = option->rect;
        const auto place = [option, column](const QRect &part) { return QStyle::visualRect(option->direction, column, part); };
        const bool hovered = option->state.testFlag(State_MouseOver), pressed = option->state.testFlag(State_Sunken);
        const bool sorted = title->sortIndicator != QStyleOptionHeader::None;
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        if (hovered || pressed) {
            QColor layer = (*theme())("on_surface");
            layer.setAlphaF(pressed ? 0.12 : 0.08);
            painter->fillPath(roundedRect(QRectF(column).adjusted(2, 2, -2, -2), 8), layer);
        }
        QFont font = painter->font();
        font.setWeight(QFont::Medium);
        const QFontMetrics metrics(font);
        const QString text = metrics.elidedText(title->text, Qt::ElideRight, column.width() - 2 * titleTextStart - (sorted ? 20 : 0));
        const QRect words(column.left() + titleTextStart, column.top(), metrics.horizontalAdvance(text) + 1, column.height());
        painter->setFont(font);
        painter->setPen((*theme())("on_surface_variant"));
        painter->drawText(place(words), Qt::AlignCenter, text);
        if (sorted) // Dolphin says "down" for A to Z
            drawSymbol(*painter, place({ words.right() + 4, column.top(), 16, column.height() }),
                       title->sortIndicator == QStyleOptionHeader::SortDown ? "arrow_upward" : "arrow_downward", 16, (*theme())("primary"));
        if (hovered) painter->fillRect(place({ column.right(), column.center().y() - 8, 1, 16 }), (*theme())("outline_variant")); // can be dragged
        painter->restore();
    }

    // Dolphin: "Zoom" in the view menu is a widget with buttons, so the stylesheet does not see that it is a menu entry.
    static void paintZoomRow(const QStyleOption *option, QPainter *painter, const QWidget *row) {
        const auto *entry = qstyleoption_cast<const QStyleOptionMenuItem *>(option);
        if (!entry) return;
        painter->save();
        drawIcon(*painter, mirrored(row, QRectF(menuIconStart, (row->height() - menuIcon) / 2.0, menuIcon, menuIcon)), entry->icon, (*theme())("on_surface"));
        painter->setFont(row->parentWidget()->font());
        painter->setPen((*theme())("on_surface"));
        painter->drawText(mirrored(row, QRectF(menuTextStart, 0, row->width() - menuTextStart, row->height())), Qt::AlignVCenter | Qt::AlignLeft | Qt::TextHideMnemonic, entry->text);
        painter->restore();
    }

    // Icons take the colour of the text beside them, so they stay readable on filled buttons.
    // Full-colour pictures from other themes keep theirs.
    static bool isFolderColour(const QString &name) {
        static const QStringList colours { "black", "blue", "brown", "cyan", "green", "grey", "magenta", "orange", "red", "violet", "yellow" }; // as in files.txt
        return colours.contains(name);
    }

    static void drawIcon(QPainter &painter, const QRectF &rect, const QIcon &icon, const QColor &color) {
        QPixmap pixmap = icon.pixmap(rect.size().toSize(), painter.device()->devicePixelRatioF());
        const bool ownColour = icon.name().startsWith("folder-") && inDolphin() && isFolderColour(icon.name().mid(7)); // people choose folders by it
        if (!ownColour && KIconLoader::global()->iconPath(icon.name(), KIconLoader::Small, true).contains("/KaterialReskin")) {
            QPainter tint(&pixmap);
            tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
            tint.fillRect(pixmap.rect(), color);
        }
        painter.drawPixmap(rect.topLeft(), pixmap);
    }

    // Pills that square off while pressed. The default button is filled, flat ones are Material text buttons.
    static void paintPushButton(QPushButton *button) {
        if (button->property("katerialSelect").toBool()) {
            QPainter painter(button);
            return paintSelect(painter, button);
        }
        Animator *animator = Animator::of(button);
        const QRectF rect(button->rect());
        const bool chooses = isLanguageWindow(button->window()); // there OK is the main one, not the one with the focus
        const bool filled = button->isChecked() || (button->isDefault() && !button->isFlat() && !chooses) || button->property("katerialMain").toBool();
        const qreal on = animator->to("on", button->isEnabled() && filled ? 1 : 0, effects);
        const qreal radius = animator->to("radius", button->isDown() ? 10 : rect.height() / 2, spatial);
        const QPainterPath shape = roundedRect(rect, radius);
        const QColor content = mix((*theme())(button->isFlat() ? "primary" : "on_surface"), (*theme())("on_primary"), on);

        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!button->isEnabled()) painter.setOpacity(0.4);
        if (!button->isFlat() || on > 0) painter.fillPath(shape, mix((*theme())("surface_container_highest"), (*theme())("primary"), on));
        animator->paintState(painter, shape, content, button->isEnabled() && button->underMouse());
        const bool usesEnter = button->isFlat() && button->isDefault() && !chooses && !isProperties(button->window()); // pressed by the Enter key, though not filled
        const bool inMessage = button->window()->property("katerialMessage").toBool(); // a light tint is enough there, as in the basic look
        if (usesEnter && inMessage) {
            QColor tint = content;
            tint.setAlphaF(0.12);
            painter.fillPath(shape, tint);
        }
        if ((button->hasFocus() && animator->keyboardFocus) || (usesEnter && !inMessage)) drawFocus(painter, roundedRect(rect.adjusted(1, 1, -1, -1), radius));

        if (inKonsole() && button->inherits("KColorButton")) { // the colour itself
            const QPainterPath swatch = roundedRect(rect.adjusted(8, 8, -8, -8), qMin(radius, rect.height() / 2 - 8));
            painter.fillPath(swatch, button->property("color").value<QColor>());
            return painter.strokePath(swatch, QPen((*theme())("outline_variant"), 1));
        }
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
    /// Dolphin: the three buttons beside "Zoom" in the view menu.
    static bool isZoomButton(const QToolButton *button) {
        const QWidget *row = button->parentWidget();
        return inDolphin() && row && !row->isWindow() && qobject_cast<QMenu *>(row->parentWidget());
    }

    static void paintZoomButton(QToolButton *button) {
        const bool hovered = button->isEnabled() && (button->underMouse() || button->hasFocus());
        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (hovered) painter.fillPath(roundedRect(button->rect(), 8), (*theme())("secondary_container"));
        painter.setOpacity(button->isEnabled() ? 1 : 0.38);
        const QRectF place((button->width() - menuIcon) / 2.0, (button->height() - menuIcon) / 2.0, menuIcon, menuIcon);
        const QColor content = (*theme())(hovered ? "on_secondary_container" : "on_surface_variant");
        const QString symbol = button->defaultAction() ? menuSymbols.value(button->defaultAction()->objectName()) : QString();
        if (symbol.isEmpty()) drawIcon(painter, place, button->icon(), content);
        else drawSymbol(painter, place, symbol, menuIcon, content);
    }

    static bool paintButton(QToolButton *button) {
        const QString name = button->objectName();
        if (qobject_cast<QToolBar *>(button->parentWidget()) && fileDialogOf(button)) return paintToolbarButton(button), true;
        if (isMainToolbar(button->parentWidget()) && toolButtonText(button) != "under") return paintToolbarButton(button), true;
        if (isZoomButton(button)) return paintZoomButton(button), true;
        if (!cardOf(button)) return false;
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

    /// The button of the same group of choices (Icons, Details, Tree) next to this one on the left (-1) or right (1), if any.
    static bool hasNeighbour(const QToolButton *button, int side) {
        const QAction *action = button->defaultAction();
        if (!action || !action->actionGroup()) return false;
        const QPoint beside(side < 0 ? button->x() - 3 : button->geometry().right() + 3, button->geometry().center().y());
        const auto *other = qobject_cast<QToolButton *>(button->parentWidget()->childAt(beside));
        return other && other->defaultAction() && other->defaultAction()->actionGroup() == action->actionGroup();
    }

    // File dialog and Dolphin: icon buttons without a background. In Dolphin some also have text, or an arrow for a menu.
    // In the file dialog, except the choice of view (Icons, Details, Tree).
    // Those are a connected group, as in Material 3 Expressive: the chosen one is a full circle, the others
    // are round at the outer ends and squarer between them, so the shapes change with the choice.
    static void paintToolbarButton(QToolButton *button) {
        Animator *animator = Animator::of(button);
        const qreal on = animator->to("on", button->isChecked() ? 1 : 0, effects);
        const int side = qMin(button->width(), button->height()); // wider with a large font, narrower at the end
        QRectF rect(0, 0, side, side);
        rect.moveCenter(QRectF(button->rect()).center());
        const bool inDialog = fileDialogOf(button);
        const bool hasText = !inDialog && !toolButtonText(button).isEmpty();
        const bool hasArrow = !inDialog && button->popupMode() == QToolButton::MenuButtonPopup;
        if (hasText || hasArrow) rect = button->rect();
        const bool chip = inDialog && button->defaultAction() && button->defaultAction()->actionGroup();
        const qreal full = rect.height() / 2;
        // Connected buttons: square-ish where they meet, and the chosen one morphs to a full circle.
        const qreal left = (hasNeighbour(button, -1) ? innerRadius : full) * (1 - on) + full * on;
        const qreal right = (hasNeighbour(button, 1) ? innerRadius : full) * (1 - on) + full * on;
        const qreal radius = animator->to("radius", button->isDown() ? 8 : button->isChecked() ? 12 : !inDialog && inArk() ? arkRadius : full, spatial);
        const bool mirror = button->isRightToLeft();
        const QPainterPath shape = chip ? roundedRect(rect, mirror ? right : left, mirror ? left : right, mirror ? left : right, mirror ? right : left)
                                        : roundedRect(rect, radius);
        QColor content = mix((*theme())("on_surface_variant"), (*theme())("primary"), on);
        QColor fill = (*theme())("secondary_container");
        fill.setAlphaF(qBound(0.0, on * 0.5, 1.0));

        QPainter painter(button);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!button->isEnabled()) painter.setOpacity(0.38);
        painter.fillPath(shape, fill);
        animator->paintState(painter, shape, content, button->isEnabled() && button->underMouse());
        if (button->hasFocus() && animator->keyboardFocus) drawFocus(painter, chip ? shape : roundedRect(rect.adjusted(1, 1, -1, -1), radius));
        if (button->objectName() == "qt_toolbar_ext_button") return drawSymbol(painter, rect, "more_vert", 20, content); // Qt's own arrow is hard to see
        QRectF arrow; // where a click opens the menu
        if (hasArrow) {
            QStyleOptionToolButton option;
            option.initFrom(button);
            option.features = QStyleOptionToolButton::MenuButtonPopup;
            arrow = button->style()->subControlRect(CC_ToolButton, &option, SC_ToolButtonMenu, button);
            drawSymbol(painter, arrow, "keyboard_arrow_down", 18, content);
        }
        if (!hasText) {
            if (hasArrow) mirror ? rect.setLeft(arrow.right()) : rect.setRight(arrow.left());
            return drawIcon(painter, QRectF(rect.center() - QPointF(10, 10), QSizeF(20, 20)), button->icon(), content);
        }
        const bool hasIcon = !button->icon().isNull() && button->toolButtonStyle() != Qt::ToolButtonTextOnly;
        if (hasIcon) drawIcon(painter, mirrored(button, QRectF(12, rect.center().y() - 10, 20, 20)), button->icon(), content);
        painter.setFont(button->font());
        painter.setPen(content);
        QString text = button->text();
        const qreal start = hasIcon ? 40 : 16, room = rect.width() - start - (hasArrow ? arrow.width() : 8);
        if ((inArk() || inKonsole()) && button->fontMetrics().size(Qt::TextHideMnemonic, text).width() > room) // Qt squeezes buttons before it hides the last one
            text = button->fontMetrics().elidedText(text, Qt::ElideRight, int(room), Qt::TextHideMnemonic);
        painter.drawText(mirrored(button, rect.adjusted(start, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft | Qt::TextHideMnemonic, text);
    }

    // File dialog: folders in the path are connected chips, and the open folder is filled. Rounder corners
    // would be too tight for the name, because KDE leaves 5px beside it.
    static void paintCrumb(QWidget *crumb) {
        bool first = true, last = true;
        for (const QWidget *other : crumb->parentWidget()->findChildren<QWidget *>(Qt::FindDirectChildrenOnly)) {
            if (other == crumb || !other->isVisible() || !other->inherits("KDEPrivate::KUrlNavigatorButton")) continue;
            ((other->x() < crumb->x()) != crumb->isRightToLeft() ? first : last) = false;
        }
        const QColor text = (*theme())(last ? "on_primary" : "on_secondary_container");
        if (QPalette palette = crumb->palette(); palette.color(QPalette::Text) != text) { // KDE draws the name in it
            palette.setColor(QPalette::Text, text);
            crumb->setPalette(palette);
        }
        Animator *animator = Animator::of(crumb);
        const QRectF rect = QRectF(crumb->rect()).adjusted(1, 4, -1, -4);
        const qreal full = 12, start = first || last ? full : innerRadius, end = last ? full : innerRadius;
        const bool mirror = crumb->isRightToLeft();
        const QPainterPath shape = roundedRect(rect, mirror ? end : start, mirror ? start : end, mirror ? start : end, mirror ? end : start);
        QPainter painter(crumb);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillPath(shape, (*theme())(last ? "primary" : "secondary_container"));
        animator->paintState(painter, shape, text, crumb->underMouse());
    }

    /// The arrows between the folders of the path, which open a menu. KDE turns one down while its menu is open.
    static bool isPathArrow(PrimitiveElement element, const QWidget *widget) {
        return (element == PE_IndicatorArrowRight || element == PE_IndicatorArrowLeft || element == PE_IndicatorArrowDown) && widget && widget->inherits("KDEPrivate::KUrlNavigatorButtonBase");
    }

    static void paintPathArrow(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) {
        const bool isFolder = widget->inherits("KDEPrivate::KUrlNavigatorButton"); // else it opens the folders that do not fit
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        drawSymbol(*painter, option->rect, element == PE_IndicatorArrowDown ? "keyboard_arrow_down" : element == PE_IndicatorArrowLeft ? "chevron_left" : "chevron_right", 18,
                   isFolder ? widget->palette().color(QPalette::Text) : (*theme())("on_surface_variant"));
        painter->restore();
    }

    /// In a message, "Do not ask again" is one more choice that is only used with a button, so it is a tick box and not a switch.
    static void paintCheckBox(QCheckBox *box) {
        Animator *animator = Animator::of(box);
        const qreal on = animator->to("on", box->isChecked() ? 1 : 0, effects);
        const QRectF square = mirrored(box, QRectF(0, box->height() / 2.0 - 9, 18, 18));
        QPainter painter(box);
        painter.setRenderHint(QPainter::Antialiasing);
        if (!box->isEnabled()) painter.setOpacity(0.4);
        const QPainterPath shape = roundedRect(square.adjusted(1, 1, -1, -1), 2);
        QColor fill = (*theme())("primary");
        fill.setAlphaF(on);
        painter.fillPath(shape, fill);
        painter.strokePath(shape, QPen(mix((*theme())(box->underMouse() ? "on_surface" : "on_surface_variant"), (*theme())("primary"), on), 2));
        if (box->isChecked()) drawSymbol(painter, square, "check", 16, (*theme())("on_primary"));
        if (box->hasFocus() && animator->keyboardFocus) drawFocus(painter, roundedRect(square, 3));
        painter.setFont(box->font());
        painter.setPen((*theme())("on_surface_variant"));
        painter.drawText(mirrored(box, box->rect().adjusted(18 + 12, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft, withoutShortcut(box->text()));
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
        painter.drawText(mirrored(box, box->rect().adjusted(50, 0, 0, 0)), Qt::AlignVCenter | Qt::AlignLeft, withoutShortcut(box->text()));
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
        if (combo->isEditable() && fileDialogOf(combo)) return paintUrlField(combo, painter);
        painter.fillPath(shape, (*theme())("surface_container_highest"));
        animator->paintState(painter, shape, (*theme())("on_surface"), combo->underMouse());
        if (combo->hasFocus() && animator->keyboardFocus) drawFocus(painter, roundedRect(rect.adjusted(1, 1, -1, -1), 12));
        painter.setFont(combo->font());
        painter.setPen((*theme())("on_surface"));
        if (inKonsole() && combo->inherits("KColorCombo") && combo->currentText().isEmpty()) { // the colour of a tab
            const QPainterPath swatch = roundedRect(mirrored(combo, rect.adjusted(10, 9, -40, -9)), 6);
            painter.fillPath(swatch, combo->property("color").value<QColor>());
            painter.strokePath(swatch, QPen((*theme())("outline_variant"), 1));
        }
        if (!combo->isEditable()) painter.drawText(mirrored(combo, rect.adjusted(14, 0, -38, 0)), Qt::AlignVCenter | Qt::AlignLeft,
                         combo->fontMetrics().elidedText(combo->currentText(), Qt::ElideRight, int(rect.width()) - 52));
        painter.translate(combo->isRightToLeft() ? 22 : rect.right() - 22, rect.center().y());
        painter.rotate(turn);
        drawSymbol(painter, QRectF(-12, -12, 24, 24), "keyboard_arrow_down", 20, (*theme())("on_surface_variant"));
    }

    // File dialog: the path as text, the name and the file type are outlined fields with a label.
    static void paintUrlField(QComboBox *combo, QPainter &painter) {
        const bool isPath = combo->parentWidget()->inherits("KUrlNavigator");
        const qreal focus = Animator::of(combo)->to("focus", combo->hasFocus() ? 1 : 0, effects);
        const qreal width = 1 + focus;
        const QRectF rect = QRectF(combo->rect()).adjusted(width / 2, width / 2, -width / 2, -width / 2);
        Q_UNUSED(isPath) Q_UNUSED(rect) Q_UNUSED(width)
        paintLabelledField(combo, painter, focus); // the path too, when it is a text field
    }

    // As paintField: the label rests in a gap in the outline, and drops inside while the field is empty.
    static void paintLabelledField(QComboBox *combo, QPainter &painter, qreal focus) {
        const bool focused = combo->hasFocus() || (combo->lineEdit() && combo->lineEdit()->hasFocus());
        const bool showsText = !combo->currentText().isEmpty() || (combo->lineEdit() && !combo->lineEdit()->placeholderText().isEmpty()); // such as the open folder's name
        const qreal raised = Animator::of(combo)->to("raised", focused || showsText ? 1 : 0, effects);
        const qreal radius = Animator::of(combo)->to("radius", focused ? fieldFocusRadius : fieldRadius, spatial);
        const qreal width = 1 + focus;
        const QString label = combo->accessibleName();
        QFont font = combo->font();
        font.setPixelSize(fieldLabelSize);
        const qreal gap = (QFontMetricsF(font).horizontalAdvance(label) + 2 * fieldLabelGap) * raised;
        const QRectF box = QRectF(combo->rect()).adjusted(0, fieldTop, 0, 0);
        painter.save();
        painter.setClipRegion(QRegion(combo->rect()) - mirrored(combo, QRectF(fieldTextStart - fieldLabelGap, 0, qRound(gap), 2 * fieldTop)).toRect());
        const QColor outline = (*theme())(combo->underMouse() ? "on_surface" : "outline");
        painter.strokePath(roundedRect(box.adjusted(width / 2, width / 2, -width / 2, -width / 2), radius), QPen(mix(outline, (*theme())("primary"), focus), width));
        painter.restore();
        font.setPixelSize(qRound(fieldTextSize + (fieldLabelSize - fieldTextSize) * raised));
        painter.setFont(font);
        painter.setPen(mix((*theme())("on_surface_variant"), (*theme())("primary"), focus));
        const qreal middle = box.center().y() + (fieldTop - box.center().y()) * raised;
        if (raised > 0 || !showsText)
            painter.drawText(mirrored(combo, QRectF(fieldTextStart, middle - 12, box.width(), 24)),
                             (combo->isLeftToRight() ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignAbsolute | Qt::AlignVCenter, label); // names of files stay left to right in Arabic too
        const QIcon icon = combo->itemIcon(combo->currentIndex()); // the path has the icon of its folder
        const QSizeF size(combo->iconSize());
        if (!icon.isNull()) drawIcon(painter, mirrored(combo, QRectF(QPointF(fieldTextStart - 2, box.center().y() - size.height() / 2), size)), icon, (*theme())("on_surface_variant"));
        drawSymbol(painter, mirrored(combo, QRectF(combo->width() - 34, fieldTop, 24, box.height())), "keyboard_arrow_down", 20, (*theme())("on_surface_variant"));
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
        if (inArk() && meter->maximum() == meter->minimum()) { // busy, for an unknown time: a part of the bar moves along
            const qreal passed = animationFactor() > 0 ? QDateTime::currentMSecsSinceEpoch() % 1600 / 1600.0 : 0.5, length = rect.width() * 0.3;
            painter.setClipRect(rect);
            painter.fillPath(roundedRect(QRectF((rect.width() + length) * passed - length, rect.top(), length, 4), 2), (*theme())("tertiary"));
            if (animationFactor() > 0) QTimer::singleShot(16, meter, qOverload<>(&QWidget::update));
            return;
        }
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
    QStyle *create(const QString &key) override { 
        const QString name = key.toLower();
        return name == "katerial" ? new KaterialStyle : name == "katerialbasic" ? static_cast<QStyle *>(new BasicStyle) : nullptr;
    }
};

#include "katerial.moc"