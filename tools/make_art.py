"""Draws OpenAssault's own pictures: the launcher background and logo, the exe icon and the Android icons.

Everything here is drawn from code (no picture of the original game is used), so the result may go into the repo and the
releases. It only resembles the game's mood: a night attack by a helicopter, missiles and an explosion over mountains.

usage: py tools/make_art.py [out, default: art/ in the repo]
writes <out>/launcher/scene.bmp, <out>/launcher/logo.bmp, <out>/openassault.ico, <out>/android/res/mipmap-*/...
Needs Pillow. The same seed gives the same pictures."""
import math, os, random, sys
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, 'art')
FONTS = os.path.join(os.environ.get('WINDIR', 'C:/Windows'), 'Fonts')
random.seed(1997)


def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(len(a)))


def vgrad(w, h, stops):
    """A vertical gradient through (position 0..1, colour) stops."""
    im = Image.new('RGB', (w, h))
    px = im.load()
    for y in range(h):
        t = y / max(1, h - 1)
        for i in range(len(stops) - 1):
            if stops[i][0] <= t <= stops[i + 1][0]:
                c = lerp(stops[i][1], stops[i + 1][1], (t - stops[i][0]) / max(1e-6, stops[i + 1][0] - stops[i][0]))
                break
        for x in range(w):
            px[x, y] = c
    return im


def glow(size, cx, cy, r, colour, blur):
    """An additive light: a filled circle, blurred."""
    im = Image.new('RGB', size)
    ImageDraw.Draw(im).ellipse((cx - r, cy - r, cx + r, cy + r), fill=colour)
    return im.filter(ImageFilter.GaussianBlur(blur))


# ---------------------------------------------------------------- the helicopter (own design, side view, nose left)
BODY = [(-62, 4), (-52, 13), (-30, 18), (-8, 19), (18, 15), (40, 9), (70, 6), (98, 4), (104, 1), (100, -3),
        (70, -4), (42, -6), (28, -11), (14, -17), (-12, -17), (-24, -12), (-40, -9), (-54, -3)]
CANOPY = [(-55, -2), (-41, -9), (-25, -11), (-27, -1), (-48, 2)]
HUMP = [(-14, -17), (14, -17), (22, -13), (-18, -13)]
WING = [(-14, 5), (14, 5), (26, 21), (0, 21)]
FIN = [(86, -3), (102, -26), (110, -26), (104, 1)]
POD1 = [(-6, 21), (22, 21), (24, 25), (-4, 25)]
POD2 = [(4, 25), (28, 25), (30, 29), (6, 29)]


def heli(scale, angle, rotor=True):
    """The helicopter on a transparent layer; returns (image, (centre x, centre y) inside it)."""
    s = 4 * scale                                       # drawn at 4x, shrunk at the end (smooth edges)
    size = int(300 * s / 4) * 4
    im = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    c = size / 2
    ca, sa = math.cos(math.radians(angle)), math.sin(math.radians(angle))

    def tr(pts, dx=0, dy=0):
        return [(c + ((x + dx) * ca - (y + dy) * sa) * s, c + ((x + dx) * sa + (y + dy) * ca) * s) for x, y in pts]

    if rotor:                                           # the blur of the main rotor: a thin bright disc seen edge-on
        disc = Image.new('RGBA', im.size, (0, 0, 0, 0))
        dd = ImageDraw.Draw(disc)
        pts = [(math.cos(t / 40 * math.pi * 2) * 118, -24 + math.sin(t / 40 * math.pi * 2) * 7) for t in range(40)]
        dd.polygon(tr(pts), fill=(170, 200, 255, 70))
        dd.line(tr([(-118, -24), (118, -24)]), fill=(220, 235, 255, 120), width=max(1, int(s * 0.8)))
        im = Image.alpha_composite(im, disc.filter(ImageFilter.GaussianBlur(s * 0.8)))
        d = ImageDraw.Draw(im)
        d.line(tr([(0, -17), (0, -24)]), fill=(25, 30, 45, 255), width=int(s * 3))
        tail = [(math.cos(t / 24 * math.pi * 2) * 12 + 104, -14 + math.sin(t / 24 * math.pi * 2) * 12) for t in range(24)]
        d.polygon(tr(tail), fill=(170, 200, 255, 50))
    d.polygon(tr(FIN), fill=(30, 38, 60, 255))
    d.polygon(tr(BODY), fill=(42, 52, 80, 255))
    d.polygon(tr(BODY[:9] + [(70, 0), (40, 2), (18, 6), (-8, 9), (-30, 9), (-52, 8)]), fill=(28, 34, 54, 255))  # shade below
    d.polygon(tr(HUMP), fill=(52, 64, 96, 255))
    d.polygon(tr(WING), fill=(24, 30, 48, 255))
    d.polygon(tr(POD1), fill=(60, 66, 80, 255))
    d.polygon(tr(POD2), fill=(60, 66, 80, 255))
    d.polygon(tr(CANOPY), fill=(255, 176, 60, 255))
    d.polygon(tr([(-50, -1), (-41, -7), (-33, -8), (-44, 0)]), fill=(255, 236, 170, 255))   # glint on the glass
    trim = [(-54, -3), (-40, -9), (-24, -12), (-12, -17), (14, -17), (28, -11), (42, -6), (70, -4), (100, -3)]
    d.line(tr(trim), fill=(250, 170, 60, 255), width=int(s * 1.3), joint='curve')        # warm light on the top edge
    d.line(tr([(86, -3), (102, -26), (110, -26)]), fill=(250, 170, 60, 255), width=int(s * 1.1))
    d.line(tr([(-48, 15), (-62, 22)]), fill=(20, 22, 30, 255), width=int(s * 2.2))          # the chin gun
    for x0 in (-20, 6, 30, 56):                                                               # panel lines
        d.line(tr([(x0, -12 if x0 < 30 else -5), (x0 - 2, 14 if x0 < 30 else 6)]), fill=(22, 26, 40, 255), width=max(1, int(s * 0.6)))
    small = im.resize((size // 4, size // 4), Image.LANCZOS)
    return small, (size // 8, size // 8)


def missile(d, x, y, ang, length, s=1.0):
    """A missile flying along ang (degrees) with its nose at (x, y), on an RGBA draw."""
    ca, sa = math.cos(math.radians(ang)), math.sin(math.radians(ang))

    def p(u, v):
        return (x + (u * ca - v * sa) * s, y + (u * sa + v * ca) * s)
    L = length
    d.polygon([p(0, 0), p(-8, -3.2), p(-L, -3.2), p(-L, 3.2), p(-8, 3.2)], fill=(36, 40, 56, 255))
    d.polygon([p(-L + 2, -3), p(-L - 6, -11), p(-L - 9, -11), p(-L - 5, -3)], fill=(28, 30, 44, 255))
    d.polygon([p(-L + 2, 3), p(-L - 6, 11), p(-L - 9, 11), p(-L - 5, 3)], fill=(28, 30, 44, 255))
    d.line([p(-6, -3), p(-L, -3)], fill=(160, 170, 200, 255), width=max(1, int(s)))
    return p(-L - 4, 0)


def scene():
    W, H, k = 640, 368, 2
    w, h = W * k, H * k
    im = vgrad(w, h, [(0, (6, 10, 30)), (0.45, (16, 30, 72)), (0.7, (34, 62, 120)), (1, (14, 22, 48))])
    d = ImageDraw.Draw(im)
    for _ in range(260):                                # stars, fewer near the horizon
        x, y = random.randrange(w), int(random.random() ** 1.8 * h * 0.6)
        b = random.randint(90, 230)
        d.point((x, y), fill=(b, b, min(255, b + 20)))
    # mountain ridges, far (light) to near (dark): a few sines for the big shapes, a random walk for the rocks
    for depth, (base, amp, col) in enumerate([(0.60, 0.09, (32, 52, 100)), (0.71, 0.10, (20, 32, 68)), (0.85, 0.08, (9, 13, 30))]):
        ph = [random.uniform(0, math.tau) for _ in range(3)]
        pts, j = [(0, h)], 0.0
        for x in range(0, w + 4 * k, 4 * k):
            t = x / w * math.tau
            j = max(-1, min(1, j + random.uniform(-0.35, 0.35)))
            y = base + amp * (0.55 * math.sin(t * (1.3 + depth) + ph[0]) + 0.3 * abs(math.sin(t * (3.1 + depth) + ph[1])) * -1
                              + 0.15 * math.sin(t * 7.7 + ph[2]) + 0.12 * j)
            pts.append((x, y * h))
        pts.append((w, h))
        d.polygon(pts, fill=col)
        if depth < 2:                                   # moonlit crests
            d.line(pts[1:-1], fill=lerp(col, (120, 150, 210), 0.45), width=k)

    # the explosion (lower left): a fireball of glowing puffs with smoke, a few sparks, and its light on the scene
    ex, ey = int(w * 0.25), int(h * 0.72)
    light = Image.new('RGB', im.size)
    for r, col, b in [(380, (70, 30, 8), 140), (200, (150, 60, 14), 60)]:
        light = ImageChops.add(light, glow(im.size, ex, ey, r, col, b))
    fire = Image.new('RGB', im.size)
    fd = ImageDraw.Draw(fire)
    for _ in range(22):                                 # puffs: red outside, yellow in the middle
        a, r = random.uniform(0, math.tau), random.uniform(0, 70) * k / 2
        x, y, rr = ex + math.cos(a) * r * 1.3, ey + math.sin(a) * r * 0.9, random.uniform(30, 60) * k / 2
        t = 1 - r / (70 * k / 2)
        fd.ellipse((x - rr, y - rr, x + rr, y + rr), fill=lerp((170, 50, 10), (255, 170, 50), t))
    fire = fire.filter(ImageFilter.GaussianBlur(10 * k / 2))
    fire = ImageChops.add(fire, glow(im.size, ex, ey, 40 * k / 2, (255, 235, 170), 18 * k / 2))
    rays = Image.new('RGB', im.size)
    rd = ImageDraw.Draw(rays)
    for _ in range(34):                                 # sparks flying out
        a, r0 = random.uniform(0, math.tau), random.uniform(50, 90)
        r1 = r0 + random.uniform(40, 170)
        rd.line([(ex + math.cos(a) * r0, ey + math.sin(a) * r0 * 0.8), (ex + math.cos(a) * r1, ey + math.sin(a) * r1 * 0.8)],
                fill=(255, random.randint(150, 210), 70), width=random.choice((1, 2, 2)))
    light = ImageChops.add(light, rays.filter(ImageFilter.GaussianBlur(1.0)))
    im = ImageChops.add(im, light)
    smoke = Image.new('L', im.size)                      # dark smoke rising behind the fire
    sd = ImageDraw.Draw(smoke)
    for _ in range(14):
        x, y, rr = ex + random.uniform(-90, 90), ey - random.uniform(40, 170), random.uniform(30, 60)
        sd.ellipse((x - rr, y - rr, x + rr, y + rr), fill=random.randint(70, 130))
    im = Image.composite(Image.new('RGB', im.size, (22, 18, 24)), im, smoke.filter(ImageFilter.GaussianBlur(18)))
    im = ImageChops.add(im, fire)
    d = ImageDraw.Draw(im)
    for _ in range(26):                                 # debris
        a, r = random.uniform(0, math.tau), random.uniform(40, 260)
        x, y, s = ex + math.cos(a) * r, ey + math.sin(a) * r * 0.8, random.uniform(4, 11)
        d.polygon([(x + math.cos(t) * s * random.uniform(0.5, 1), y + math.sin(t) * s * random.uniform(0.5, 1)) for t in (0, 2, 3.5, 5)],
                  fill=(20, 16, 18))

    # the helicopter (upper right, diving to the left) and its two missiles with their smoke trails
    over = Image.new('RGBA', im.size, (0, 0, 0, 0))
    hl, (hx, hy) = heli(2.6 * k / 2, -14)
    cx, cy = int(w * 0.66), int(h * 0.3)
    trails = Image.new('RGB', im.size)
    td = ImageDraw.Draw(trails)
    od = ImageDraw.Draw(over)
    for (mx, my, ang, start) in [(w * 0.46, h * 0.6, 152, (cx - 40 * k, cy + 40 * k)), (w * 0.55, h * 0.72, 140, (cx + 10 * k, cy + 52 * k))]:
        ang = math.degrees(math.atan2(my - start[1], mx - start[0]))   # along its own smoke trail
        tail = missile(od, mx, my, ang, 34, s=1.6 * k)
        for wd, col in [(18 * k, (60, 60, 90)), (6 * k, (200, 200, 230)), (2 * k, (255, 250, 230))]:
            td.line([start, tail], fill=col, width=wd)
        trails = ImageChops.add(trails, glow(im.size, int(tail[0]), int(tail[1]), 9 * k, (255, 200, 120), 5 * k))
        td = ImageDraw.Draw(trails)
    im = ImageChops.add(im, trails.filter(ImageFilter.GaussianBlur(3 * k)))
    over.alpha_composite(hl, (cx - hx, cy - hy))
    im = Image.alpha_composite(im.convert('RGBA'), over).convert('RGB')
    flash = glow(im.size, cx - 70 * k, cy + 20 * k, 10 * k, (255, 220, 140), 6 * k)   # the muzzle flash of the chin gun
    im = ImageChops.add(im, flash)
    return im.resize((W, H), Image.LANCZOS)


# ---------------------------------------------------------------- the logo
def logo():
    W, H, k = 380, 100, 4
    w, h = W * k, H * k
    mask = Image.new('L', (w, h))
    md = ImageDraw.Draw(mask)
    # the badge: three chevrons and a rotor bar, own design
    bx, by, bs = 8 * k, 6 * k, 88 * k
    for i in range(3):
        y0 = by + bs * (0.30 + i * 0.22)
        md.polygon([(bx + bs * 0.08, y0 + bs * 0.18), (bx + bs * 0.5, y0 - bs * 0.06), (bx + bs * 0.92, y0 + bs * 0.18),
                    (bx + bs * 0.92, y0 + bs * 0.30), (bx + bs * 0.5, y0 + bs * 0.06), (bx + bs * 0.08, y0 + bs * 0.30)], fill=255)
    md.rectangle((bx + bs * 0.02, by + bs * 0.08, bx + bs * 0.98, by + bs * 0.15), fill=255)
    md.rectangle((bx + bs * 0.46, by + bs * 0.08, bx + bs * 0.54, by + bs * 0.30), fill=255)
    f1 = ImageFont.truetype(os.path.join(FONTS, 'impact.ttf'), 34 * k)
    f2 = ImageFont.truetype(os.path.join(FONTS, 'impact.ttf'), 54 * k)
    md.text((104 * k, 2 * k), 'OPEN', font=f1, fill=255)
    md.text((104 * k, 34 * k), 'ASSAULT', font=f2, fill=255)
    mask = mask.transform(mask.size, Image.AFFINE, (1, 0.22, -0.22 * h * 0.5, 0, 1, 0), Image.BICUBIC)  # lean forward
    outline = mask.filter(ImageFilter.MaxFilter(4 * k - 1))
    fill = vgrad(w, h, [(0, (255, 236, 130)), (0.45, (255, 160, 40)), (0.75, (226, 92, 16)), (1, (150, 40, 8))])
    im = Image.new('RGB', (w, h))
    im.paste((92, 26, 6), (0, 0), outline)
    im.paste(fill, (0, 0), mask)
    shine = Image.new('L', (w, h))                      # a thin highlight across the upper half
    ImageDraw.Draw(shine).rectangle((0, int(h * 0.38), w, int(h * 0.43)), fill=80)
    im = Image.composite(ImageChops.add(im, Image.new('RGB', (w, h), (60, 60, 40))), im, ImageChops.multiply(shine, mask))
    return im.resize((W, H), Image.LANCZOS)


# ---------------------------------------------------------------- icons
def icon_bg(size, rounded=True):
    bg = vgrad(size, size, [(0, (18, 30, 70)), (1, (8, 12, 30))])
    bg = ImageChops.add(bg, glow((size, size), int(size * 0.5), int(size * 0.62), int(size * 0.3), (150, 70, 20), size * 0.16))
    im = bg.convert('RGBA')
    if rounded:
        m = Image.new('L', (size * 4, size * 4))
        ImageDraw.Draw(m).rounded_rectangle((0, 0, size * 4 - 1, size * 4 - 1), radius=size * 4 * 0.2, fill=255)
        im.putalpha(m.resize((size, size), Image.LANCZOS))
    return im


def icon_fg(size, pad):
    im = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    inner = size * (1 - 2 * pad)
    hl, (hx, hy) = heli(inner / 185, -10)
    im.alpha_composite(hl, (int(size / 2 - hx - inner * 0.03), int(size / 2 - hy + inner * 0.04)))
    return im


def icon(size):
    big = size * 2
    im = icon_bg(big)
    im.alpha_composite(icon_fg(big, 0.04))
    return im.resize((size, size), Image.LANCZOS)


def main():
    os.makedirs(os.path.join(OUT, 'launcher'), exist_ok=True)
    scene().save(os.path.join(OUT, 'launcher', 'scene.bmp'))
    logo().save(os.path.join(OUT, 'launcher', 'logo.bmp'))
    icon(256).save(os.path.join(OUT, 'openassault.ico'), sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
    res = os.path.join(OUT, 'android', 'res')
    for dpi, s in (('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)):
        os.makedirs(os.path.join(res, 'mipmap-' + dpi), exist_ok=True)
        icon(s).save(os.path.join(res, 'mipmap-' + dpi, 'ic_launcher.png'))
    # adaptive icon (Android 8+): 108 dp layers, the helicopter inside the safe middle 66 dp
    icon_fg(432, 0.19).save(os.path.join(res, 'mipmap-xxxhdpi', 'ic_launcher_foreground.png'))
    icon_bg(432, rounded=False).convert('RGB').save(os.path.join(res, 'mipmap-xxxhdpi', 'ic_launcher_background.png'))
    os.makedirs(os.path.join(res, 'mipmap-anydpi-v26'), exist_ok=True)
    with open(os.path.join(res, 'mipmap-anydpi-v26', 'ic_launcher.xml'), 'w', newline='\n') as f:
        f.write('<?xml version="1.0" encoding="utf-8"?>\n<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">\n'
                '    <background android:drawable="@mipmap/ic_launcher_background"/>\n'
                '    <foreground android:drawable="@mipmap/ic_launcher_foreground"/>\n</adaptive-icon>\n')
    print('pictures written to', OUT)


if __name__ == '__main__':
    main()
