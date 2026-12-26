"""Cover images for four platforms, cropped from one 2560x1440 film frame.

  covers.py frame.ppm out_dir
"""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

FONTS = os.environ.get("NOTO_SERIF_CJK_DIR", "/usr/share/fonts/opentype/noto")
BASE = Image.open(sys.argv[1]).convert("RGB")
OUT = sys.argv[2]
TITLE, SUB = "LIEKKAS", "自制MV"


def font(size):
    return ImageFont.truetype(f"{FONTS}/NotoSerifCJK-SemiBold.ttc", size, index=2)


def crop(w, h):
    bw, bh = BASE.size
    r = w / h
    cw, ch = (bw, round(bw / r)) if bw / bh < r else (round(bh * r), bh)
    x, y = (bw - cw) // 2, (bh - ch) // 2
    return BASE.crop((x, y, x + cw, y + ch)).resize((w, h), Image.LANCZOS)


def shade(im, side):
    w, h = im.size
    y, x = np.mgrid[0:h, 0:w].astype(np.float32)
    x, y = x / w, y / h
    m = 0.50 * np.clip(1 - y / 0.36, 0, 1) ** 0.8 if side == "top" else 0.50 * np.clip(1 - x / 0.46, 0, 1) ** 0.9
    a = np.asarray(im).astype(np.float32) * (1 - m[..., None]) + np.array([14, 16, 48], np.float32) * m[..., None]
    return Image.fromarray(a.astype(np.uint8))


def text_width(d, text, f, spacing):
    return sum(d.textlength(c, font=f) for c in text) + spacing * (len(text) - 1)


def cover(name, w, h, side, title, sub, left=0):
    """title and sub are (font size, letter spacing, baseline y)."""
    im = shade(crop(w, h), side)
    layer = Image.new("RGBA", (w, h))
    d = ImageDraw.Draw(layer)
    for text, (size, spacing, y), colour, nudge in ((TITLE, title, (255, 253, 246, 255), 0),
                                                    (SUB, sub, (255, 214, 150, 255), 4)):
        f = font(size)
        x = left + nudge if side == "left" else (w - text_width(d, text, f, spacing)) / 2
        for c in text:
            d.text((x, y), c, font=f, fill=colour, anchor="ls")
            x += d.textlength(c, font=f) + spacing
    shadow = Image.new("RGBA", (w, h), (4, 8, 24, 0))
    blur = layer.getchannel("A").filter(ImageFilter.GaussianBlur(max(6, title[0] * 0.10)))
    shadow.putalpha(blur.point(lambda v: min(255, int(v * 1.25))))
    im = Image.alpha_composite(Image.alpha_composite(im.convert("RGBA"), shadow), layer).convert("RGB")
    im.save(os.path.join(OUT, f"cover_{name}_{w}x{h}.jpg"), quality=94, subsampling=0)


os.makedirs(OUT, exist_ok=True)
for platform in ("bilibili", "shipinhao", "douyin"):
    cover(platform, 1920, 1080, "left", (130, 8, 545), (74, 14, 652), left=96)
cover("bilibili", 1440, 1080, "left", (100, 3, 545), (60, 12, 636), left=60)
cover("shipinhao", 1080, 1260, "top", (150, 18, 205), (64, 16, 302))
for platform in ("xiaohongshu", "douyin"):
    cover(platform, 1080, 1440, "top", (156, 18, 235), (68, 16, 340))
