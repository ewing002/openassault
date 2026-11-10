"""Install a freshly built openassault.exe into the player's game folder.

usage: python tools/deploy.py <path\\to\\openassault.exe> [game root, default D:\\ai\\Extreme Assault]
Copies the exe to <root>\\openassault\\openassault.exe and <root>\\openassault\\bin\\openassault.exe and
replaces OpenAssault/openassault.exe inside <root>\\OpenAssault.zip (the distributable package).
"""
import os, shutil, sys, zipfile, hashlib

exe = sys.argv[1]
root = sys.argv[2] if len(sys.argv) > 2 else r"D:\ai\Extreme Assault"
data = open(exe, "rb").read()
for d in (os.path.join(root, "openassault"), os.path.join(root, "openassault", "bin")):
    os.makedirs(d, exist_ok=True)
    shutil.copyfile(exe, os.path.join(d, "openassault.exe"))
src = os.path.join(root, "OpenAssault.zip")
if os.path.exists(src):
    tmp = src + ".new"
    with zipfile.ZipFile(src) as a, zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as b:
        for i in a.infolist():
            if i.filename == "OpenAssault/openassault.exe":
                b.writestr(i, data)
            else:
                b.writestr(i, a.read(i.filename), compress_type=i.compress_type)
    os.replace(tmp, src)
print("deployed", hashlib.md5(data).hexdigest())
