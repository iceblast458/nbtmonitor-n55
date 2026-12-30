# SPDX-License-Identifier: GPL-3.0-only
# the fault table's backdrop and the notices over a page
from PIL import Image, ImageDraw

from draw import font, label, GRAY, WHITE
from shapes import Pen, fewer_shades, outlined

SIZE = (480, 298)  # the picture's slot on the page
LINE = "#6b7480"
# where the columns of the table start, and the top of its rows
COLUMNS = (40, 200, 832)
ROWS = (48, 100, 152, 204, 256)


def faults_backdrop(split):
    image = Image.new("RGBA", (690 if split else 1024, 374))
    if split:
        label(image, "Les codes défaut s'affichent en plein écran.", 40, 70, 28, 0, GRAY)
        return fewer_shades(image, 20, 10)
    for name, x in zip(("Code", "Description", "Statut"), COLUMNS):
        label(image, name, x, 37, 23, 0, GRAY)
    for top in ROWS:
        image.alpha_composite(outlined(988, 44, 9, LINE), (18, top))
    return fewer_shades(image, 20, 10)


def rounded_fill(width, height, radius, color):
    shape = Pen(width, height)
    shape.draw.rounded_rectangle([0, 0, width*4 - 1, height*4 - 1], radius*4, color)
    return shape.result()


def notice(title, lines, button=None, edge="#ff9a5a"):
    image = Image.new("RGBA", SIZE)
    image.alpha_composite(rounded_fill(480, 190, 14, (17, 21, 30, 255)), (0, 78))
    image.alpha_composite(outlined(480, 190, 14, edge, 2.4), (0, 78))
    draw = ImageDraw.Draw(image)
    draw.text((240, 122), title, WHITE, font=font(30, "Bold"), anchor="ms")
    for i, line in enumerate(lines):
        draw.text((240, 158 + 29*i), line, "#aab2bd", font=font(23), anchor="ms")
    if button:
        image.alpha_composite(rounded_fill(320, 40, 8, (168, 26, 18, 255)), (80, 214))
        image.alpha_composite(outlined(320, 40, 8, edge, 1.6), (80, 214))
        draw.text((240, 242), button, WHITE, font=font(23, "Bold"), anchor="ms")
    return fewer_shades(image, 20, 10)


# in the order of the page code: ask to clear, clearing
def notices():
    yield notice("Effacer tous les codes défaut ?", ("Ils seront effacés du calculateur moteur.",
                                                     "Un défaut toujours présent reviendra."),
                 "Appuyez encore pour confirmer")
    yield notice("Effacement des codes défaut", ("La liste sera relue dans un instant.",), edge=LINE)
