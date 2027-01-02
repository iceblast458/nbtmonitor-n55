# SPDX-License-Identifier: GPL-3.0-only
# the Stage 2 summary page: coloured values, their labels and the legend
from PIL import ImageDraw

from draw import font, GRAY, WHITE
from shapes import fewer_shades
import icons
import page_icons as glyph
from icons import gauge, thermometer
import pages_art

GREEN, AMBER, RED = "#4cd27a", "#ffb02e", "#ff5a5f"
DEGREES = "\u00b0C"
# name, icon, first digit model, cells, decimal cells, unit; the same slots as the six page cards
CARDS = (
    ("Temp. admission", glyph.intake, 39, 2, False, DEGREES),
    ("Temp. huile", thermometer, 42, 2, False, DEGREES),
    ("Correction max.", glyph.target, 45, 4, False, "1/s\u00b2"),
    ("Pression turbo", gauge, 49, 3, False, "bar"),
    ("Lambda", glyph.lambda_, 52, 3, False, ""),
    ("Pression rail", gauge, 55, 4, False, "bar"),
)
LEGEND = (("OK", GREEN), ("\u00c0 surveiller", AMBER), ("Hors plage", RED))


def backdrop(split):
    image = pages_art.cards(split, CARDS)[0]
    if not split:
        draw = ImageDraw.Draw(image)
        draw.text((512, 90), "STAGE 2", WHITE, font=font(50, "Bold"), anchor="mm")
        draw.text((512, 137), "Contr\u00f4le indicatif", GRAY, font=font(22), anchor="mm")
        for i, (words, color) in enumerate(LEGEND):
            baseline = 222 + 35*i
            draw.ellipse((393, baseline - 18, 413, baseline + 2), fill=color)
            draw.text((428, baseline), words, "#aab2bd", font=font(23), anchor="ls")
    return fewer_shades(image, 20, 10)
