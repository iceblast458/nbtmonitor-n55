# SPDX-License-Identifier: GPL-3.0-only
# the fault table's backdrop
from PIL import Image

from draw import label, GRAY
from shapes import fewer_shades, outlined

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
