// SPDX-License-Identifier: GPL-3.0-or-later
// Tells whether the skin that was just built really loads:  check check.qml
#include <QApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QStyle>
#include <memory>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    if (!app.style()->inherits("KaterialStyle")) return qCritical("katerial: The skin does not load with this version of Qt."), 1;
    app.processEvents(); // applies the colours and the stylesheet

    QQmlEngine engine;
    QQmlComponent component(&engine, QUrl::fromLocalFile(app.arguments().value(1)));
    const std::unique_ptr<QObject> parts(component.create());
    if (parts && parts->property("isOurs").toBool()) return 0;
    qCritical("katerial: The skin does not work with this version of Qt or KDE yet.");
    qCritical("%s", qPrintable(component.errorString()));
    return 1;
}
