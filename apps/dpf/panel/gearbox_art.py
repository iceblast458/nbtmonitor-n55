# SPDX-License-Identifier: GPL-3.0-only
# the gearbox page: two tall cards for the clutches beside the picture, their figures written as texts
from PIL import Image

from draw import font, label, WHITE
from shapes import fewer_shades, outlined
from scene import CAPTION, LINE

TITLES = ("Pressions de remplissage", "Temps de remplissage rapide")
CLUTCHES = "ABCDE"
TOP, HEIGHT = 16, 316
TITLE_SIZE = 26
# the baseline of the first clutch and its step: six rows in the fill card (with oil temperature), five in rapid fill
ROWS = ((92, 42), (105, 49))
# the left of each card and its width, in full and in split screen
CARDS = {False: ((18, 300), (706, 300)), True: ((18, 320), (352, 320))}
FIGURE, ROOM = 160, 96  # where a figure starts in its card and the width it has
UNITS = (("mbar", 90), ("ms", 70))  # of each card, and how far right of the figure it stands
TEMP_UNIT, TEMP_AFTER = "°C", 52


def backdrop(split):
    image = Image.new("RGBA", (690 if split else 1024, 374))
    for card, (title, (left, width), (unit, after)) in enumerate(zip(TITLES, CARDS[split], UNITS)):
        image.alpha_composite(outlined(width, HEIGHT, 14, LINE), (left, TOP))
        label(image, title, left + 20, TOP + 40, TITLE_SIZE, 0, WHITE)
        image.alpha_composite(Image.new("RGBA", (width - 40, 2), (107, 116, 128, 140)), (left + 20, TOP + 56))
        row, step = ROWS[card]
        for i, clutch in enumerate(CLUTCHES):
            label(image, "Embrayage " + clutch, left + 20, row + step*i, 28, 0, CAPTION)
            label(image, unit, left + FIGURE + after, row + step*i + 2, 24, 0, CAPTION)
        if card == 0:
            label(image, "Huile BVA", left + 20, row + step*len(CLUTCHES), 28, 0, WHITE)
            label(image, TEMP_UNIT, left + FIGURE + TEMP_AFTER, row + step*len(CLUTCHES) + 2, 24, 0, CAPTION)
    assert font(28).getlength("Embrayage A") < FIGURE - 24
    assert font(28).getlength("Huile BVA") < FIGURE - 24
    return fewer_shades(image, 20, 10)


# for each figure its left in full screen, its left in split screen and the top of its row
def figures():
    for card, ((full, _), (split, _)) in enumerate(zip(CARDS[False], CARDS[True])):
        row, step = ROWS[card]
        for i in range(len(CLUTCHES)):
            yield full + FIGURE, split + FIGURE, row + step*i - 31
    row, step = ROWS[0]
    full, split = CARDS[False][0][0], CARDS[True][0][0]
    yield full + FIGURE, split + FIGURE, row + step*len(CLUTCHES) - 31
