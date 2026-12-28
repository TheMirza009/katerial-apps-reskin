#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Makes KaterialSymbols.ttf: only the Material Symbols this skin uses, at normal weight. It has its
own name, so an installed Material Symbols font of another version never gets in the way.
Run it after adding a symbol to icons.txt, files.txt or katerial.cpp. Needs fontTools.
    cut_symbols.py <the full MaterialSymbolsRounded font>"""
import re, sys
from pathlib import Path
from fontTools.subset import Options, Subsetter
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

fonts = Path(__file__).parent
icons = [symbol for name in ("icons.txt", "files.txt") for line in (fonts / "../icons" / name).read_text().splitlines()
         if "=" in line and not line.startswith("#") for symbol in line.split("=")[1].split()[0].strip("*").split("/")]
drawn = re.findall(r'"([a-z0-9_]+)"', (fonts / "../style/katerial.cpp").read_text())  # other words are not symbols, so they match nothing

font = TTFont(sys.argv[1])
letters = {glyph: chr(code) for code, glyph in font.getBestCmap().items()}
found = set()
for lookup in font["GSUB"].table.LookupList.Lookup:
    for table in (getattr(part, "ExtSubTable", part) for part in lookup.SubTable):
        for first, ligatures in getattr(table, "ligatures", {}).items():
            def name(ligature): return "".join(letters.get(glyph, "?") for glyph in [first, *ligature.Component])
            table.ligatures[first] = [ligature for ligature in ligatures if name(ligature) in {*icons, *drawn}]
            found |= {name(ligature) for ligature in table.ligatures[first]}
if missing := set(icons) - found: sys.exit(f"not in this font: {', '.join(sorted(missing))}")

options = Options(layout_features=["*"], name_IDs=["*"], notdef_outline=True)
subsetter = Subsetter(options)
subsetter.populate(text="abcdefghijklmnopqrstuvwxyz0123456789_")
subsetter.subset(font)
font = instantiateVariableFont(font, {"GRAD": 0, "opsz": 24, "wght": 400})
for record in font["name"].names:
    if record.nameID in (1, 3, 4, 6, 16): record.string = "KaterialSymbols" if record.nameID == 6 else "Katerial Symbols"
font.save(fonts / "KaterialSymbols.ttf")
print(len(found), "symbols")
