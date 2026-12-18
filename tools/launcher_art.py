"""The launcher's background, the exe's icon and the Android app's icon, made by the finished game from the player's own data
(nothing of it is in the repository: it shows the game's artwork).

  py tools/launcher_art.py <openassault.exe> <game folder> <out folder> [--android <res folder>]

Writes <out>/launcher/scene.bmp + logo.bmp (a picture of the first level, the launcher's background) and <out>/openassault.ico
(the helicopter of the title picture; copy it into the build folder and build again to put it into the exe). With --android
also mipmap-*/ic_launcher.png and the two layers of the adaptive icon into <res folder>. Needs Pillow."""
import os
import subprocess
import sys
import tempfile
from PIL import Image, ImageDraw, ImageFilter

exe, game, out = (os.path.abspath(a) for a in sys.argv[1:4])
android = sys.argv[sys.argv.index('--android') + 1] if '--android' in sys.argv else None
env = dict(os.environ, SDL_AUDIODRIVER='dummy', XA_NOBOX='1')

with tempfile.TemporaryDirectory() as t:
    env['XA_SAVEDIR'] = t
    # the title picture (DATA\MENU\GFX\TITEL.DAT, 640 x 480)
    subprocess.run([exe, '--game', game, '--nomenu'], env=dict(env, XA_DUMPDAT='DATA\\MENU\\GFX\\TITEL.DAT', XA_DUMPOUT=os.path.join(t, 'title.tga')),
                   timeout=120, capture_output=True)
    title = Image.open(os.path.join(t, 'title.tga')).convert('RGB')
    # a moment of the first mission from behind the helicopter, HD textures on
    with open(os.path.join(t, 'OPENASSAULT.CFG'), 'w') as f:
        f.write('[openassault]\nHDTEXTURES=1\nVIEWDISTANCE=200\n')
    shot = os.path.join(t, 'scene.bmp')
    subprocess.run([exe, '--game', game, '--level', '1', '--chase', '--fly', '0.5,0,0.35,0.15,7', '--size', '1280x720', '--shot', shot],
                   env=dict(env, XA_HUDOFF='1', XA_LANG='EN'), timeout=300, capture_output=True)
    scene = Image.open(shot).convert('RGB')

os.makedirs(os.path.join(out, 'launcher'), exist_ok=True)
# the title picture below its lettering is the background; the in-game picture only where the title is missing
(title.crop((0, 112, 640, 480)) if title else scene).save(os.path.join(out, 'launcher', 'scene.bmp'))
# the logo: the title's lettering, the blue around it black (the launcher shows black as see-through)
logo = title.crop((128, 8, 508, 108))
px = logo.load()
for y in range(logo.height):
    for x in range(logo.width):
        r, g, b = px[x, y]
        k = max(0.0, min(1.0, (r - b - 20) / 60.0))
        px[x, y] = (int(r * k), int(g * k), int(b * k))
logo.save(os.path.join(out, 'launcher', 'logo.bmp'))

# the icon: the helicopter of the title on a dark rounded square with a green light behind it
heli = title.crop((232, 112, 464, 290))


def icon(size, pad=0.0, rounded=True):
    im = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    bg = Image.new('RGBA', (size, size), (10, 22, 18, 255))
    glow = Image.new('L', (size, size), 0)
    ImageDraw.Draw(glow).ellipse([size * .15, size * .12, size * .85, size * .82], fill=150)
    glow = glow.filter(ImageFilter.GaussianBlur(size * .12))
    bg = Image.composite(Image.new('RGBA', (size, size), (40, 170, 100, 255)), bg, glow)
    mask = Image.new('L', (size, size), 0)
    if rounded:
        ImageDraw.Draw(mask).rounded_rectangle([0, 0, size - 1, size - 1], radius=size * .2, fill=255)
    else:
        mask.paste(255, (0, 0, size, size))
    im.paste(bg, (0, 0), mask)
    w = int(size * (1 - 2 * pad))
    h = heli.resize((w, int(w * heli.height / heli.width)), Image.LANCZOS)
    hm = Image.new('L', h.size, 0)
    ImageDraw.Draw(hm).rounded_rectangle([0, 0, h.width - 1, h.height - 1], radius=h.width * .12, fill=255)
    im.paste(h, ((size - w) // 2, (size - h.height) // 2), hm)
    return im


icon(256).save(os.path.join(out, 'openassault.ico'), sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
if android:
    for d, s in (('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)):
        os.makedirs(os.path.join(android, 'mipmap-' + d), exist_ok=True)
        icon(s).save(os.path.join(android, 'mipmap-' + d, 'ic_launcher.png'))
    # adaptive icon (Android 8+): the background and the helicopter as separate layers, 108 dp with the safe middle 66 dp
    os.makedirs(os.path.join(android, 'mipmap-xxxhdpi'), exist_ok=True)
    full = icon(432, pad=0.19, rounded=False)
    bgl = Image.new('RGBA', (432, 432), (10, 22, 18, 255))
    full.save(os.path.join(android, 'mipmap-xxxhdpi', 'ic_launcher_foreground.png'))
    bgl.save(os.path.join(android, 'mipmap-xxxhdpi', 'ic_launcher_background.png'))
    os.makedirs(os.path.join(android, 'mipmap-anydpi-v26'), exist_ok=True)
    with open(os.path.join(android, 'mipmap-anydpi-v26', 'ic_launcher.xml'), 'w') as f:
        f.write('<?xml version="1.0" encoding="utf-8"?>\n<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">\n'
                '    <background android:drawable="@mipmap/ic_launcher_background"/>\n'
                '    <foreground android:drawable="@mipmap/ic_launcher_foreground"/>\n</adaptive-icon>\n')
print('launcher art written to', out)
