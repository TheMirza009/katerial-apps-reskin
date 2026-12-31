// SPDX-License-Identifier: GPL-3.0-or-later
// Test tool: plays mouse and keyboard steps inside an app. KATERIAL_STEPS holds
// steps separated by ';' :  wait MS | click X Y | right X Y | press X Y | move X Y | release X Y
//                           enter X Y : the mouse comes into the window, which some apps wait for
//                           drag X1 Y1 X2 Y2 : presses, moves there with the button held, releases
//                           pull X1 Y1 X2 Y2 : the same without releasing, for pictures during a drag
//                           wheel X Y DELTA | key NAME | type TEXT | choose NAME | shot FILE | tree | quit
//                           grab FILE : a picture of only the newest dialog, at the size it wants to have
//                           ready : waits for the window, prints how long it took since KATERIAL_TEST_BEGIN | memory
//                           choose : clicks the button, switch or list entry with that name
//                           action NAME : runs a menu entry by the name in the app's code, without opening the menu
//                           menus : prints every menu with its entries: name in the code, text, icon, and whether it can be on
// X Y count from the corner of the picture, title bar included.
#include <QAccessible>
#include <QGenericPlugin>
#include <QGuiApplication>
#include <QKeySequence>
#include <QProcess>
#include <QTimer>
#include <QWidget>
#include <QDateTime>
#include <QFile>
#include <QApplication>
#include <QFormLayout>
#include <QLabel>
#include <QMenu>
#include <QWindow>
#include <qpa/qwindowsysteminterface.h>

class Driver : public QObject {
    Q_OBJECT
public:
    const qint64 begin = qEnvironmentVariable("KATERIAL_TEST_BEGIN").toLongLong(); // read at once: Konsole's skin removes our variables
    Driver() : steps(qEnvironmentVariable("KATERIAL_STEPS").split(';', Qt::SkipEmptyParts)) { QTimer::singleShot(0, this, &Driver::next); }

private:
    // The newest dialog or popup, like a user would click.
    static QWindow *window() {
        QWindow *found = nullptr;
        for (QWindow *window : QGuiApplication::topLevelWindows())
            if (window->isVisible() && window->type() != Qt::ToolTip && !window->parent()) found = window;
        if (QWindow *modal = QGuiApplication::modalWindow()) found = modal;
        for (QWindow *window : QGuiApplication::topLevelWindows())
            if (window->isVisible() && window->type() == Qt::Popup) found = window;
        return found;
    }

    static QPointF point(const QStringList &words) {
        const QMargins frame = window()->type() == Qt::Popup ? QMargins() : window()->frameMargins();
        return { words.value(1).toDouble() - frame.left(), words.value(2).toDouble() - frame.top() };
    }

    void mouse(const QStringList &words, Qt::MouseButtons held, Qt::MouseButton button, QEvent::Type type) {
        QWindow *target = window();
        const QPointF at = point(words);
        QWindowSystemInterface::handleMouseEvent(target, at, target->mapToGlobal(at), held, button, type);
    }

    void next() {
        if (steps.isEmpty()) return;
        const QString step = steps.takeFirst().trimmed();
        const QStringList words = step.split(' ');
        const QString &verb = words.first();
        int pause = 60;
        if (verb == "wait") pause = words.value(1).toInt();
        else if (verb == "ready") {
            if (!window() || !window()->isExposed()) steps.prepend(step), pause = 5;
            else qWarning("driver: window after %lld ms", QDateTime::currentMSecsSinceEpoch() - begin);
        } else if (verb == "memory") {
            QFile usage("/proc/self/smaps_rollup"); // Pss: shared libraries count for each app's part
            if (usage.open(QIODevice::ReadOnly))
                for (const QByteArray &line : usage.readAll().split('\n')) if (line.startsWith("Pss:")) qWarning("driver: %lld MB", line.simplified().split(' ').at(1).toLongLong() / 1024);
        }
        else if (verb == "quit") return QCoreApplication::exit(0);
        else if (verb == "shot") return shot(words.value(1));
        else if (verb == "grab") { // only the newest dialog, at the size it wants
            QWidget *top = window() ? QWidget::find(window()->winId()) : nullptr;
            if (top) top->adjustSize(), top->grab().save(words.value(1));
        }
        else if (verb == "tree") {
            for (QWidget *top : QApplication::topLevelWidgets())
                if (top->isVisible()) tree(top, 0);
        } else if (!window()) qWarning("driver: no window for %s", qPrintable(step));
        else if (verb == "enter") QWindowSystemInterface::handleEnterEvent(window(), point(words), window()->mapToGlobal(point(words)));
        else if (verb == "move") mouse(words, Qt::NoButton, Qt::NoButton, QEvent::MouseMove);
        else if (verb == "press") mouse(words, Qt::LeftButton, Qt::LeftButton, QEvent::MouseButtonPress);
        else if (verb == "drag" || verb == "pull") { // pull keeps the button held: end with release
            const QStringList from { verb, words.value(1), words.value(2) }, to { verb, words.value(3), words.value(4) };
            mouse(from, Qt::NoButton, Qt::NoButton, QEvent::MouseMove);
            mouse(from, Qt::LeftButton, Qt::LeftButton, QEvent::MouseButtonPress);
            for (int i = 1; i <= 5; ++i)
                QTimer::singleShot(i * 30, this, [this, from, to, i] {
                    const auto between = [&](int k) { return QString::number(from[k].toDouble() + (to[k].toDouble() - from[k].toDouble()) * i / 5); };
                    mouse({ from[0], between(1), between(2) }, Qt::LeftButton, Qt::NoButton, QEvent::MouseMove);
                });
            if (verb == "drag") QTimer::singleShot(180, this, [this, to] { mouse(to, Qt::NoButton, Qt::LeftButton, QEvent::MouseButtonRelease); });
            pause = 260;
        }
        else if (verb == "release") mouse(words, Qt::NoButton, Qt::LeftButton, QEvent::MouseButtonRelease);
        else if (verb == "click" || verb == "right" || verb == "middle") {
            const auto button = verb == "click" ? Qt::LeftButton : verb == "right" ? Qt::RightButton : Qt::MiddleButton;
            mouse(words, Qt::NoButton, Qt::NoButton, QEvent::MouseMove);
            mouse(words, button, button, QEvent::MouseButtonPress);
            QTimer::singleShot(40, this, [this, words, button] { mouse(words, Qt::NoButton, button, QEvent::MouseButtonRelease); });
            pause = 120;
        } else if (verb == "choose") {
            QAccessible::setActive(true);
            const QRect place = find(window()->accessibleRoot(), step.mid(7));
            if (place.isEmpty()) qWarning("driver: found no %s", qPrintable(step.mid(7)));
            else {
                const QMargins frame = window()->frameMargins();
                const QPoint at = window()->mapFromGlobal(place.center()) + QPoint(frame.left(), frame.top());
                steps.prepend(QString("click %1 %2").arg(at.x()).arg(at.y()));
            }
        } else if (verb == "action") { // a menu entry by the name in its code, as menus cannot be opened everywhere
            QAction *action = nullptr;
            for (const QWidget *widget : QApplication::allWidgets())
                for (QAction *entry : widget->actions()) if (entry->objectName() == words.value(1)) action = entry;
            if (action) QTimer::singleShot(0, action, &QAction::trigger); // it may wait for a window to close
            else qWarning("driver: found no %s", qPrintable(words.value(1)));
        } else if (verb == "menus") {
            for (QWidget *widget : QApplication::allWidgets())
                if (auto *menu = qobject_cast<QMenu *>(widget)) emit menu->aboutToShow(); // apps fill some of them now
            for (const QWidget *widget : QApplication::allWidgets())
                if (const auto *menu = qobject_cast<const QMenu *>(widget))
                    for (const QAction *entry : menu->actions())
                        if (entry->isVisible() && !entry->isSeparator())
                            qWarning("menu: %s > #%s%s \"%s\" icon:%s%s", qPrintable(menu->title()), qPrintable(entry->objectName()), entry->menu() ? qPrintable(" opens #" + entry->menu()->objectName()) : "", qPrintable(entry->text()),
                                     entry->icon().isNull() ? "NONE" : qPrintable(entry->icon().name()), entry->isCheckable() ? entry->isChecked() ? " on" : " off" : "");
        } else if (verb == "wheel") {
            const QPointF at = point(words);
            QWindowSystemInterface::handleWheelEvent(window(), at, window()->mapToGlobal(at), {}, { 0, words.value(3).toInt() });
        } else if (verb == "key") {
            const auto key = QKeySequence(words.value(1))[0];
            for (const auto type : { QEvent::KeyPress, QEvent::KeyRelease })
                QWindowSystemInterface::handleKeyEvent(window(), type, key.key(), key.keyboardModifiers());
        } else if (verb == "type") {
            for (const QChar letter : step.mid(5))
                for (const auto type : { QEvent::KeyPress, QEvent::KeyRelease })
                    QWindowSystemInterface::handleKeyEvent(window(), type, letter.toUpper().unicode(), Qt::NoModifier, letter);
        } else qWarning("driver: unknown step %s", qPrintable(step));
        QTimer::singleShot(pause, this, &Driver::next);
    }

    // Where the visible item with this name is on the screen, as a screen reader would find it.
    static QRect find(QAccessibleInterface *item, const QString &name) {
        if (!item || item->state().invisible) return {};
        if (item->text(QAccessible::Name).remove('&') == name && item->state().focusable) return item->rect();
        for (int i = 0; i < item->childCount(); ++i)
            if (const QRect place = find(item->child(i), name); !place.isEmpty()) return place;
        return {};
    }

    // Prints the visible widgets, to see how an app is built.
    static void tree(const QWidget *widget, int depth) {
        const auto *label = qobject_cast<const QLabel *>(widget);
        const QRect g = widget->geometry();
        qWarning("%*s%s #%s %d,%d %dx%d %s %s", depth * 2, "", widget->metaObject()->className(), qPrintable(widget->objectName()), g.x(), g.y(), g.width(), g.height(),
                 widget->layout() ? widget->layout()->metaObject()->className() : "", label ? qPrintable('"' + label->text() + '"') : "");
        for (const QObject *child : widget->children())
            if (const auto *next = qobject_cast<const QWidget *>(child); next && next->isVisible()) tree(next, depth + 1);
    }

    void shot(const QString &file) {
        auto *grim = new QProcess(this);
        connect(grim, &QProcess::finished, this, [this, grim] { grim->deleteLater(); next(); });
        grim->start("grim", { file });
    }

    QStringList steps;
};

class DriverPlugin : public QGenericPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "driver.json")
public:
    QObject *create(const QString &, const QString &) override { return new Driver; }
};

#include "driver.moc"
