# SPDX-License-Identifier: GPL-3.0-only
# the backdrops of the welcome page: the car and how the app is used
from PIL import Image, ImageDraw

from draw import font, WHITE
from parts import AMBER
from shapes import Pen, fewer_shades
import car_art
import icons

HEADLINE = "Diagnostic en direct - BMW essence"
STEPS = (("Choisissez une page avec", "les boutons de gauche."),
         ("Les valeurs arrivent en", "quelques secondes."),
         ("Codes défaut : appuyez", "encore pour la suite."),
         ("La dernière page ouverte", "revient à la prochaine visite."))
PAGES = ("Moteur", "Turbo", "Injection", "Batterie", "Boîte", "Défauts")
TEXT = "#dfe4ea"


def write(image, x, baseline, words, size, color=WHITE, weight="Medium", anchor="ls"):
    ImageDraw.Draw(image).text((x, baseline), words, color, font=font(size, weight), anchor=anchor)


def how_to(image):
    write(image, 20, 34, HEADLINE, 30, WHITE, "Bold")
    write(image, 20, 76, "Mode d'emploi", 26, AMBER, "Bold")
    for n, lines in enumerate(STEPS):
        top = 87 + 52*n
        dot = Pen(24, 24, "#e2282e")
        dot.dot(12, 12, 11)
        dot.draw.text((48, 50), str(n + 1), WHITE, font=font(60, "Bold"), anchor="mm")
        image.alpha_composite(dot.result(), (20, top + 10))
        write(image, 54, top + 19, lines[0], 22, TEXT)
        write(image, 54, top + 42, lines[1], 22, TEXT)


def page_marks(image):
    drawn = (icons.toolbar_engine(), icons.toolbar_turbo(), icons.toolbar_injector(),
             icons.toolbar_battery(), icons.toolbar_gearbox(), icons.toolbar_faults())
    for i, (name, icon) in enumerate(zip(PAGES, drawn)):
        middle = image.width // 2 + (2*i - len(PAGES) + 1)*33
        image.alpha_composite(icon.resize((44, 34), Image.Resampling.LANCZOS), (middle - 22, 306))
        write(image, middle, 367, name, 17, "#c3cad3", "Medium", "ms")


# the closed car, with its lamps lit when the real ones are on; what opens and the pressures lie above it.
# the beams keep finer shades than the rest, so that they fade without rings
def backdrop(lights):
    image = car_art.layer("car")
    car_art.unlit_lamps(image)
    how_to(image)
    page_marks(image)
    image = fewer_shades(image, 20, 10)
    if lights:
        lit = fewer_shades(car_art.head_lamps(), 8, 12)
        lit.alpha_composite(image)
        car_art.lamps(lit)
        image = lit
    return image


def split_backdrop():
    image = Image.new("RGBA", (690, 374))
    how_to(image)
    return fewer_shades(image, 20, 10)
