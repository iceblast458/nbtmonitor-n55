# SPDX-License-Identifier: GPL-3.0-only
# the Stage 2 summary page: coloured values, their labels and the legend
from PIL import ImageDraw

from draw import font, GRAY, WHITE
from shapes import fewer_shades
import icons
import page_icons as glyph
from icons import gauge, thermometer
import pages_art
import battery_icons as power

GREEN, AMBER, RED = "#4cd27a", "#ffb02e", "#ff5a5f"
DEGREES = "\u00b0C"
# name, icon, first digit model, cells, decimal cells, unit; the same slots as the six page cards
CORE = (
    ("Temp. admission", glyph.intake, 39, 2, False, DEGREES),
    ("Temp. huile", thermometer, 42, 2, False, DEGREES),
    ("Correction max.", glyph.target, 45, 4, False, " 1/s\u00b2"),
    ("Pression turbo", gauge, 49, 3, False, " bar"),
    ("Lambda", glyph.lambda_, 52, 3, False, ""),
    ("Pression rail", gauge, 55, 4, False, " bar"),
)
FUEL = (
    ("Pression carb. basse", glyph.fuel, 39, 3, False, " bar"),
    ("Temp. carburant", thermometer, 42, 3, False, " " + DEGREES),
    ("Lambda cible", glyph.target, 45, 4, False, ""),
    ("Avance allumage", glyph.speed, 49, 3, False, " \u00b0"),
    ("Correction lambda", glyph.lambda_, 52, 3, False, " %"),
    ("Adaptation lambda", glyph.target, 55, 4, False, " %"),
)
THERMAL = (
    ("Huile bo\u00eete", gauge, 39, 3, False, " " + DEGREES),
    ("Temp. eau", glyph.coolant, 42, 3, False, " " + DEGREES),
    ("Tension batterie", power.bolt, 45, 4, False, " V"),
    ("Temp. suralim.", thermometer, 49, 3, False, " " + DEGREES),
    ("Temp. batterie", thermometer, 52, 3, False, " " + DEGREES),
    ("Pression huile", gauge, 55, 4, False, " bar"),
)
CONTEXT = (
    ("Vitesse", glyph.speed, 39, 3, False, " km/h"),
    ("Temp. ext.", glyph.weather, 42, 3, False, " " + DEGREES),
    ("R\u00e9gime moteur", glyph.speed, 45, 4, False, " tr/min"),
    ("Niveau huile", glyph.level, 49, 3, False, " mm"),
    ("D\u00e9bit d'air", glyph.air, 52, 3, False, " kg/h"),
    ("D\u00e9bit carb.", glyph.fuel, 55, 4, False, " l/h"),
)
SCREENS = (
    ("STAGE 2", "Contr\u00f4le indicatif \u00b7 1/4", CORE, "Appuyer : \u00e9cran suivant"),
    ("STAGE 2+", "Carburant et allumage \u00b7 2/4", FUEL, "Appuyer : \u00e9cran suivant"),
    ("STAGE 2+", "Temp\u00e9ratures et pression \u00b7 3/4", THERMAL, "Appuyer : \u00e9cran suivant"),
    ("STAGE 2+", "Contexte moteur \u00b7 4/4", CONTEXT, "Appuyer : retour au d\u00e9but"),
)
LEGEND = (("OK", GREEN), ("\u00c0 surveiller", AMBER), ("Hors plage", RED))


def backdrop(split, title, subtitle, cards, hint):
    image = pages_art.cards(split, cards)[0]
    if not split:
        draw = ImageDraw.Draw(image)
        draw.text((512, 90), title, WHITE, font=font(50, "Bold"), anchor="mm")
        draw.text((512, 137), subtitle, GRAY, font=font(22), anchor="mm")
        for i, (words, color) in enumerate(LEGEND):
            baseline = 222 + 35*i
            draw.ellipse((393, baseline - 18, 413, baseline + 2), fill=color)
            draw.text((428, baseline), words, "#aab2bd", font=font(23), anchor="ls")
        draw.text((512, 342), hint, "#aab2bd", font=font(19), anchor="mm")
    return fewer_shades(image, 20, 10)


def backdrops():
    return [backdrop(split, title, subtitle, cards, hint)
            for title, subtitle, cards, hint in SCREENS for split in (False, True)]
