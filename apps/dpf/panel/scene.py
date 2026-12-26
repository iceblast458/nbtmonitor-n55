# SPDX-License-Identifier: GPL-3.0-only
# the digit cells and the baked captions that the cards and pictures share
from draw import font, label, WHITE

LINE = "#6b7480"
CAPTION = "#aab2bd"
GLYPHS = {"big": (28, 52), "monitor": (22, 42)}  # cell width and height of each digit set


# cells and baked text of one baseline, laid out from left to right
class Flow:
    def __init__(self, image, x, baseline, kind, size=26):
        self.image, self.x, self.baseline = image, x, baseline
        self.kind, self.size = kind, size
        self.groups = []

    def text(self, text, pad=7, color=WHITE):
        self.x += pad
        label(self.image, text, self.x, self.baseline, self.size, 0, color)
        self.x += font(self.size).getlength(text)

    def digits(self, model, count, fraction=False, pad=0):
        width, height = GLYPHS[self.kind]
        self.x += pad
        self.groups.append((model, self.kind, count, fraction, round(self.x), self.baseline))
        self.x += count*width + (width + height//4 if fraction else 0)
