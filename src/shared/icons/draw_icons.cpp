// SPDX-License-Identifier: GPL-3.0-or-later
// Draws Material Symbols as KDE icon themes: draw_icons <folder with icons.txt and files.txt> <folder for the themes> <font>
// KaterialReskin has the symbols of icons.txt. The others also have the file types of files.txt, in one of three
// ways to colour them; style/katerial.cpp chooses between them.
#include <QDir>
#include <QFontDatabase>
#include <QGlyphRun>
#include <QGuiApplication>
#include <QPainterPath>
#include <QTextLayout>
#include <QTransform>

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

/// A symbol in a square of 24. Empty if the font has no symbol of that name.
static QPainterPath symbolPath(const QString &name, bool filled) {
    QFont font("Katerial Symbols");
    font.setPixelSize(24);
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setVariableAxis(QFont::Tag("FILL"), filled ? 1 : 0);
    QTextLayout layout(name, font);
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
        qWarning("no symbol named %s", qPrintable(name));
        return {};
    }
    const QRectF bounds = shape.boundingRect();
    // The font's square runs from 0 to -24 above the baseline; odd fonts are centred instead.
    shape.translate(QRectF(0, -24, 24, 24).contains(bounds) ? QPointF(0, 24) : QPointF(12, 12) - bounds.center());
    return shape;
}

/// The symbols of a list, as SVG files in one or more folders. Returns how many failed.
static int draw(const QString &listName, const QStringList &folders) {
    // "colour" is only in files.txt, where a line ends with a role of the theme, or a colour that never changes, and Breeze's colour.
    const auto svgOf = [](const QPainterPath &shape, const QString &role, const QString &colour, qreal opacity = 1) {
        return QString("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 24 24\">"
            "<style type=\"text/css\" id=\"current-color-scheme\">.ColorScheme-%1 { color: #808080; }</style>"
            "<path class=\"ColorScheme-%1\" fill=\"%2\" fill-opacity=\"%3\" d=\"%4\"/></svg>").arg(role, colour).arg(opacity).arg(pathData(shape)).toUtf8();
    };
    QFile list(listName);
    if (!list.open(QIODevice::ReadOnly)) return qCritical("cannot read %s", qPrintable(listName)), 1;
    static constexpr qreal faint = 0.75; // text is the strongest colour, so files in it would stand out from the coloured ones
    int failures = 0;
    for (const QString &line : QString::fromUtf8(list.readAll()).split('\n', Qt::SkipEmptyParts)) {
        if (line.startsWith('#')) continue;
        const QStringList value = line.section('=', 1).split(' ', Qt::SkipEmptyParts); // symbol, role, colour
        const bool filled = value.value(0).startsWith('*');
        const QStringList symbols = value.value(0).remove('*').split('/');
        QPainterPath shape = symbolPath(symbols[0], filled);
        if (symbols.size() > 1) { // the second one is cut out of the first, a bit below its middle, where folders have space
            static constexpr qreal size = 0.42;
            const QTransform place = QTransform::fromTranslate(12, 13).scale(size, size).translate(-12, -12);
            shape.addPath(place.map(symbolPath(symbols[1], true)).toReversed()); // an outline in the other direction is a hole
        }
        if (shape.isEmpty()) {
            ++failures;
            continue;
        }
        const bool isFile = value.size() == 3;
        for (int i = 0; i < folders.size(); ++i) {
            const bool fixed = value.value(1).startsWith('#');
            const QByteArray svg = fixed ? svgOf(shape, "Text", value.value(2)) : folders[i].endsWith("Theme/files/") ? svgOf(shape, value.value(1), "currentColor", value.value(1) == "Text" ? faint : 1)
                : folders[i].endsWith("Kde/files/") ? svgOf(shape, "Text", value.value(2)) : svgOf(shape, "Text", "currentColor");
            QString first; // a type can have many names, so the others are links
            for (const QString &name : line.section('=', 0, 0).split(' ', Qt::SkipEmptyParts))
                for (const char *suffix : { "", "-symbolic" }) {
                    if (isFile && *suffix) continue;
                    const QString file = name + suffix + ".svg";
                    if (isFile && !first.isEmpty()) {
                        if (!QFile::link(first, folders[i] + file)) return qCritical("cannot link %s", qPrintable(file)), 1;
                        continue;
                    }
                    QFile out(folders[i] + file);
                    if (!out.open(QIODevice::WriteOnly)) return qCritical("cannot write %s", qPrintable(out.fileName())), 1;
                    out.write(svg);
                    first = file;
                }
        }
    }
    return failures;
}

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    const QStringList arguments = app.arguments();
    if (arguments.size() != 4) return qCritical("usage: draw_icons <lists> <themes> <font>"), 1;
    if (QFontDatabase::addApplicationFont(arguments[3]) < 0) return qCritical("cannot load the symbol font"), 1;

    const QString plain = arguments[2] + "/KaterialReskin";
    QStringList files;
    for (const char *colours : { "Theme", "Kde", "Single" }) {
        files.append(plain + colours + "/files/");
        QDir(files.last()).removeRecursively(); // links are not overwritten
        if (!QDir().mkpath(files.last())) return qCritical("cannot make %s", qPrintable(files.last())), 1;
        for (const char *scale : { "", "@2", "@3" }) { // see files.theme; the links may be there from an earlier run
            for (const char *folder : { "/symbols", "/sidebar" }) QFile::link("../KaterialReskin/symbols", plain + colours + folder + scale);
            if (*scale) QFile::link("files", plain + colours + "/files" + scale);
        }
    }
    if (!QDir().mkpath(plain + "/symbols")) return qCritical("cannot make %s", qPrintable(plain)), 1;
    return draw(arguments[1] + "/icons.txt", { plain + "/symbols/" }) + draw(arguments[1] + "/files.txt", files) ? 1 : 0;
}
