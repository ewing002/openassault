"""Builds the Android version: the native libraries (CMake, NDK), then the APK with the SDK's own tools (aapt2, javac, d8,
zipalign, apksigner), signed with the debug key. Usage: py android/tools/build.py [--no-native]
The APK holds no original game data; the player imports his own copy in the launcher."""
import glob, io, os, shutil, subprocess, sys, zipfile
from xml.sax.saxutils import escape
from PIL import Image, ImageDraw
A = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
SRC = os.path.dirname(A)
SDL = SRC + '/build/sdl2-src'
W = os.environ.get('OA_ANDROID_BUILD', 'D:/ai/workdir/openassault/android')
OUT = os.environ.get('OA_ANDROID_OUT', 'D:/ai/compiled/Extreme Assault Android')
SDK, NDK = 'C:/Android', 'C:/Android/ndk/27.2.12479018'
BT, PLAT = sorted(glob.glob(SDK + '/build-tools/*'))[-1], SDK + '/platforms/android-35/android.jar'
JDK = sorted(glob.glob('C:/Program Files/Eclipse Adoptium/jdk-17*'))[-1]
STRIP = glob.glob(NDK + '/toolchains/llvm/prebuilt/*/bin/llvm-strip.exe')[0]
NATIVE = W + '/native'
os.environ['JAVA_HOME'] = JDK
os.environ['PATH'] = os.path.join(JDK, 'bin') + os.pathsep + os.environ['PATH']

VER, VC = '1.6.0', 2          # the version: the same as VERSION in src/launcher/launcher.c
ART = os.environ.get('OA_ART', 'D:/ai/workdir/openassault/art')   # tools/launcher_art.py: pictures and icon from the player's own game
PCEXE = SRC + '/build/openassault.exe'
GAME = os.path.dirname(SRC)


def run(*a, **k):
    subprocess.check_call([str(x) for x in a], **k)


def files(p):
    return glob.glob(p, recursive=True)


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data if isinstance(data, bytes) else data.encode('utf-8'))


def icon(path):
    """A helicopter from the side with a sight (drawn here, nothing of the original's)."""
    n = 768
    im = Image.new('RGB', (n, n), (10, 34, 24))
    d = ImageDraw.Draw(im)
    for i in range(n):
        d.line([(0, i), (n, i)], fill=(20 + i // 10, 60 + i // 6, 70 + i // 5))
    d.polygon([(0, n * .72), (n * .3, n * .5), (n * .55, n * .7), (n * .8, n * .46), (n, n * .62), (n, n), (0, n)], fill=(16, 44, 28))
    body = (214, 240, 224)
    d.ellipse([n * .20, n * .38, n * .60, n * .64], fill=body)
    d.polygon([(n * .5, n * .44), (n * .88, n * .42), (n * .88, n * .47), (n * .5, n * .58)], fill=body)
    d.polygon([(n * .82, n * .44), (n * .90, n * .30), (n * .94, n * .30), (n * .89, n * .47)], fill=body)
    d.rectangle([n * .385, n * .30, n * .415, n * .40], fill=body)
    d.rounded_rectangle([n * .06, n * .275, n * .74, n * .305], 10, fill=body)
    d.rounded_rectangle([n * .24, n * .69, n * .58, n * .715], 8, fill=body)
    d.line([(n * .32, n * .62), (n * .30, n * .70)], fill=body, width=14)
    d.line([(n * .48, n * .62), (n * .50, n * .70)], fill=body, width=14)
    d.pieslice([n * .22, n * .40, n * .46, n * .62], 180, 270, fill=(24, 96, 90))
    x, y, g = n * .70, n * .74, (70, 255, 150)
    d.ellipse([x - 110, y - 110, x + 110, y + 110], outline=g, width=16)
    for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        d.line([(x + a * 55, y + b * 55), (x + a * 150, y + b * 150)], fill=g, width=16)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    im.resize((192, 192), Image.LANCZOS).save(path)


def native():
    if not os.path.exists(NATIVE + '/build.ninja'):
        run('cmake', '-S', A, '-B', NATIVE, '-G', 'Ninja', '-DCMAKE_TOOLCHAIN_FILE=' + NDK + '/build/cmake/android.toolchain.cmake',
            '-DANDROID_ABI=arm64-v8a', '-DANDROID_PLATFORM=android-26', '-DANDROID_STL=c++_static', '-DCMAKE_BUILD_TYPE=Release')
    run('cmake', '--build', NATIVE, '--target', 'main', 'SDL2')


def package():
    w = W + '/apk'
    shutil.rmtree(w, ignore_errors=True)
    os.makedirs(w + '/classes')
    res = w + '/res'
    write(res + '/values/strings.xml', '<?xml version="1.0" encoding="utf-8"?>\n<resources><string name="app_name" translatable="false">OpenAssault</string></resources>\n')
    style = ('<resources><style name="Theme" parent="android:Theme.Material.NoActionBar.Fullscreen">'
             '<item name="android:windowBackground">@android:color/black</item>%s</style></resources>')
    write(res + '/values/styles.xml', style % '')
    write(res + '/values-v28/styles.xml', style % '<item name="android:windowLayoutInDisplayCutoutMode">shortEdges</item>')
    # the icon from the title picture of the player's own game (not in the repository); a drawn one without it
    if not os.path.isdir(ART + '/res') and os.path.exists(PCEXE) and os.path.isdir(GAME + '/DATA'):
        run(sys.executable, SRC + '/tools/launcher_art.py', PCEXE, GAME, ART, '--android', ART + '/res')
    if os.path.isdir(ART + '/res'):
        shutil.copytree(ART + '/res', res, dirs_exist_ok=True)
    else:
        icon(res + '/mipmap-xxhdpi/ic_launcher.png')
    run(BT + '/aapt2.exe', 'compile', '--dir', res, '-o', w + '/res.zip')
    run(BT + '/aapt2.exe', 'link', '-I', PLAT, '--manifest', A + '/app/AndroidManifest.xml', '--java', w + '/gen', '--version-code', str(VC), '--version-name', VER,
        '-o', w + '/base.apk', w + '/res.zip')
    src = w + '/sources.txt'
    java = files(SDL + '/android-project/app/src/main/java/**/*.java') + files(A + '/app/java/**/*.java') + files(w + '/gen/**/*.java')
    write(src, '\n'.join('"%s"' % f.replace('\\', '/') for f in java))
    run(JDK + '/bin/javac.exe', '-nowarn', '-encoding', 'UTF-8', '--release', '11', '-cp', PLAT, '-d', w + '/classes', '@' + src)
    run(JDK + '/bin/jar.exe', 'cf', w + '/app.jar', '-C', w + '/classes', '.')
    run(BT + '/d8.bat', '--release', '--min-api', '26', '--lib', PLAT, '--output', w, w + '/app.jar')
    lang = io.BytesIO()
    with zipfile.ZipFile(lang, 'w', zipfile.ZIP_DEFLATED) as z:
        for f in files(SRC + '/lang/**/*'):
            if os.path.isfile(f):
                z.write(f, os.path.relpath(f, SRC + '/lang').replace('\\', '/'))
    with zipfile.ZipFile(w + '/base.apk', 'a', zipfile.ZIP_DEFLATED) as z:
        z.write(w + '/classes.dex', 'classes.dex')
        for f in ('libmain.so', 'libSDL2.so'):
            run(STRIP, '-o', w + '/' + f, files(NATIVE + '/**/' + f)[0])
            z.write(w + '/' + f, 'lib/arm64-v8a/' + f)
        z.writestr('assets/lang.zip', lang.getvalue())
        # the launcher's texts (lang/<code>.txt, lang/game/<code>.txt; org.portui.Lang copies them out), the templates for translators,
        # the manual, and the launcher's pictures made from the player's game (not in the repository)
        for f in files(SRC + '/lang/*.txt') + files(SRC + '/lang/game/*.txt'):
            z.write(f, 'assets/lang/' + os.path.relpath(f, SRC + '/lang').replace('\\', '/'))
        tmpl = w + '/templates'
        os.makedirs(tmpl, exist_ok=True)
        run(sys.executable, A + '/tools/lang_templates.py', tmpl)
        for n in ('lang_template.txt', 'lang_template_game.txt'):
            z.write(tmpl + '/' + n, 'assets/' + n)
        if os.path.exists(SRC + '/docs/manual.html'):
            z.write(SRC + '/docs/manual.html', 'assets/manual.html')
        for n in ('scene', 'logo'):                     # (org.portui.PortLauncher reads assets/data/launcher_<n>.bmp)
            if os.path.exists(ART + '/launcher/' + n + '.bmp'):
                z.write(ART + '/launcher/' + n + '.bmp', 'assets/data/launcher_' + n + '.bmp')
        z.write(SDL + '/LICENSE.txt', 'assets/LICENSE-SDL2.txt')
    run(BT + '/zipalign.exe', '-f', '-P', '16', '4', w + '/base.apk', w + '/aligned.apk')
    out = OUT + '/OpenAssault.apk'
    os.makedirs(OUT, exist_ok=True)
    run(BT + '/apksigner.bat', 'sign', '--ks', os.path.expanduser('~/.android/debug.keystore'), '--ks-pass', 'pass:android', '--out', out, w + '/aligned.apk')
    if os.path.exists(out + '.idsig'):
        os.remove(out + '.idsig')
    print(out, os.path.getsize(out))


if '--no-native' not in sys.argv:
    native()
package()
