"""Install a freshly built openassault.exe into the player's game folder.

usage: py tools/deploy.py <path\\to\\openassault.exe> [game root, default: the folder above openassault-src]
Copies the exe to <root>\\openassault\\openassault.exe and <root>\\openassault\\bin\\openassault.exe, the
translations (lang\\) to <root>\\openassault\\lang, and replaces OpenAssault/openassault.exe and OpenAssault/lang/
inside <root>\\OpenAssault.zip (the distributable package).
"""
import os, shutil, sys, zipfile, hashlib

here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))     # openassault-src
exe = sys.argv[1]
root = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(here)
langsrc = os.path.join(here, "lang")
data = open(exe, "rb").read()
for d in (os.path.join(root, "openassault"), os.path.join(root, "openassault", "bin")):
    os.makedirs(d, exist_ok=True)
    shutil.copyfile(exe, os.path.join(d, "openassault.exe"))
dst = os.path.join(root, "openassault", "lang")
if os.path.isdir(langsrc):
    # overwrite only the shipped files: lang/ may also hold the player's own translations (--export-lang)
    shutil.copytree(langsrc, dst, dirs_exist_ok=True)
src = os.path.join(root, "OpenAssault.zip")
if os.path.exists(src):
    tmp = src + ".new"
    with zipfile.ZipFile(src) as a, zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as b:
        for i in a.infolist():
            if i.filename.startswith("OpenAssault/lang/"):
                continue
            if i.filename == "OpenAssault/openassault.exe":
                b.writestr(i, data)
            else:
                b.writestr(i, a.read(i.filename), compress_type=i.compress_type)
        for base, _, files in os.walk(langsrc):
            for f in files:
                p = os.path.join(base, f)
                b.write(p, "OpenAssault/lang/" + os.path.relpath(p, langsrc).replace(os.sep, "/"))
    os.replace(tmp, src)
print("deployed", hashlib.md5(data).hexdigest(), "to", root)
