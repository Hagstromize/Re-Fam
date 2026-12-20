#!/usr/bin/env python3
"""Generates the PNG assets (faceplate + components) for Re-Fam.
Requires Pillow:  pip install pillow
Run from the repo root:  python3 tools/make_assets.py
"""
from PIL import Image, ImageDraw, ImageFont
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "assets")
os.makedirs(os.path.join(OUT, "components"), exist_ok=True)
SS = 8  # supersampling

PX_PER_MM = 240 / 128.5
HP = 8
W = round(HP * 5.08 * PX_PER_MM)
H = 240


def mm(v):
    return v * PX_PER_MM


def font(size, bold=True):
    for p in ("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
              "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"):
        if os.path.exists(p):
            return ImageFont.truetype(p, size)
    return ImageFont.load_default()


def canvas(w, h):
    return Image.new("RGBA", (w * SS, h * SS), (0, 0, 0, 0))


def finish(im, w, h, name):
    im.resize((w, h), Image.LANCZOS).save(os.path.join(OUT, "components", name))


def circle(d, cx, cy, r, fill, outline=None, width=0):
    d.ellipse([(cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS], fill=fill,
              outline=outline, width=int(width * SS))


# ---- components -------------------------------------------------------------
def knob():
    w = h = 23
    im = canvas(w, h); d = ImageDraw.Draw(im)
    circle(d, w / 2, h / 2, 11.3, (60, 60, 66, 255), (200, 200, 205, 255), 0.8)
    circle(d, w / 2, h / 2, 8.2, (127, 127, 135, 255))
    d.rounded_rectangle([(w / 2 - 1.1) * SS, 2.2 * SS, (w / 2 + 1.1) * SS, 10.5 * SS], radius=SS, fill=(255, 255, 255, 255))
    finish(im, w, h, "knob.png")


def jack():
    w, h = 17, 15
    im = canvas(w, h); d = ImageDraw.Draw(im)
    circle(d, w / 2, h / 2, 7.2, (226, 227, 227, 255), (150, 150, 155, 255), 0.6)
    circle(d, w / 2, h / 2, 4.6, (22, 22, 22, 255))
    circle(d, w / 2, h / 2, 2.4, (70, 70, 74, 255))
    finish(im, w, h, "jack.png")


def led():
    w = h = 8
    im = canvas(w, h); d = ImageDraw.Draw(im)
    circle(d, w / 2, h / 2, 3.8, (149, 149, 149, 255), (230, 230, 230, 255), 0.5)
    finish(im, w, h, "led.png")


def button(pressed):
    w = h = 18
    im = canvas(w, h); d = ImageDraw.Draw(im)
    circle(d, w / 2, h / 2, 8.6, (45, 45, 50, 255), (190, 190, 195, 255), 0.8)
    circle(d, w / 2, h / 2, 6.2, (95, 95, 102, 255) if pressed else (150, 150, 158, 255))
    if not pressed:
        circle(d, w / 2 - 1.2, h / 2 - 1.4, 2.4, (190, 190, 198, 255))
    finish(im, w, h, "button_pressed.png" if pressed else "button.png")


def switch(up):
    w, h = 14, 20
    im = canvas(w, h); d = ImageDraw.Draw(im)
    d.rounded_rectangle([1.5 * SS, 1.5 * SS, (w - 1.5) * SS, (h - 1.5) * SS], radius=3 * SS,
                        fill=(40, 40, 45, 255), outline=(190, 190, 195, 255), width=SS)
    circle(d, w / 2, h / 2, 3.2, (20, 20, 22, 255))
    ty = 6.5 if up else h - 6.5
    d.line([(w / 2) * SS, (h / 2) * SS, (w / 2) * SS, ty * SS], fill=(210, 210, 215, 255), width=int(3.6 * SS))
    circle(d, w / 2, ty, 3.4, (235, 235, 240, 255))
    finish(im, w, h, "switch_up.png" if up else "switch_down.png")


# ---- faceplate --------------------------------------------------------------
def panel():
    bg = (27, 28, 33, 255)
    im = Image.new("RGBA", (W * SS, H * SS), bg)
    d = ImageDraw.Draw(im)

    def text(x_mm, y_mm, s, size=7, fill=(235, 235, 235, 255), anchor="mm", bold=True):
        f = font(size * SS, bold)
        d.text((mm(x_mm) * SS, mm(y_mm) * SS), s, font=f, fill=fill, anchor=anchor)

    def line(y_mm, x0=3, x1=37.6, col=(90, 92, 100, 255)):
        d.line([mm(x0) * SS, mm(y_mm) * SS, mm(x1) * SS, mm(y_mm) * SS], fill=col, width=SS)

    amber = (255, 190, 70, 255)
    white = (235, 235, 235, 255)
    grey = (150, 152, 160, 255)

    d.rectangle([0, 0, W * SS - 1, H * SS - 1], outline=(70, 72, 80, 255), width=SS)
    text(20.3, 6.5, "RE-FAM", 11, white)
    text(20.3, 12.2, "DFAM RESET", 6, grey)
    line(15.5)

    text(11, 18.2, "STEPS", 6, white); text(29.6, 18.2, "REWIND", 6, white)
    text(11, 36.0, "PARK", 6, white); text(29.6, 36.0, "SYNC", 6, white)
    text(4.6, 42.2, "1", 5, grey); text(4.6, 48.0, "<1", 5, grey)  # Park: top "1", bottom "before 1"
    line(51.5)

    xs = [8, 16, 24, 32]
    for row, y in enumerate((58, 66)):
        for i, x in enumerate(xs):
            text(x, y - 4.6, str(row * 4 + i + 1), 5, grey)
    text(25.5, 76, "REW", 5, grey, anchor="lm")
    line(80)

    text(11, 82.8, "CLOCK", 6, white); text(29.6, 82.8, "RESET", 6, white)
    # outputs: boxed labels
    for (x, y, s) in ((11, 96.4, "ADVANCE"), (29.6, 96.4, "TRIG"), (20.3, 110.4, "REW GATE")):
        bb = font(6 * SS).getbbox(s)
        w_mm = (bb[2] - bb[0]) / SS / PX_PER_MM + 2.4
        d.rounded_rectangle([mm(x - w_mm / 2) * SS, mm(y - 2.1) * SS, mm(x + w_mm / 2) * SS, mm(y + 2.1) * SS],
                            radius=3 * SS, fill=(55, 45, 25, 255), outline=amber, width=SS)
        text(x, y, s, 6, amber)
    text(20.3, 125.3, "to DFAM >", 5, grey)

    im = im.resize((W, H), Image.LANCZOS).convert("RGB").convert("RGBA")
    im.save(os.path.join(OUT, "refam_panel.png"))


if __name__ == "__main__":
    knob(); jack(); led(); button(False); button(True); switch(True); switch(False); panel()
    print("assets written to", os.path.abspath(OUT), "panel size", (W, H))
