"""Draws the title and the end credit as 1920x1080 8-bit masks (title.raw, credit.raw)."""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

FONTS = os.environ.get("NOTO_SERIF_CJK_DIR", "/usr/share/fonts/opentype/noto")
out = sys.argv[1]


def font(weight, size):
    return ImageFont.truetype(f"{FONTS}/NotoSerifCJK-{weight}.ttc", size, index=2)  # index 2 = SC


def tracked(d, cx, y, text, f, spacing):
    x = cx - (sum(d.textlength(c, font=f) for c in text) + spacing * (len(text) - 1)) / 2
    for c in text:
        d.text((x, y), c, font=f, fill=255)
        x += d.textlength(c, font=f) + spacing


def mask(name, lines):
    im = Image.new("L", (1920, 1080))
    d = ImageDraw.Draw(im)
    for y, text, weight, size, spacing in lines:
        tracked(d, 960, y, text, font(weight, size), spacing)
    np.array(im).tofile(os.path.join(out, name))


mask("title.raw", [(205, "LIEKKAS", "Regular", 96, 58)])
mask("credit.raw", [(455, "Liekkas", "Light", 72, 12), (585, "词曲 · 演唱　Sofia Jannok", "Regular", 32, 6)])
