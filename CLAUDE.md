# OpenAssault – átadási jegyzet Claude Code-nak

A Blue Byte **Extreme Assault** (1997, DOS / 3Dfx) natív újraírása C++17 / SDL2 / OpenGL 3.3 alapon,
Windowsra és Linuxra. Cél: **pontosan úgy viselkedjen, mint az eredeti** („pont ugyan olyan”). Minden
játékmenet-szabályt az eredeti `XA_3DFX.EXE` visszafejtéséből veszünk, nem kitalálunk. Az eredeti
játékadatokat (DATA, DATA.SFX, MUSIC) futásidőben olvassuk; a program nem tartalmaz eredeti adatot.

A felhasználó magyar; a válaszok, a riportok és a `docs/FORMATS.md` jegyzetei magyarul, a kódkommentek angolul.

## Munkamenet a felhasználóval
- „mehet” / „menjen” = folytasd a következő lépéssel, utána fordíts, tesztelj, telepíts és röviden jelents magyarul.
- A felhasználó a Windows-exe-t futtatja: `D:\ai\Extreme Assault\openassault\bin\openassault.exe`
  (a játék gyökere `D:\ai\Extreme Assault`, az exe felfelé keresi a DATA mappát).
- Telepítéskor az új exe kerüljön ide is: `openassault\openassault.exe`, `openassault\bin\openassault.exe`, és
  cseréld le a `D:\ai\Extreme Assault\OpenAssault.zip`-ben az `OpenAssault/openassault.exe`-t (a zip a terjeszthető
  csomag: exe + szükséges adatok + HDTEX).
- Beállítások és mentések: `<exe mappa>\SAVEGAME\` (OPENASSAULT.CFG, P{p}L{ll}M{mm}.SAV, HISCORE.BIN).

## Fordítás
```
# Linux
sudo apt install libsdl2-dev cmake g++ ninja-build
cmake -B build -G Ninja && cmake --build build
# Windows (MSVC vagy MinGW) – az SDL2-t a CMake letölti, ha nincs
cmake -B build && cmake --build build --config Release
# Windows-exe Linuxon (MinGW-w64), statikus link
cmake -B build-win -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake -DCMAKE_PREFIX_PATH=<SDL2-2.30.9-mingw>/x86_64-w64-mingw32
```
Új .cpp fájlt fel kell venni a `CMakeLists.txt`-be (`xacore`: SDL/GL nélküli adat- és szimulációs kód; `openassault`: a többi).
Külső kód: `third_party/stb_vorbis.c`, `third_party/stb_image.h` (HD textúrák JPEG-je).

## Forrásszerkezet
| Fájl | Tartalom |
|---|---|
| `src/main.cpp` | menü (`runMenu`), játékhurok (`runGame`), kamera, eligazítás-nézetek, HUD összeállítás, tesztkapcsolók. Nagy fájl. |
| `src/core/fs.*` | `GameFS`: kis-nagybetű-független fájlkeresés a játék mappájában |
| `src/assets/visn.*` | VISN textúrakodek (bitre azonos) és a kódolt szövegfájlok (`decodeText`) |
| `src/assets/textures.*`, `hdtex.*` | TEXTURE.DIR/LIB lapok; HD csomag (HDTEX\\<FNV-1a hash>.jpg, 512×512) |
| `src/assets/model.*`, `world.*`, `typ.*`, `def.*`, `path.*`, `sprites.*`, `font.*` | PROTOTYP modellek, WORLD.BIN, OBJECT.TYP, ENEMYn.DEF, PTH útvonalak, sprite-ok, betűk |
| `src/game/heli.*` | eredeti repülési modell (helikopter és tank) |
| `src/game/combat.*` | fegyverek, sebzés, extrák, túszok, célpontok, robbanások |
| `src/game/enemies.*` | ellenséges/baráti egységek, útvonalak, lövés, lezuhanás, hangok |
| `src/game/mission.*` | MISS_nn.SCR küldetések, célok, akciók (LOADMISSION stb.) |
| `src/game/briefing.*` | eligazítás-szkript (kamera, szöveg, ZOOM, HELIMOTION) |
| `src/game/profile.*` | mentés, toplista, beállítások, billentyű/kontroller kiosztás |
| `src/game/pad.*` | SDL GameController: gombok, botok, menü-fordítás, rezgés |
| `src/game/collision.*`, `pose.*` | ütközés, alkatrész-pózok |
| `src/render/*` | OpenGL 3.3 renderer (textúratömb, köd, sprite-ok, HUD quadok, sub-viewport) |
| `src/ui/hud.*`, `text.*` | eredeti cockpit HUD (GLOBAL\\COCKPIT), szövegrajzolás |
| `src/audio/*` | SDL hangkeverő, WAV, OGG zene |
| `tools/` | `xa_check` (adatellenőrző), `hdtex/` (HD csomag készítése), modell-diagnosztika |
| `docs/FORMATS.md` | **minden visszafejtett formátum és szabály magyar jegyzete eredeti címekkel** – először ezt olvasd |
| `re/` | visszafejtési anyagok (lásd lent) |

## Visszafejtés (re/)
- `re/xa3dfx.img`: az `XA_3DFX.EXE` LE-objektumai lineáris címre kiterítve (`re/flat.py` készíti), így
  fájl-offset = virtuális cím. Sztring keresése: `d.find(b'...')`, a hivatkozás `mov reg, <cím>`.
- `re/obj2.asm`: a kódobjektum teljes diszasszemblálása (`cím: utasítás`), `grep -n "0x1ebda0" re/obj2.asm`.
  Részlet újra: `python3 re/disx.py <tól> <ig>` (capstone).
- Ghidra (headless) dekompilálás: `re/ghidra/Decomp.java` + `run.sh out.c <cím>` vagy `c<cím>` (= az azt
  tartalmazó függvény). A nagy függvények (pl. 0x2eba1, a HUD/játékhurok) időtúllépnek – ott az asm-et olvasd.
- Fontos globálisok/táblák: típustábla `0x1ece2c + idx*0x114` (+0x2 viselkedés, +0x38 jelzők: 0x10 UNSELECTIBLE,
  0x40 adv_friend, 0x200 FRIENDUNSELECTIBLE), objektumrekordok `idx*0x146` lépésközzel (energia: `[idx*0x146 + 0x21c5bc]`),
  kijelölt cél `0x253800`, képernyőméret `0x253668` (0x140 = lores).
- A kódban a viselkedéseket az eredeti címmel kommentezzük (pl. `// 0x3b67b`), és a `docs/FORMATS.md`-be is beírjuk.

## Tesztelés (fej nélkül)
Linuxon Xvfb-vel: `Xvfb :96 &`, `DISPLAY=:96 SDL_AUDIODRIVER=dummy ./openassault --game <játék> ...`
- `--level N --mission N --pilot 0..3` közvetlen indítás; `--shot f.bmp` képernyőkép és kilépés;
  `--brief <s>` kép az eligazítás (vagy utána a repülés) adott másodpercében, gyorsítva;
  `--fly f,s,l,y,sec` szkriptelt repülés; `--autoaim`, `--fire`, `--cockpit` / `--chase`, `--cam`, `--size WxH`.
- `XA_AUTOGOAL=2`: a küldetéscélok automatikus teljesítése – a teljes küldetéslánc tesztje
  (24 futás: pilóta 0–3 × pálya 1–6 mind végigmegy).
- `XA_MENUPAGE=<n> XA_MENUSHOT=f.bmp`: menüoldal képe (1 Main, 2 Areas, 5 Pilot, 7 Options, 8 Sound, 9 TopTen, 10 Detail, 11 Keys).
- `XA_SAVEDIR=<mappa>`: külön beállítás/mentés; `XA_VPAD=lx,ly,rx,ry,lt,rt`: virtuális kontroller;
  `XA_PADDEBUG`, `XA_DEBUG` (eligazítás-parancsok), `XA_ZOOMK`, `XA_LOOKAT`, `XA_LOADSAVE`, `XA_SAVETEST`, `XA_VEH`.
- Windows-exe próbája Linuxon: `wine openassault.exe --game . ...` (ugyanazokkal a kapcsolókkal).

## Kész funkciók (a 13 lépéses ütemterv + extrák)
Adatbetöltés és renderelés; eredeti repülési modell (heli/tank, SCALESPEED, magma); fegyverek, extrák, túszok,
pajzs; ellenfelek; küldetések és *_WHEN_DESTROYED események; járműcsere (TANK_BASE/HELI_BASE); eligazítás a
cockpit monitorán (ZOOM kívülről a monitorra, D6-MAIN keret), átvezetők kívülről teljes képernyőn; eredeti HUD és
célpontjelölések (kör + vonások, TARGET.DAT + energiacsík, VORHLT); menük, pilóták (nehézség), mentés/betöltés,
toplista; csalások; látótáv (F6) és látótávolság-szorzó (F7/F8, menü); eligazítás-hangok (SPEAK.CHR, csak hang
módban a hang nélküli szöveg látszik); billentyű-átkiosztás; teljes képernyő (menü, Alt+Enter); kontroller
(gombok és botok állíthatók, rezgés Off/Low/High); HD textúrák (Real-ESRGAN, kapcsolható); anizotróp szűrés.

## Feltételezések / nyitott kérdések
- L4 MISS_11 „DESTROYED ADV” cél: ZOOM nélküli eligazítás után teljesültnek vesszük.
- Ellenséges jelölőkör színe: az eredeti kód 0x5acb (szürke), a felhasználó videója alapján világos fehérrel rajzoljuk.
- Baráti egységek jelölése (kék kör, TARGETF.DAT, kék csík) csak kódból, játékban nem ellenőrizve.
- A kijelölt cél a cockpit panel fölé rajzolódik; az eredetiben nem ellenőrizve.
- A kijelölt cél a képernyőn a célkereszthez legközelebbi jelölt; az eredeti kiválasztás (0x253800) nincs teljesen visszafejtve.
- Rezgés és kontroller csak virtuális kontrollerrel tesztelve.

## HD textúracsomag
`tools/hdtex/`: `dump.cpp` kiírja a pályák egyedi lapjait (1045 lap, 756 egyedi), `esr.py` a
realesr-general-x4v3 hálót futtatja tisztán numpy-val (a `.pth` súlyfájl a Real-ESRGAN GitHub kiadásából), `batch.py`
4x-re nagyít, majd Lanczos-szal 512-re, JPEG 92. Kb. 6 s/lap CPU-n, `batch.py <k> <n>` szeletekre bontható.
A csomag `HDTEX\` a játék gyökerében, `HDTEX.TXT` jelzi a jelenlétét.
