// SPDX-License-Identifier: GPL-3.0-or-later
// Draws icons.txt with Material Symbols: draw_icons icons.txt folder font
#include <QDir>
#include <QFontDatabase>
#include <QGlyphRun>
#include <QGuiApplication>
#include <QPainterPath>
#include <QTextLayout>

static QString pathData(const QPainterPath &path) {
    QString data;
    const auto point = [&data](const char *command, const QPainterPath::Element &e) {
        data += QString("%1%2 %3").arg(command).arg(e.x, 0, 'f', 2).arg(e.y, 0, 'f', 2);
    };
    for (int i = 0; i < path.elementCount(); ++i) {
        const auto e = path.elementAt(i);
        if (e.isMoveTo()) point("M", e);
        else if (e.isLineTo()) point("L", e);
        else point("C", e), point(" ", path.elementAt(++i)), point(" ", path.elementAt(++i));
    }
    return data;
}

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QFile list(app.arguments().value(1));
    const QString folder = app.arguments().value(2) + "/symbols/";
    if (!list.open(QIODevice::ReadOnly) || !QDir().mkpath(folder)) return qCritical("usage: draw_icons icons.txt folder font"), 1;
    if (QFontDatabase::addApplicationFont(app.arguments().value(3)) < 0) return qCritical("cannot load the symbol font"), 1;

    int failures = 0;
    for (const QString &line : QString::fromUtf8(list.readAll()).split('\n', Qt::SkipEmptyParts)) {
        if (line.startsWith('#')) continue;
        const bool filled = line.section('=', 1).trimmed().startsWith('*');
        const QString symbol = line.section('=', 1).trimmed().remove('*');
        QFont font("Katerial Symbols");
        font.setPixelSize(24);
        font.setHintingPreference(QFont::PreferNoHinting);
        font.setVariableAxis(QFont::Tag("FILL"), filled ? 1 : 0);
        QTextLayout layout(symbol, font);
        layout.beginLayout();
        layout.createLine();
        layout.endLayout();

        // A known symbol name shapes into one visible glyph.
        QPainterPath shape;
        int glyphs = 0;
        for (const QGlyphRun &run : layout.glyphRuns())
            for (int i = 0; i < run.glyphIndexes().size(); ++i) {
                const QPainterPath glyph = run.rawFont().pathForGlyph(run.glyphIndexes().at(i));
                if (glyph.isEmpty()) continue;
                ++glyphs;
                shape.addPath(glyph);
            }
        if (glyphs != 1) {
            qWarning("no symbol named %s", qPrintable(symbol));
            ++failures;
            continue;
        }
        const QPointF middle = shape.boundingRect().center();
        const QRectF bounds = shape.boundingRect();
        // The font's square runs from 0 to -24 above the baseline; odd fonts are centred instead.
        shape.translate(QRectF(0, -24, 24, 24).contains(bounds) ? QPointF(0, 24) : QPointF(12, 12) - middle);
        const QByteArray svg = QString("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 24 24\">"
            "<style type=\"text/css\" id=\"current-color-scheme\">.ColorScheme-Text { color: #808080; }</style>"
            "<path class=\"ColorScheme-Text\" fill=\"currentColor\" d=\"%1\"/></svg>").arg(pathData(shape)).toUtf8();
        for (const QString &name : line.section('=', 0, 0).split(' ', Qt::SkipEmptyParts))
            for (const char *suffix : { "", "-symbolic" }) {
                QFile file(folder + name + suffix + ".svg");
                if (!file.open(QIODevice::WriteOnly)) return qCritical("cannot write %s", qPrintable(file.fileName())), 1;
                file.write(svg);
            }
    }
    return failures ? 1 : 0;
}
