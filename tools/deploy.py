"""Install a freshly built openassault.exe into the player's game folder.

usage: py tools/deploy.py <path\\to\\openassault.exe> [game root, default: the folder above openassault-src]
Copies the exe (the launcher is part of it since 1.6) to <root>\\openassault\\ and <root>\\openassault\\bin\\, with the
translations (lang\\), the manual (docs\\manual.html) and the launcher's pictures (art\\launcher\\, our own drawings made by
tools/make_art.py), and replaces the exe, lang, manual and pictures inside <root>\\OpenAssault.zip. The common start folder
D:\\ai\\compiled\\Extreme Assault gets the same plus xa_check.exe and the Android APK; there SAVEGAME\\LAUNCHER.CFG GAMEDIR=
points the launcher at <root>, because the data is not above that folder.
A running exe cannot be replaced: then it is written as openassault.new.exe (the next deploy, or the player, renames it).
The player's settings (SAVEGAME) are never touched. The OpenAssaultLauncher.exe of older versions is removed.
"""
import os, shutil, sys, zipfile, hashlib

here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))     # openassault-src
exe = sys.argv[1]
build = os.path.dirname(os.path.abspath(exe))
root = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(here)
langsrc = os.path.join(here, "lang")
manual = os.path.join(here, "docs", "manual.html")
apk = r"D:\ai\compiled\Extreme Assault Android\OpenAssault.apk"
data = open(exe, "rb").read()
notes = []


def put_exe(d):
    os.makedirs(d, exist_ok=True)
    target, new = os.path.join(d, "openassault.exe"), os.path.join(d, "openassault.new.exe")
    try:
        with open(target, "wb") as f:
            f.write(data)
        if os.path.exists(new):
            os.remove(new)
    except PermissionError:                     # running: it is locked
        with open(new, "wb") as f:
            f.write(data)
        notes.append(new)
    old = os.path.join(d, "OpenAssaultLauncher.exe")
    if os.path.exists(old):
        try:
            os.remove(old)
        except PermissionError:
            notes.append(old + " (running, not removed)")


def put_extras(d):
    if os.path.isdir(langsrc):
        # overwrite only the shipped files: lang/ may also hold the player's own translations
        shutil.copytree(langsrc, os.path.join(d, "lang"), dirs_exist_ok=True)
    if os.path.exists(manual):
        shutil.copy2(manual, d)
    pics = os.path.join(here, "art", "launcher")        # not "data": on Windows that is the game's DATA folder
    if os.path.isdir(pics):
        os.makedirs(os.path.join(d, "launcher"), exist_ok=True)
        for n in ("scene.bmp", "logo.bmp"):
            if os.path.exists(os.path.join(pics, n)):
                shutil.copy2(os.path.join(pics, n), os.path.join(d, "launcher"))


for d in (os.path.join(root, "openassault"), os.path.join(root, "openassault", "bin")):
    put_exe(d)
put_extras(os.path.join(root, "openassault"))
put_extras(os.path.join(root, "openassault", "bin"))
src = os.path.join(root, "OpenAssault.zip")
if os.path.exists(src):
    tmp = src + ".new"
    drop = {"OpenAssault/openassault.exe", "OpenAssault/OpenAssaultLauncher.exe", "OpenAssault/manual.html",
            "OpenAssault/launcher/scene.bmp", "OpenAssault/launcher/logo.bmp"}
    with zipfile.ZipFile(src) as a, zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as b:
        for i in a.infolist():
            if i.filename.startswith("OpenAssault/lang/") or i.filename in drop:
                continue
            b.writestr(i, a.read(i.filename), compress_type=i.compress_type)
        b.writestr("OpenAssault/openassault.exe", data)
        if os.path.exists(manual):
            b.write(manual, "OpenAssault/manual.html")
        for n in ("scene.bmp", "logo.bmp"):
            b.write(os.path.join(here, "art", "launcher", n), "OpenAssault/launcher/" + n)
        for base, _, files in os.walk(langsrc):
            for f in files:
                p = os.path.join(base, f)
                b.write(p, "OpenAssault/lang/" + os.path.relpath(p, langsrc).replace(os.sep, "/"))
    os.replace(tmp, src)
compiled = r"D:\ai\compiled\Extreme Assault"
if os.path.isdir(os.path.dirname(compiled)):
    os.makedirs(os.path.join(compiled, "SAVEGAME"), exist_ok=True)
    put_exe(compiled)
    put_extras(compiled)
    check = os.path.join(build, "xa_check.exe")
    if os.path.exists(check):
        shutil.copy2(check, compiled)
    if os.path.exists(apk):
        shutil.copy2(apk, compiled)
    cfg = os.path.join(compiled, "SAVEGAME", "LAUNCHER.CFG")
    lines = open(cfg, encoding="utf-8").read().splitlines() if os.path.exists(cfg) else []
    lines = [l for l in lines if l.split("=")[0].strip().upper() != "GAMEDIR"] + ["GAMEDIR=" + os.path.abspath(root)]
    with open(cfg, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
print("deployed openassault.exe", hashlib.md5(data).hexdigest(), "to", root, "and", compiled)
for n in notes:
    print("  locked, written beside it:", n)
