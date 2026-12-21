"""DQV Recompiled logo: "DQV" in purple, "R" in orange, drawn from round
strokes (no font), so the art is entirely our own. Writes into OUT:
  logo_wordmark.png   the letters on transparent, 2048 wide
  logo_icon_1024.png  the square icon (dark rounded square)
  dqv.ico             Windows icon, 16 to 256
  android/res/        the APK's resources: launcher icons (legacy mipmaps,
                      adaptive icon on #17121F), the label (runtime/build_android.sh)
  logo.svg            the same letters as vector strokes
"""
import math
import os
import sys

from PIL import Image, ImageDraw

OUT = sys.argv[1]
PURPLE = (142, 68, 217, 255)
ORANGE = (255, 138, 31, 255)
BG = (23, 18, 31, 255)

# letter boxes in a 1000-unit design space, height 300, stroke 58
S = 58.0
H = 300.0
GAP = 40.0
WID = {"D": 190.0, "Q": 215.0, "V": 205.0, "R": 190.0}


def ellipse_pts(cx, cy, rx, ry, a0, a1, n=120):
    return [(cx + rx * math.cos(math.radians(a0 + (a1 - a0) * i / n)),
             cy + ry * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n + 1)]


def letter(ch, x0):
    """The letter's strokes: a list of polylines (centre lines)"""
    w = WID[ch]
    L, R_, T, B = x0 + S / 2, x0 + w - S / 2, S / 2, H - S / 2
    if ch == "D":
        mid = L + (R_ - L) * 0.38
        arc = ellipse_pts(mid, (T + B) / 2, R_ - mid, (B - T) / 2, -90, 90)
        return [[(L, T), (L, B)], [(L, T), (mid, T)] + arc + [(L, B)]]
    if ch == "Q":
        cx, cy = (L + R_) / 2, (T + B) / 2
        ring = ellipse_pts(cx, cy, (R_ - L) / 2, (B - T) / 2, 0, 360, 200)
        return [ring, [(cx + (R_ - L) * 0.12, cy + (B - T) * 0.18), (R_ + S * 0.15, B + S * 0.25)]]
    if ch == "V":
        return [[(L, T), ((L + R_) / 2, B), (R_, T)]]
    if ch == "R":
        M = T + (B - T) * 0.52
        mid = L + (R_ - L) * 0.45
        bowl = ellipse_pts(mid, (T + M) / 2, R_ - mid, (M - T) / 2, -90, 90)
        return [[(L, T), (L, B)], [(L, T), (mid, T)] + bowl + [(L, M)], [(mid - 10, M), (R_, B)]]
    raise ValueError(ch)


def layout():
    x, out = 0.0, []
    for ch in "DQVR":
        out.append((ch, letter(ch, x), ORANGE if ch == "R" else PURPLE))
        x += WID[ch] + GAP
    return out, x - GAP


LETTERS, WIDTH = layout()
# the Q's tail reaches below the baseline; the design box includes it
TOP, BOTTOM = 0.0, H + S * 0.25 + S / 2


def stamp(draw, pts, scale, ox, oy, r, colour):
    for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
        steps = max(1, int(math.hypot(x2 - x1, y2 - y1) * scale / 2))
        for i in range(steps + 1):
            x = ox + (x1 + (x2 - x1) * i / steps) * scale
            y = oy + (y1 + (y2 - y1) * i / steps) * scale
            draw.ellipse((x - r, y - r, x + r, y + r), fill=colour)


def wordmark(size_w, size_h, box_w, ss=4, bg=None, radius=0.0):
    """The letters box_w pixels wide, centred on a size_w x size_h image"""
    W, Hh = size_w * ss, size_h * ss
    im = Image.new("RGBA", (W, Hh), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    if bg:
        d.rounded_rectangle((0, 0, W - 1, Hh - 1), radius=radius * W, fill=bg)
    scale = box_w * ss / WIDTH
    ox = (W - WIDTH * scale) / 2
    oy = (Hh - (BOTTOM - TOP) * scale) / 2 - TOP * scale
    r = S / 2 * scale
    for _, strokes, colour in LETTERS:
        for pts in strokes:
            stamp(d, pts, scale, ox, oy, r, colour)
    return im.resize((size_w, size_h), Image.LANCZOS)


def svg():
    parts = []
    for _, strokes, colour in LETTERS:
        c = "#%02x%02x%02x" % colour[:3]
        for pts in strokes:
            dd = "M" + " L".join("%.1f %.1f" % p for p in pts)
            parts.append(f'<path d="{dd}" stroke="{c}"/>')
    pad = S
    vb = f"{-pad:.0f} {-pad:.0f} {WIDTH + 2 * pad:.0f} {BOTTOM + 2 * pad:.0f}"
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="{vb}">\n'
            f'<g fill="none" stroke-width="{S:.0f}" stroke-linecap="round" stroke-linejoin="round">\n'
            + "\n".join(parts) + "\n</g>\n</svg>\n")


os.makedirs(os.path.join(OUT, "android"), exist_ok=True)
wordmark(2048, int(2048 * (BOTTOM + 2 * S) / (WIDTH + 2 * S)), 2048 - 2 * 2048 * S / (WIDTH + 2 * S)).save(
    os.path.join(OUT, "logo_wordmark.png"))
icon = wordmark(1024, 1024, 860, bg=BG, radius=0.18)
icon.save(os.path.join(OUT, "logo_icon_1024.png"))
# Windows: small sizes drawn from the master, the letters as wide as they can be
ico_sizes = [16, 24, 32, 48, 64, 128, 256]
frames = [wordmark(s, s, s * (0.94 if s <= 32 else 0.86), ss=8, bg=BG, radius=0.18) for s in ico_sizes]
frames[-1].save(os.path.join(OUT, "dqv.ico"), sizes=[(s, s) for s in ico_sizes], append_images=frames[:-1])
# Android: legacy launcher icons, and the adaptive foreground (108 dp, safe zone
# a 66 dp circle; the letters' corners must stay inside it, so 0.54 of 108 dp)
RES = os.path.join(OUT, "android", "res")
for name, px in [("mdpi", 48), ("hdpi", 72), ("xhdpi", 96), ("xxhdpi", 144), ("xxxhdpi", 192)]:
    d = os.path.join(RES, f"mipmap-{name}")
    os.makedirs(d, exist_ok=True)
    wordmark(px, px, px * 0.86, ss=8, bg=BG, radius=0.18).save(os.path.join(d, "ic_launcher.png"))
    fg = round(px * 108 / 48)
    wordmark(fg, fg, fg * 0.54, ss=8).save(os.path.join(d, "ic_launcher_foreground.png"))
ADAPTIVE = ('<?xml version="1.0" encoding="utf-8"?>\n'
            '<!-- made by art/make_logo.py -->\n'
            '<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">\n'
            '    <background android:drawable="@color/ic_launcher_background" />\n'
            '    <foreground android:drawable="@mipmap/ic_launcher_foreground" />\n'
            '</adaptive-icon>\n')
VALUES = {
    "mipmap-anydpi-v26/ic_launcher.xml": ADAPTIVE,
    "mipmap-anydpi-v26/ic_launcher_round.xml": ADAPTIVE,
    "values/ic_launcher_background.xml":
        '<?xml version="1.0" encoding="utf-8"?>\n<!-- made by art/make_logo.py -->\n<resources>\n'
        '    <color name="ic_launcher_background">#%02X%02X%02X</color>\n</resources>\n' % BG[:3],
    "values/strings.xml":
        '<?xml version="1.0" encoding="utf-8"?>\n<!-- made by art/make_logo.py -->\n<resources>\n'
        '    <!-- the short label under the launcher icon (docs/RELEASE.md 3.6) -->\n'
        '    <string name="app_name">DQV Recompiled</string>\n</resources>\n',
}
for rel, text in VALUES.items():
    path = os.path.join(RES, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="\n") as f:
        f.write(text)
with open(os.path.join(OUT, "logo.svg"), "w", newline="\n") as f:
    f.write(svg())
print("ok", WIDTH)
