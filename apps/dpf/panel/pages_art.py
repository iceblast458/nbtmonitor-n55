# SPDX-License-Identifier: GPL-3.0-only
# the backdrops and pictures of the engine, turbo, injection, battery and gearbox pages
from pathlib import Path

from PIL import Image, ImageDraw

from draw import font, label, WHITE
from parts import after_value, OUTLINE
from scene import Flow, CAPTION, LINE
from shapes import fewer_shades, outlined, K
import battery_icons as power
import gearbox_art as gearbox
import page_icons as icons
from icons import gauge, thermometer

HERE = Path(__file__).resolve().parent / "renders"
# model, integer cells and whether the card's model has a tenths cell
MODELS = ((39, 2, True), (42, 2, True), (45, 4, False), (49, 3, False), (52, 3, False), (55, 4, False))
DEGREES = "\u00b0C"
CARDS = {
    "engine": (("Temp. liquide refroid.", icons.coolant, DEGREES), ("Température carburant", icons.fuel, DEGREES),
               ("Régime moteur", icons.speed, "tr/min"), ("Pression d'huile", gauge, "bar"),
               ("Pression d'huile cible", icons.target, "bar"), ("Niveau d'huile", icons.level, "mm")),
    "turbo": (("Pression turbo cible", icons.target, "bar"), ("Vitesse turbo", icons.wheel, "ktr/min"),
              ("Débit d'air massique", icons.air, "kg/h"), ("Temp. air d'admission", icons.intake, DEGREES),
              ("Temp. air de suralim.", thermometer, DEGREES), ("Pression ambiante", icons.weather, "mbar")),
    "injectors": (("Quantité injectée", icons.drop, "mg"), ("Consommation carburant", icons.fuel, "l/h"),
                  ("Pression rail", gauge, "bar"), ("Température carburant", thermometer, DEGREES),
                  ("Lambda", icons.lambda_, ""), ("Pression rail cible", icons.target, "bar")),
    "battery": (("Tension batterie", power.bolt, "V"), ("Température batterie", thermometer, DEGREES),
                ("Courant", power.ampere, "A"), ("Courant alternateur", power.alternator, "A"),
                ("Tension moteur", power.chip, "V"), ("Température extérieure", icons.weather, DEGREES))}
PAGES = (*CARDS, "gearbox")
# wide cards whose value has no tenths: the further cell holds a plain digit and the unit moves up to it
CLOSE = {"engine": (0, 1), "turbo": (0, 1), "battery": (1,)}
SLOT, SIZE = (272, 0), (480, 298)  # the place of a picture on the page and its size
CENTRES = {"engine": (512, 103), "turbo": (505, 102), "injectors": (512, 116), "battery": (519, 101),
           "gearbox": (512, 170)}
SCALES = {"engine": 0.78, "turbo": 0.76}  # these two are drawn smaller, to end above the value under them
UNIT_AT = (497, 250)  # right of the three cells of the value under the picture
VALUES = {"engine": (DEGREES, 30, "Huile"), "turbo": ("bar", 30, "Suralimentation"), "battery": ("%", 36, "Charge")}
TIPS = (327, 401, 475, 549, 623, 697)  # the middle of each cylinder's box, under its injector
# the corners of the battery's window, clockwise from the top left, and the slot of its filling
WINDOW = ((468.2, 112.8), (627.1, 99.2), (626.3, 146.2), (468.8, 161.8))
CHARGE_AT, CHARGE_SIZE = (468, 99), (160, 64)
# the layer above the pictures that holds what moves, and the battery's filling
MOVING_AT, MOVING = (344, 18), (404, 250)


# the six cards of a page with the picture between the two columns of a full screen
def cards(split, six):
    image = Image.new("RGBA", (690 if split else 1024, 374))
    columns = (18, 352) if split else (18, 746)
    width = 320 if split else 260
    groups = []
    for index, (name, icon, model, count, fraction, unit) in enumerate(six):
        left, top = columns[index // 3], 16 + 84*(index % 3)
        image.alpha_composite(outlined(width, 74, 11, LINE), (left, top))
        image.alpha_composite(icon(), (left + 14, top + 18))
        label(image, name, left + 64, top + 24, 21, 0, CAPTION)
        flow = Flow(image, left + 64, top + 64, "monitor")
        flow.digits(model, count, fraction)
        flow.text(unit)
        groups += flow.groups
    return image, groups


# where the cells of the six cards go on the full or the split screen
def card_groups(split):
    columns = (18, 352) if split else (18, 746)
    groups = []
    for index, (model, count, fraction) in enumerate(MODELS):
        flow = Flow(None, columns[index // 3] + 64, 16 + 84*(index % 3) + 64, "monitor")
        flow.digits(model, count, fraction)
        groups += flow.groups
    return groups


def backdrop(page, split):
    if page == "gearbox":
        return gearbox.backdrop(split)
    cards_ = []
    for i, (name, icon, unit) in enumerate(CARDS[page]):
        model, count, wide = MODELS[i]
        if i in CLOSE.get(page, ()):
            count, wide = count + 1, False
        cards_.append((name, icon, model, count, wide, unit))
    return fewer_shades(cards(split, cards_)[0], 20, 10)


def text(image, x, baseline, words, size, color=WHITE, weight="Bold", anchor="ls", stroke=2):
    at = (x - SLOT[0], baseline - SLOT[1])
    ImageDraw.Draw(image).text(at, words, color, font=font(size, weight), anchor=anchor, stroke_width=stroke,
                               stroke_fill=OUTLINE)


def blank_picture():
    return Image.new("RGBA", SIZE)


def picture(page, render=None):
    image = blank_picture()
    render = render or Image.open(HERE / f"{page}.png").convert("RGBA")
    if page in SCALES:
        smaller = tuple(round(side*SCALES[page]) for side in render.size)
        render = render.resize(smaller, Image.Resampling.LANCZOS)
    (cx, cy), box = CENTRES[page], render.getbbox()
    left, top = round(cx - render.width/2), round(cy - render.height/2)
    image.alpha_composite(render.crop(box), (left + box[0] - SLOT[0], top + box[1] - SLOT[1]))
    if page in VALUES:
        after_value(image, (UNIT_AT[0] - SLOT[0], UNIT_AT[1] - SLOT[1]), *VALUES[page])
    if page == "injectors":
        for number, x in enumerate(TIPS, 1):
            image.alpha_composite(outlined(70, 62, 8, LINE), (x - 35 - SLOT[0], 227 - SLOT[1]))
            text(image, x, 248, f"Cyl. {number}", 21, CAPTION, "Medium", "ms", 0)
    return fewer_shades(image, 20, 10)


# the battery's window filled from the left: nothing, then ten levels
def charges(steps=10):
    points = [((x - CHARGE_AT[0])*K, (y - CHARGE_AT[1])*K) for x, y in WINDOW]
    top_left, top_right, bottom_right, bottom_left = points
    for step in range(steps + 1):
        image = Image.new("RGBA", (CHARGE_SIZE[0]*K, CHARGE_SIZE[1]*K))
        if step:
            along = step/steps
            top = tuple(a + (b - a)*along for a, b in zip(top_left, top_right))
            bottom = tuple(a + (b - a)*along for a, b in zip(bottom_left, bottom_right))
            draw = ImageDraw.Draw(image)
            draw.polygon([top_left, top, bottom, bottom_left], fill=(129, 196, 255, 120))
            draw.line([top, bottom], fill=(129, 196, 255, 255), width=2*K)
        layer = Image.new("RGBA", MOVING)
        layer.paste(image.resize(CHARGE_SIZE, Image.Resampling.LANCZOS),
                    (CHARGE_AT[0] - MOVING_AT[0], CHARGE_AT[1] - MOVING_AT[1]))
        yield layer
