"""Install a freshly built openassault.exe into the player's game folder.

usage: py tools/deploy.py <path\\to\\openassault.exe> [game root, default: the folder above openassault-src]
Copies the exe (and OpenAssaultLauncher.exe from the same build folder) to <root>\\openassault\\ and
<root>\\openassault\\bin\\, the translations (lang\\) to <root>\\openassault\\lang, and replaces them inside
<root>\\OpenAssault.zip (the distributable package: OpenAssault/openassault.exe, OpenAssaultLauncher.exe, lang/).
It also refreshes the common start folder D:\\ai\\compiled\\Extreme Assault (exe, launcher, xa_check, lang); there
SAVEGAME\\LAUNCHER.CFG GAMEDIR= points the launcher at <root>, because the data is not above that folder.
"""
import os, shutil, sys, zipfile, hashlib

here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))     # openassault-src
exe = sys.argv[1]
root = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(here)
langsrc = os.path.join(here, "lang")
launcher = os.path.join(os.path.dirname(os.path.abspath(exe)), "OpenAssaultLauncher.exe")
programs = {"openassault.exe": open(exe, "rb").read()}
if os.path.exists(launcher):
    programs["OpenAssaultLauncher.exe"] = open(launcher, "rb").read()
for d in (os.path.join(root, "openassault"), os.path.join(root, "openassault", "bin")):
    os.makedirs(d, exist_ok=True)
    for name, data in programs.items():
        with open(os.path.join(d, name), "wb") as f:
            f.write(data)
dst = os.path.join(root, "openassault", "lang")
if os.path.isdir(langsrc):
    # overwrite only the shipped files: lang/ may also hold the player's own translations (--export-lang)
    shutil.copytree(langsrc, dst, dirs_exist_ok=True)
src = os.path.join(root, "OpenAssault.zip")
if os.path.exists(src):
    tmp = src + ".new"
    replaced = {"OpenAssault/" + n for n in programs}
    with zipfile.ZipFile(src) as a, zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as b:
        for i in a.infolist():
            if i.filename.startswith("OpenAssault/lang/") or i.filename in replaced:
                continue
            b.writestr(i, a.read(i.filename), compress_type=i.compress_type)
        for name, data in programs.items():
            b.writestr("OpenAssault/" + name, data)
        for base, _, files in os.walk(langsrc):
            for f in files:
                p = os.path.join(base, f)
                b.write(p, "OpenAssault/lang/" + os.path.relpath(p, langsrc).replace(os.sep, "/"))
    os.replace(tmp, src)
compiled = r"D:\ai\compiled\Extreme Assault"
if os.path.isdir(os.path.dirname(compiled)):
    os.makedirs(os.path.join(compiled, "SAVEGAME"), exist_ok=True)
    for name, data in programs.items():
        with open(os.path.join(compiled, name), "wb") as f:
            f.write(data)
    check = os.path.join(os.path.dirname(os.path.abspath(exe)), "xa_check.exe")
    if os.path.exists(check):
        shutil.copy2(check, compiled)
    if os.path.isdir(langsrc):
        shutil.copytree(langsrc, os.path.join(compiled, "lang"), dirs_exist_ok=True)
    cfg = os.path.join(compiled, "SAVEGAME", "LAUNCHER.CFG")
    lines = open(cfg, encoding="utf-8").read().splitlines() if os.path.exists(cfg) else []
    lines = [l for l in lines if l.split("=")[0].strip().upper() != "GAMEDIR"] + ["GAMEDIR=" + os.path.abspath(root)]
    with open(cfg, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
print("deployed", ", ".join(f"{n} {hashlib.md5(d).hexdigest()}" for n, d in programs.items()), "to", root, "and", compiled)
