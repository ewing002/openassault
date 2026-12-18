# OpenAssault – átadási jegyzet Claude Code-nak

A Blue Byte **Extreme Assault** (1997, DOS / 3Dfx) natív újraírása C++17 / SDL2 / OpenGL 3.3 alapon,
Windowsra és Linuxra. Cél: **pontosan úgy viselkedjen, mint az eredeti** („pont ugyan olyan”). Minden
játékmenet-szabályt az eredeti `XA_3DFX.EXE` visszafejtéséből veszünk, nem kitalálunk. Az eredeti
játékadatokat (DATA, DATA.SFX, MUSIC) futásidőben olvassuk; a program nem tartalmaz eredeti adatot.

Hatókör: csak az egyjátékos rész. A hálózati játék (DATA\NETWORK: ARCTIC, CITY, DUEL, HIGHLAND; NET_* típusok) a
felhasználó döntése szerint **nem kell**, ne valósítsd meg. 2026-12-06 óta a hálózati pályákon szabadon lehet repülni
(Főmenü > „Hálózati pályák (szabad repülés)”, `Page::NetMaps`, XA_MENUPAGE=18, `--net ARCTIC`): küldetés, ellenfél és
mentés nélkül. Egy pályafájlban több tájváltozat van egymáson (LEV11 hegyvidék, LEV12 sarkvidék, LEV13 város); hogy
melyik látszik, azt a pálya saját SWITCH_START tájbeállítása (a TYP `scapeSets`-je) dönti el, ugyanúgy, mint a
küldetések indulásakor. A gép az első, e készletekben lévő NET_START_PLAYER_1 helyén, annak irányában indul. Rejtve
marad (`netHidden`, a tájváltó sem kapcsolja vissza): a csak WATER objektumokból álló folyóhálók (pl. `LEV11RC`, a
szürke folt) és a NET_START_PLAYER_* jelölők (modelljük egy vonat, `GZUG.3DI`: „repülő vonatok”). A renderer a
WORLD.DIR szerinti (kisbetűs) készletnevet használja. A `*TNKCOLO` falak látszanak (a felhasználó szerint a pálya
része, ARCTIC labirintus). `XA_NETDBG=1` kiírja a SWITCH_START készleteit. A változatok közös objektumai (fák, házak, extrák) a másik
  táj magasságán állnak: betöltéskor a modell alja lefelé sugárral a talajra kerül (ha a sugár előbb épületet/hidat ér,
  marad; 2–150 egység eltérésnél; az ütközés `moveOwner`-rel együtt mozog). Nincs visszafejtve, hogy az eredeti így
  tett-e. `XA_NETDBG2=1` objektumonként kiírja a mérést.
  2026-12-06: a „lebegő fák és házak” fő oka az volt, hogy a pályafájl más változatainak készletei (ARCTIC-on a
  LEV11 hegyvidék fái/házai, CITY-n a teljes sarkvidéki réteg: LEV12OB, NOHELI, 3TNKCOLO...) egyetlen tájbeállításban
  sem szerepelnek, így az `applyScape` nem kezeli őket, és látszottak. Most minden nem-sablon készlet, ami nincs a
  SWITCH_START-ban, rejtve marad (`netHidden`; `XA_NETDBG=1` kiírja: `net hide set`). A pálya tájbeállításai között
  nincs tank- vagy helikopter-specifikus (a SWITCH_START és a SWITCH_TO_START ugyanazt a listát adja), tehát a
  láthatóság nem függ a járműtől. A NOHELI készlet a színes lapok és az áthúzott helikopteres táblák: a csak tanknak
  szánt zónák jelölése (a `*TNKCOLO` falak viselkedése GROUND_ONLY_TANK). Az eredetiben a helikopter ott valószínűleg
  nem ütközik ezekkel; ezt nem fejtettük vissza.
  Jármű: Hálózati pályák > „Jármű: Helikopter/Tank” (`NETTANK` a profilban, tesztre `XA_NETTANK=1`); a tank sablonja
  a `NET_ADV_TANK_PLAYER_1` objektum, induláskor a meglévő járműcsere-úton vált (`forceVehicle`).
- Tank egérrel fordulása (2026-12-06, a felhasználó jelezte, hogy túl gyors): az egér elmozdulása korábban közvetlenül
  a tank irányszögéhez adódott. Most a helikopterhez hasonlóan a fordulási bemeneten megy át (`Heli::updateTank`,
  legfeljebb a billentyűs teljes fordulási sebesség, simítással). Ez a küldetések tankjára is érvényes.

Az eredeti hálózati játékának visszafejtése (adatok, menü, IPX réteg, protokoll, játékszabályok): `docs/NETWORK.md`.
A többjátékos mód terve (UDP, lobbi, offline mód botokkal, mérföldkövek): `docs/NETWORK_PLAN.md`. A felhasználó
2026-12-06-án a valódi többjátékos módot választotta, offline móddal együtt. Az 1. mérföldkő (offline gyakorlás botokkal) kész,
állapota és tesztkapcsolói (`--netgame`, `--bots`, `--objective`, `--botskill`, `XA_NETAUTO`, `XA_NETSEED`) a terv végén.

A felhasználó magyar; a válaszok, a riportok és a `docs/FORMATS.md` jegyzetei magyarul, a kódkommentek angolul.

## Munkamenet a felhasználóval
- „mehet” / „menjen” = folytasd a következő lépéssel, utána fordíts, tesztelj, telepíts és röviden jelents magyarul.
- A felhasználó a Windows-exe-t futtatja: `D:\ai\visszaforditasok\Extreme Assault\openassault\bin\openassault.exe`
  (a játék gyökere `D:\ai\visszaforditasok\Extreme Assault`, az exe felfelé keresi a DATA mappát).
- Telepítéskor az új exe kerüljön ide is: `openassault\openassault.exe`, `openassault\bin\openassault.exe`, és
  cseréld le a `D:\ai\visszaforditasok\Extreme Assault\OpenAssault.zip`-ben az `OpenAssault/openassault.exe`-t (a zip a terjeszthető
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

## Windowson (a felhasználó gépén)
A projekt eddig Linuxon készült (natív build + MinGW kereszt-fordítás a Windows-exe-hez, tesztelés Xvfb-vel és wine-nal).
Az MSVC-build (VS 2022 Build Tools) 2026-11-16 óta működik, javítás nélkül fordult; a C/C++ futtatókörnyezet statikusan
linkelt (`CMAKE_MSVC_RUNTIME_LIBRARY`), így az exe nem kér Visual C++ redistributable-t, az SDL ccache-támogatása ki van
kapcsolva. A felhasználó gépén a `python` parancs a Store álparancsa: **`py`-t használj** (3.14, benne capstone, numpy, pillow).
A „Developer PowerShell” helyett a `vcvars64.bat` is jó: `cmd /c "<VS>\VC\Auxiliary\Build\vcvars64.bat && cmake --build build"`.

Telepítendő (PowerShell, `winget`):
```
winget install Git.Git
winget install Kitware.CMake
winget install Ninja-build.Ninja
winget install Python.Python.3.12
winget install Microsoft.VisualStudio.2022.BuildTools --override "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended --passive"
pip install capstone numpy pillow          # re\ szkriptek és tools\hdtex
# csak ha Ghidra kell: JDK 21 (winget install EclipseAdoptium.Temurin.21.JDK) + Ghidra 11.1.2 kicsomagolva, GHIDRA környezeti változó
```
Alternatíva MSVC helyett: MSYS2 / WinLibs MinGW-w64 (`g++`), ugyanazokkal a CMake parancsokkal.

Fordítás a „Developer PowerShell for VS 2022”-ből (az első fordítás letölti és statikusan befordítja az SDL2 2.30.9-et, ehhez internet kell):
```
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build                     # -> build\openassault.exe, build\xa_check.exe
```

Tesztelés – **mindig külön mentési mappával**, hogy ne írd felül a felhasználó beállításait és mentéseit:
```
$env:XA_SAVEDIR = "$env:TEMP\oa-test"
.\build\openassault.exe --game "D:\ai\visszaforditasok\Extreme Assault" --level 1 --brief 10 --shot "$env:TEMP\b.bmp"
.\build\openassault.exe --game "D:\ai\visszaforditasok\Extreme Assault" --level 1 --autoaim --fly 0.3,0,0.3,0,6 --shot "$env:TEMP\t.bmp"
$env:XA_AUTOGOAL = "2"; .\build\openassault.exe --game "D:\ai\visszaforditasok\Extreme Assault" --pilot 1 --level 3 --fly 0,0,0,0,900 --shot "$env:TEMP\x.bmp"
Remove-Item Env:XA_AUTOGOAL
```
Az `--shot` futás rejtett ablakban fut, a képet elmenti és kilép; a kimenet (pl. `Saved ... (heli x,y,z ...)`, a küldetéslánc
sorai) a konzolra megy. A BMP-t nézd meg PNG-re alakítva: `python -c "from PIL import Image; Image.open(r'$env:TEMP\b.bmp').save(r'$env:TEMP\b.png')"`, majd Read. Az `XA_*` változókat PowerShellben `$env:NÉV = "érték"` adja.

Telepítés a felhasználónak (exe a két helyre + a terjeszthető `OpenAssault.zip` frissítése):
```
python tools\deploy.py build\openassault.exe "D:\ai\visszaforditasok\Extreme Assault"
```
Ha fut a játék, az exe zárolva van – előbb a felhasználónak ki kell lépnie belőle.

Visszafejtés Windowson: `re\obj2.asm`-ban `Select-String` / grep, `python re\disx.py <tól> <ig>`, Ghidra: `re\ghidra\run.bat out.c c3b67b`.
Git: a `.gitattributes` LF sorvégeket ír elő (a `*.bat` CRLF).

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
- Az eredeti programból készült fájlok (`xa3dfx.img`, `obj2.asm`, `obj3.asm`, `visn.asm`) **nincsenek a gitben**
  (a `.gitignore` kizárja őket; a GitHub-repó privát, de eredeti adat akkor sem kerülhet bele). Előállításuk a saját
  `XA_3DFX.EXE`-ből: `py re\mkre.py [XA_3DFX.EXE]` (capstone kell), bájtra azonos eredményt ad.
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
- `XA_WATCH=<világindex>` a kamerát egy objektumra állítja (eltolás: `XA_WATCHOFS=x,y,z`). Az `XA_WATCHSIDE=1`
  oldalról mutatja, így a mozgás iránya a képernyőn jobbra esik.
- `XA_NEAR=x,y,r` kilistázja a pont körüli világobjektumokat (típus, viselkedés, készlet, szögek, kiengedés).
- `XA_HELIPOS=x,y,z[,yaw[,pitch,roll]]` az eligazítás után egyszer a megadott pontra (és irányba) teszi a helikoptert
  (pl. egy küldetés célpontjai mellé, hogy azok aktiválódjanak). Az F12-es kép a `<exe>\screenshots\` mappába kerül,
  a neve `openassault_<n>_<x>_<y>_<z>_<yaw>_<pitch>_<roll>.bmp`, így a felhasználó nézete visszaállítható.
- `XA_ZNEAR=<érték>`: a világ közeli vágósíkja (mélységpontossági kísérletekhez). Induláskor `gpu.txt` készül az exe
  mellé (GPU, mélységbitek).
- Mélységtartomány (2026-12-04): cockpitnézetben a világ 0,5-ös közeli síkkal rajzolódik, a cockpit utána, törölt
  mélységpufferrel, 0,05-tel (`Renderer::drawOverlay`). Korábban a közös 0,05 miatt a felhasználó gépén a templom
  ablaklapjai (a fal előtt 0,2–0,7 egységgel) távolról belesüllyedtek a falba. Nálunk csak `XA_ZNEAR=0.005`-tel jött elő.
- A földi egységek talaj feletti magassága (`EnemySystem::measureGround`) csak az aktuális terület tájkészletein
  mérhető, ezért minden tájváltás (SCAPESWITCH) után újra lefut a még álló, még nem mért egységekre. Korábban a
  SWITCH_TO_seg2-es küldetések (pl. L1 MISS_97) egységei mérés nélkül maradtak, és nem követték a terepet.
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
- SPIDER / SPIDER360:
  - Megvan: a falon és mennyezeten járás, valamint a leugrás (`spiderMove`, 0x77534).
  - Megvan: csak GROUND objektumon jár, a többi tárgy elfordítja (±12·tick).
  - Megvan: ütközés a mozgó egységekkel (−12·tick); ugyanez a járműveknél is. A játékossal az eredetiben sincs ütközés.
  - Megvan: a lábanimáció (0x7623c, `spiderLegs`; a részszögeket a `Renderer::Instance::vars` adja át a pózolásnak).
    Képernyőképen rögzített képkockákkal ellenőrizve, járás közben még nem.
  - A dőlés 2026-11-16 óta az eredeti a0 / a1 szögeivel közelít (0x73a10 szögenként); a lerakási szögekből
    pontosan a felület normálisa jön ki, ez igazolja a sorrendet.
  - Az L3 kráterfalán álló két SPIDER360 korábban átesett a talajon, ha a játékos másik területen volt: a port a
    rejtett tájkészletek ütközését kikapcsolta, az eredeti lekérdezései viszont minden területet látnak. Javítva
    (`setScapeHidden` / `includeHiddenScape`).
  - Játékban, képernyőképen még nincs ellenőrizve.
  - Rezgés (2026-12-04, a felhasználó jelezte): a pók tickenként két felszín között pattogott. Két ok: (1) a
    `touching` a test felé fordítja a sík normálisát, így egy kicsit átlépett felület túloldalára került; most azon az
    oldalon marad, ahonnan jött (az eredeti 0x7132c a sík saját oldalát tartja); (2) egy szomszédos talajobjektum
    vékony szeletének síkja volt a legközelebbi, de a vetület kívül esett a háromszögön; most a pók alatti
    háromszögek (`Touch::inside`) elsőbbséget kapnak. A L3 pókjainál a nagy ugrások 160-ról 1-re csökkentek
    (`XA_SPIDERWI=<világindex>` tickenkénti napló). A (2) nincs az eredetiből igazolva.
- 2026-12-04: az `areaDefaults` tábla mind a 162 rekordja egyezik az eredeti 0x17CF50-es névtáblával (+0x40/+0x44/+0x48;
  a felsorolatlan viselkedések az eredetiben is 0), és csak hiányzó TYP-kulcsnál érvényesül, mint a 0x50e1d-ben.
- A hiányzó *ACTIVATIONAREA kulcsok 2026-11-16 óta az eredeti viselkedésenkénti alapértékeit kapják (korábban: útvonal
  azonnal indul, csak találat ébreszt, 220-as lőtáv). Ez minden ellenség ébredését és lőtávját érintheti; játékban nem tesztelve.
- ESEL / ESEL_AS / BARRACUDA (0x7635c):
  - Megvan: a GROUND talaj, a talajdőlés, a túl meredek lejtő, a zuhanás, valamint a vízi modell (WATER_TYP) és a
    2/3-os sebesség.
  - Megvan még: a fák kidöntése, a hajók WATER-listás vízfelismerése és az akadályok szerinti ±12-es fordulás.
  - Ellenőrizve: az L1 konvoja vízbe ér, és vált a modellje.
  - Ellenőrizve (2026-12-04, `XA_VEHPOS=wi,x,y,tx,ty` tesztkapcsolóval: a járművet egyszer a pontra teszi, a
    célpont felé fordítja, leveszi az útvonalról és felébreszti): L1 MISS_02, 481-es ESEL a 1428-as fának hajtva
    kidönti azt és megy tovább; a mögötte álló TOR-nál „blocked by object”, utána elfordul és másfelé halad.
    Normál játékban (6 pálya, 4-4 perc) egy jármű sem ért fához vagy akadályhoz. Nincs ellenőrizve: a túl meredek
    lejtő és a vízből kilépő hajó tiltása.
- IMPERATOR sugara: a sebzés az IMPERATOR_BEAM DEF `cause_damage` értéke. Ilyen blokk nincs, így 0, mint az eredeti
  friss indításkor; a felhasználó így döntött 2026-11-16-án. Az eredetiben pályák között a memóriában maradt érték
  sebezhetett. A sugár csak akkor él, ha a csőtől a játékosig szabad a rálátás. Érintéskor a BMBLITZ.WAV szól (0x17), játékban még
  nem hallottuk.
- ROTATE_PART (rotorok, radarok) forgásiránya (2026-12-04, visszafejtve, a kód nem változott):
  - A szögszavak növelése (0x59194) egyezik a porttal.
  - Az alkatrész-kezelők (0xe837d–0xe8540, táblázat 0x1845c8) a szögszavakat előjelváltás nélkül adják a motor
    mátrixrutinjainak (0xe29b3, 0xe2b16, csak z: 0xe2979). A vertextranszformáció (0xe1ddc) sorvektoros, így a
    tényleges forgatás a tárolt mátrix transzponáltja.
  - A port TranslateRotate képlete (Rz(a2)·Rx(a0)·Ry(a1)) pontosan S·0xe29b3ᵀ·S, a RotateGaAlBe pedig S·0xe2b16ᵀ·S,
    ahol S = diag(1, −1, 1). Ugyanez az S-tükrözés van a tárgyak (próbával illesztett) elhelyezési képletében is:
    S·(Rx(x)·Ry(y)·Rz(z))·S. Az alkatrészek tehát ugyanabban a koordináta-megfeleltetésben forognak, mint a
    helyesen álló tárgyak; a forgásirány ennek alapján nem tükrözött. A motor saját vetítésének kezelőségét nem
    fejtettük vissza, ezt csak a tárgyak elhelyezése igazolja. Részletek: `docs/FORMATS.md`.
- PLUTO (L6 anyahajó): a halálsor mentőkabinjai (FLASH2 = ESCAPEPOD) és FINALFACE darabjai 2026-11-16 óta modellként
  látszanak (képernyőképen ellenőrizve). A villám csak számokkal ellenőrzött (XA_TRACE), játékban nem.
- ACTIVATION_WHEN_DESTROYED szunnyadás (0x59d1c): a szunnyadó egység teljesen áll és nem lő. A mozgó elemekre
  (BLOCK/MOVINGWALL) 2026-12-04 óta visszafejtve: a 0x85854 elején `[obj+0x84] != 0` esetén azonnal kilép (0x85865),
  tehát a szunnyadó elem egyáltalán nem mozog; a port is így (a `dormant` próba a `moverAI` előtt). Ilyen elemek:
  L3 BIG-GATE (GENERATOR-GATE), HEBEBUEHNE (GENERATOR-BUEHN), L4 DECKE-M06 (T-GENER-06-1). Játékban, a generátor
  lerombolása utáni ébredésük nincs megnézve.
- Későbbre (2026-12-04, a felhasználó kérésére félretéve): a talajárnyékok eredeti rajzolási módját a
  `D:\ai\visszaforditasok\Extreme Assault\glide2x.ovl` (kb. 340 KB, a Glide-könyvtár) visszafejtésével kellene
  megnézni. A modell-parancsfolyam értelmezője (0xe138f) és a táblázat (0x1845b0) már megvan a `re\obj3.asm`-ban.
  A port jelenlegi megoldása (kamera felé húzás) addig marad.
- Talajárnyékok (2026-12-03):
  - A blob árnyékok (drawType 32) és az épületek talpán lévő egyszínű, vízszintes árnyéklapok a csúcspont-shaderben
    a látósugár mentén a kamera felé csúsznak (0,15 + 0,4 % · távolság), így nem villognak a talajjal.
  - Az árnyéklapok a renderer „ground” tartományában vannak, 5-ös módban.
  - Az eredeti rajzolási módja nincs visszafejtve. Játékban, repülés közben még nincs ellenőrizve.
- Bővített játékmenet és grafika (2026-12-05, a felhasználó kérésére; angolul „Enhanced gameplay and visuals”):
  Beállítások > Részletek, alapból ki, `ENERGYANIM` a profilban. Nem eredeti kiegészítéseket kapcsol: az energiafal-
  animációt (lent; 2026-12-05 óta a textúra nélküli kék, áttetsző pajzsfalakra is, sávok + lassú pulzálás), a túszok
  futását a leszállt helikopterhez (`Combat::hostagesRun`), és az égbolt alsó részének átmenetét a köd színébe
  (`Renderer::skyHorizonFog`, `uSkyFog`: a láthatártól 0,7-es emelkedésig; L2 M10-ben a ködbe vesző kanyonfal így nem
  áll szürke lapként a tiszta ég előtt). Az eredetiben a túszok állnak:
  az extrák pozícióját csak a létrehozás írja (0x73507; a 0x19b780-as lista a hálózati újramegjelenés, nem animáció).
  Futáskor a talp (a modell legalsó pontja; GEISEL: az origó alatt 1,63) kerül a talajra, a talajt a talp fölött 2,5
  egységről méri (az eredeti 1–2 egységgel a padlóba süllyesztve helyezi el őket). Korábban az origóhoz igazított
  mérés az L2 barlangban a padló fölötti, 3 egységgel magasabb láthatatlan ütközési réteget találta, és a túsz a
  feje búbjáig süllyedt (a felhasználó képe). Fölfelé 3-nál nagyobb lépést nem tesz (fal; a barlangi túszok egy 2,4
  mély mélyedésben állnak), lefelé 8-ig leugrik. A kapcsolót a szimuláció kapja (korábban csak a rajzolás, így a
  tesztmódban nem élt). Teszt: L2 M2, XA_HELIPOS=-3004,-1428,-250,0,-0.2,0, --fly 0,0,-0.3,0,12, XA_HOSTDBG=1
  (a három túsz odafut és felkerül).
- Enhanced almenü (2026-12-05, a felhasználó kérésére): Beállítások > Részletek > „Bővített játékmenet és grafika” egy külön
  oldalt nyit (`Page::Enhanced`, XA_MENUPAGE=17): főkapcsoló (`ENERGYANIM`) + külön kapcsolók: energiafal-animáció
  (`ENH_BARRIER`), hullámzó víz (`ENH_WATER`), túszok futása (`ENH_HOSTAGES`), az ég a ködbe olvad (`ENH_SKY`); a felhasználó kérésére (2026-12-06) mind alapból KI,
  és csak bekapcsolt főkapcsolónál élnek (kikapcsolva a sorok szürkék). A lánctesztnek a CFG-ben `ENERGYANIM=1` és `ENH_HOSTAGES=1` kell.
- Víz-effekt (2026-12-05, a felhasználó kérésére, a „Bővített” kapcsoló része): a patakok és tengerek textúráján
  hullámzó UV-eltolás és csillogás (fragment shader, `uWater` = idő, `uWaterL[16]` = a víz textúra-rétegei). A rétegeket
  a `main.cpp` az ütközés felépítése után választja ki: egy GROUND-modell textúrázott lapja vízé, ha a középpontja egy
  WATER viselkedésű ütközőháló háromszögére esik (xy-ban, |dz| < 6; L1 folyó), vagy a modell neve MEER/ICESEE/WASSER/RIVER/SEE0
  (L3, L4 MEER02, L6 ICESEE); egy réteg akkor víz, ha a lapjainak legalább fele ilyen. L2 és L5 pályán nincs víz-modell
  (csak WATERHOL.3DI), ott nincs effekt; az L2 M10 tengere a `CANYON7.034` modell 3-as és 4-es rétege (név szerint felvéve; a fedélzet `FLGZGTRG` NEM víz). L1 folyó: a 64, 65, 75, 76-os lap kézi listán (nem mind fekszik vízhálón), a híd (`BRUGGE`) kizárva. A shader csak a vízszínű (kék > piros, nem sötét zöld), lapos texeleket hullámoztatja, így a lapokon lévő fű és út áll; a textúrázatlan lapokra is érvényes. Kiírás: `XA_WATERDBG=1`; `XA_NOWATER=1` kihagyja a felismerést.
  A láncteszt (XA_AUTOGOAL) a túszokhoz a futó túszokat feltételezi: `OPENASSAULT.CFG`-ben `ENERGYANIM=1` és `ENH_HOSTAGES=1` kell
  (a `XA_SAVEDIR` mappába), különben L1/L2/L5 a túszoknál megáll (a teszt 9 egységre teszi le a gépet).
- Textúra-csúszás a folyóparton (2026-12-06, a felhasználó jelezte, L1 M3, `NEWON2T.077` / `.079`): a tájdarabok uv-je
  felülről vetített (u = a + 0,0274·x, v = b − 0,0274·y, darabonként egy egész lap), így a legyezős rajzolás pontos. A
  törés két szomszédos darab (más-más lap: 65, 75) határán van: a lapok képe a szélükön nem illeszkedik. Adathiba, a
  rácsos újrarajzolás nem segített (visszavéve). Tesztkapcsolók: `XA_POLYDUMP=MODELL[,lap]`, `XA_DUMPLAYER=65,75`
  (a lapokat layerNN.ppm-be írja az aktuális mappába).
  HD-vel sokkal feltűnőbb (a csomag lapjait külön nagyította fel). Kerülőmegoldás (a felhasználó kérésére): Enhanced >
  „Tájtextúrák határának összemosása” (`ENH_SEAMS`, alapból ki): a GROUND objektumok lapjain a lapszél 6 %-os sávjában
  erősen elmosott (mip-bias 3) mintát kever be (`uLand`, `Renderer::seamBlend`, `Item::land`).
- 2026-12-06: az `ENH_*` kulcsokat a `saveSettings` addig nem írta ki (csak olvasta), így a menüben átállított
  alkapcsolók kilépéskor elvesztek. Javítva.
- Energiafal-animáció (2026-12-04, a felhasználó kérésére): a fenti kapcsoló része. Bekapcsolva az energiafalak textúrázott lapjain fényes sávok haladnak fölfelé (a fragment
  shaderben, `uScroll` = idő; a világ z koordinátája szerinti szinusz). UV-eltolás nem jó, mert a textúrák közös
  256x256-os lapon vannak, átcsúszna a szomszédba. Melyik objektum: STATIC_SHIELD / SHIELD_ENEMY viselkedés, vagy
  SHLD / SHIELD a típus- vagy modellnévben (L2 HANGAR UM-1 kapu: T-SHLD-04-1, BLOCK_ENEMY, modell L2GESHLD).
  Ez nem az eredeti: az eredetiben a kapu áll (a felhasználó videó alapján ellenőrizte). Képen ellenőrizve, játékban még nem.
- Kihagyott eligazítás és tájváltó kapuk (2026-12-05, GitHub issue 2): az eligazítás helikopter-útvonala (HELIMOTION /
  HELISUBMOTION) átrepül a SCAPESWITCH_TO kapukon, és ott kapcsol a táj (L1 MISS_56: a barlang `SWITCH_TO_BLACK`). A
  Szóköz/Esc/Enter az útvonal végére ugrik (`Briefing::skip`), és a helyezés szándékosan nem süt el kaput, így a pálya
  fehér üres síkként maradt (a `seg2` táj a barlang helyén). Most `Briefing::skippedPath` útvonalán sorban elsülnek a
  kapuk. Tesztkapcsolók: `XA_SKIPBRIEF=1` (átugorja az eligazítást), `XA_NOSKIPGATES=1` (a régi viselkedés),
  `XA_PICKWI=<világindex>` (egy példány állapota az XA_PICK-kel). Radar: a barátok kék pontok (`Blip::friendly`).
- Mozgó falak ajtói (2026-12-05, a felhasználó jelezte: L2 M6 `t-tuer-06-*`, BLOCK_ENEMY): az ütközésük a rajzolt ajtó
  kétszeresének helyén állt, át lehetett repülni rajtuk. Ok: `EnemySystem::setActive` a `home - pos` értékkel tolta
  vissza az ütközést, de a `pos` az első frissítésig nulla (a `home` már be van állítva), így `home`-mal tolta el. Most
  az `Enemy::collShift` követi, mennyit mozdult az ütközés az építés óta. Tesztkapcsolók: `XA_PICKWI=<világindex>` az
  ütközés zászlóit, háromszögszámát és határait is kiírja (`CollisionWorld::ownerFlags/ownerTriCount/ownerBounds`).
  Más BLOCK_ENEMY / MOVINGWALL objektumokra (felvonók, kapuk) is érvényes volt; játékban nincs végigpróbálva.
- Egy síkban fekvő modell-lapok (`coplanarStacks`, renderer.cpp):
  - Az azonos irányú, egymást átfedő lapok közül a listában később következő kerül előre (eltolás a látósugár mentén).
    Ilyen például a rom padlója.
  - Az ellentétes irányú pár egy kétoldalú lap két oldala (pl. a markoló lapátja: elöl csíkos textúra, hátul egyszínű).
    Ezeknél csak az elülső oldal rajzolódik: a modell körüljárásából számolt normális a látható oldallal ellentétes irányba mutat.
  - Minden más lap továbbra is kétoldalú. `XA_STACKDBG=<modellnév>` kiírja a lapokat és a besorolásukat.
  - 2026-12-04: ugyanez két külön lerakott modell között is (`markCrossModelTwins`, a `setWorld` végén). Példa: L2 M5
    hangárfala, ahol a textúrázott eleje az `L2GEFROT.007`-ben, a sötét, egyszínű hátoldala az `L2GEFROT.003`-ban van,
    1 mm-re egymástól. Ez villogó sötét háromszögeket okozott. A pár mindkét lapja csak elölről rajzolódik.
    A betöltéskori helyzet számít. Indításkor kiírja: `renderer: N double-sided faces split across models`.
  - `XA_PICK=1` (tesztkapcsoló) a célvonalon lévő összes kirajzolt poligont is kiírja (`rpick`: távolság, set,
    modell, poligon, normális). `XA_PICK=<1+dz>` a sugarat fel/le dönti. A `--hide` set-név nem érzékeny a kis- és nagybetűkre.
- Ellenséges jelölőkör színe: az eredeti kód 0x5acb (szürke), a felhasználó videója alapján világos fehérrel rajzoljuk.
- Baráti egységek jelölése (kék kör, TARGETF.DAT, kék csík) csak kódból, játékban nem ellenőrizve.
- A kijelölt cél a cockpit panel fölé rajzolódik; az eredetiben nem ellenőrizve.
- Célkiválasztás (0x253800): 2026-11-16 óta az eredeti szerint működik. A célpont megmarad, a két „Lock Target”
  billentyű (G, H) választ, induláskor nincs cél (részletek: FORMATS.md).
  - A jelöltek 2026-11-16 óta az eredeti szerint a küldetéskészlet minden élő objektuma (az UNSELECTIBLE és a
    SHIELD_ENEMY kivételével), az extrák is. Játékban, extrára vagy épületre kijelölve még nem ellenőrizve.
  - A `--autoaim` tesztkapcsoló magától kijelöl.
- Rezgés és kontroller: a felhasználó valódi kontrollerrel játékban kipróbálta (2026-12-04), működik.
- HUD be/ki (F4, `CHud`) és a pálya határa a radaron: a kép ellenőrizve (`XA_HUDOFF=1`); a billentyűvel való váltást a
  felhasználó játékban kipróbálta (2026-12-04), működik.
- A 2000 energia alatti SPIDER fél sebességgel megy (0x77f8a): a felhasználó játékban megerősítette (2026-12-04).

## Többnyelvűség (OpenAssault)
- `lang/<KÓD>/` (a repóban; telepítéskor `<játék>\openassault\lang`, a zipben `OpenAssault/lang`): az eredeti
  `[n]{szöveg}` táblák fordításai az eredeti útvonalon (`DATA\MENU\TEXT\GFX.CHR`, `DATA\GLOBAL\TEXT\INGAME.CHR`,
  `DATA\LEVELnn\MISSIONS\MISSION.CHR`), UTF-8-ban. A meglévő azonosítók felülírják az eredetit, a hiányzók angolok maradnak.
  A port saját szövegei 2026-12-18 óta: `lang/game/<kód>.txt` („angol => fordítás”, `language => Név`; a régi `PORT.TXT`-t még
  olvassa). A launcher szövegei: `lang/<kód>.txt`. Alapból a rendszer nyelve, ha van hozzá fordítás (`LANGUAGE=` üres), különben angol.
- `src/core/lang.*`: keresi a `lang` mappát (exe mappája, szülője, nagyszülője), `overlay` (TextDB::load hívja),
  `tr` (port-szövegek), `toFont` (UTF-8 → betűkód). Alapból a rendszer nyelve (2026-12-18 óta; `OPENASSAULT.CFG LANGUAGE=HU` magyar), a menüben
  Beállítások → Nyelv váltja (a menü szövegei azonnal), `XA_LANG=EN` tesztre. Az EN az eredeti szöveg változatlanul.
- Betűk: a CP850-es betűkészletekből hiányzó É Á Ó Ő Ű ő ű betöltéskor készül (`Font::addHungarian`: a sima betű +
  az ó ékezete, duplán a hosszúaknál) a szabad 0x91 0x92 0x98 0x9b 0x9c 0x9d 0x9e cellákba.
- `py tools\langcheck.py HU`: lefordítatlan azonosítók, ismeretlen betűk, 128 karakternél hosszabb futószövegek,
  valamint a `lang/game/<kód>.txt` (régen PORT.TXT) kulcsai a `lang::portStrings()` listájához mérve. **Új `lang::tr()` szöveget ebbe a listába is fel kell venni.**
- Új nyelv sablonja: `openassault.exe --export-lang DE` → `lang\DE\` az eredeti angol táblákkal (a felhasználó
  játékadataiból, CP850 → UTF-8, változatlan elrendezéssel) és egy „angol = angol” PORT.TXT-vel; meglévő mappát
  nem ír felül. Az eredeti szöveget a repó és a zip nem tartalmazza. Fordítói leírás: `lang/README.TXT` (angolul).
  `XA_NOBOX=1` teszthez kihagyja az üzenetablakot.
- A beszéd (SPEAK_E) angol marad; a grafikába égetett feliratok (pl. a HUD „SCORE”) sem fordíthatók.
- A Y/Z mellett az I is „igen” a kérdéseknél.

## Launcher (2026-12-18, a felhasználó portszabályai szerint, a Walker launchere alapján)
- PC: az `openassault.exe` argumentum nélkül (vagy `--launcher`) a launchert nyitja; a Play `--play --game <játék>`-kal indítja
  újra. Bármely más kapcsoló (tesztek) a launcher nélkül indít. Az exe WIN32 alrendszerű; a konzolkimenet csövön megy (tesztek),
  konzolból indítva a szülő konzoljára. A külön `OpenAssaultLauncher.exe` megszűnt (a deploy törli a régit).
- Kód: `src/launcher/lui.c/.h`, `lang.c/.h` a Walkerből másolva (`D:\ai\workdir\walker-amiga\src`); egy eltérés: `LUI_SDL_STATIC`
  (az SDL az exébe van linkelve, nincs SDL2.dll). `src/launcher/launcher.c`: az OpenAssault oldalai (Képernyő, Hang, Billentyűk
  és egér, Kontroller, Játék, Bővített, Nyelv, Játékfájlok), Eredeti, import (mappa / ZIP a Windows tar.exe-jével), textúra-kimentés,
  benchmark, hozzáigazítás, nyelv hozzáadása. Verzió: `VERSION` itt és `VER`/`VC` az `android/tools/build.py`-ban, együtt emelni.
  A „Bővített” oldal a felhasználó kérésére külön oldal (a szabály 7 oldalt sorol, ez a 8.).
- Beállítások: a játék saját `SAVEGAME\OPENASSAULT.CFG`-je, `[openassault]` szakasszal (a launcher Windows ini-függvényekkel írja;
  egy régi, szakasz nélküli fájl elejére a launcher beírja). A játék a kulcsokat nagybetűsítve olvassa, és mentéskor a nem saját
  sorait (AUTOSTART, TARGETFPS, TOUCH_* ...) a fájl akkori állapotából megtartja (`saveSettings`). `KEYN<n>` / `PADN<n>`: a billentyűk
  és kontrollergombok nevei (SDL-nevek, „Mouse Left”), ezek nyernek a `KEY<n>` / `PAD<n>` felett; PADN-ből csak az első gomb él.
- Képek és ikon (2026-12-18 óta saját rajz, a felhasználó szabálya: semmi nem készülhet az eredeti képeiből): `py tools\make_art.py`
  kódból rajzolja az `art\` mappába (`launcher\scene.bmp`, `launcher\logo.bmp`, `openassault.ico`, `android\res\mipmap-*`); ezek a
  repóban vannak és a kiadásba is mennek. A CMake az `art\openassault.ico`-t fordítja be (id 1). A képek az exe mellett a `launcher\`
  mappában vannak, nem a `data\`-ban: Windowson az a játék DATA mappája. A régi `launcher_art.py` (a játék címképéből) törölve.
- Új kapcsolók: `--benchmark [--bench-secs N] [--preset N]` (L1, rögzített kör, vsync nélkül, `benchmark.txt`; `XA_BENCHOUT=f`
  csak a két számot írja), `--tune FPS` (a `kTune` lépései külön folyamatban, `tune.txt`), `XA_HIDDEN=1` rejtett ablak,
  `XA_DUMPOUT` (az `XA_DUMPDAT` kimenete), `XA_LANGDIR` (Android). F11 = teljes képernyő, Ctrl+F11 / F10 = FPS, Shift+F11 = a
  képkocka-felvevő (korábban F11). FPS és üzenetek valódi betűvel: `src/ui/osd.*` (Windows: Segoe UI GDI-vel, Android: Roboto
  a `GameActivity.renderText`-tel), `Renderer::uploadFont(..., replace)`.
- Tesztek: `OA_LAUNCHER_TEST=1` (a bevitel nem állítja le a visszaszámlálást, nincs üzenetablak), `OA_LAUNCHER_TEST_SHOT=<oldal>:<f.bmp>`
  (ablak nélkül kép egy oldalról), `openassault.exe --launcher --template | --game-template f | --import-texts f | --import <mappa|zip>`.
- Android: `android/app/java/org/portui/` a Walkerből (két eltérés: `PortLauncher.settingsFile()`, az `Ini` kis-nagybetű-független
  kulcsai). `LauncherActivity` (PortLauncher), `PlayMenu` (a jobb felső gomb vagy a kontroller Guide gombja; a játék áll alatta,
  `touch::nextSetting` / `menuOpen`), `TouchPad` (áthelyezés / átméretezés, `TOUCH_<név>=x,y,méret`, TOUCHSHOW / TOUCHALPHA, kontrollernél
  automatikusan eltűnik). A hozzáigazítás Androidon a launcherből egymás után indított rövid benchmarkok sora.
- Leírás: `docs/manual.html` (magyar + angol, egy fájl); a deploy az exe mellé, a build az APK-ba teszi.

## HD textúracsomag
`tools/hdtex/`: `dump.cpp` kiírja a pályák egyedi lapjait (1045 lap, 756 egyedi), `esr.py` a
realesr-general-x4v3 hálót futtatja tisztán numpy-val (a `.pth` súlyfájl a Real-ESRGAN GitHub kiadásából), `batch.py`
4x-re nagyít, majd Lanczos-szal 512-re, JPEG 92. Kb. 6 s/lap CPU-n, `batch.py <k> <n>` szeletekre bontható.
A csomag `HDTEX\` a játék gyökerében, `HDTEX.TXT` jelzi a jelenlétét.

Saját HD textúrák: `--extract <mappa>` → `<hash>.png` + `INDEX.TXT` (mind a hat pálya); a szerkesztett kép a
`HDTEX\<hash>.png|tga|bmp|jpg` helyre kerül, és **csak bekapcsolt HD-nél** töltődik be (a felhasználó kérése: a gyári
textúrát HD nélkül nem szabad lecserélni). Bármilyen méret, alfa = átlátszóság. Részletek: FORMATS.md.
`XA_NOBOX=1` kihagyja az üzenetablakot. Teszteléskor csak .png/.tga/.bmp fájlt tegyél a HDTEX-be (a csomag .jpg-it
ne írd felül), és utána töröld őket.

- Enemy shot colours: the TEX page x00te2 holds green/pink/blue-violet/orange streaks; ENEMYGES (class ENEMY_SHOOT, green), ENEMYGS2 (blue-violet, additive) and ENEMYGS3 (pink, opaque) are the same mesh with other UVs. Class ENEMY_SHOOT_2 has two models in PROTOTYP.DIR; the port now takes the first (GS2, blue-violet, matches the original longplay frame) for shoot_typ 0 and ENEMYGES (green) for shoot_typ 1. Difficulty does not change the model (0x21bdbc only scales numbers). Unverified in game.
- Spiders (Dec 2026): (1) they stepped along the model's +y, i.e. backwards (front is -y), walking away from their
  target; now spiderRot*(0,-1,0). (2) CONNECT_TO_DRIVING (turrets on the L2 big spider t-spider-03-1, L3/L4 lorries,
  L6 espider...) was not parsed: the turret stayed put and blocked its parent, which turned on the spot forever.
  Now parsed (typ.cpp) and the children ride rigidly on the parent's drawn pose (moveDriveChildren); a parent ignores
  its own children when checking blockers. (3) Spiders walk on the visible landscape only (hidden SCAPESWITCH
  landscape overlapped the L2 tunnel and they climbed its invisible walls into the air). (4) Tilt: the up vector turns
  towards the target normal along a great circle (per-angle approach wrapped the wrong way in corners: upside down),
  wall normals with n.y = n.z = 0 keep a0 (atan2(-0,-0) gave 180 deg), and the current plane is kept unless another
  is 0.5 nearer (big spiders feel side walls). Test: L2 M3, XA_HELIPOS=-1651.8,-290.4,-206.8,-1.402, XA_TRACE=456.
  Not yet confirmed in game.
  (5) 2026-12-05 (GitHub issue 2): the turret stayed standing where the spider died. Original 0x70b12 / 0x70d45: every
  frame a child looks for an object of its parent TYP in the object list; when there is none it leaves the list too,
  without a burst. The port removes the carrier at its death, so its turrets go at once (`Combat::removeQuietly`).
  Not done: with several carriers of one TYP the original re-links the child to the first one left. Test: L2 M3,
  XA_HELIPOS=-1651.8,-290.4,-206.8,-1.402, XA_KILL=456, XA_KILLDELAY=2 (new: delays XA_KILL), XA_DRIVEDBG=1.
- *_WHEN_DESTROYED (Dec 2026): a TYP may list several events; they now run one after the other (eventStage). L2
  t-dummytuer-02-1 (hostage-cave grate): APPEAR_WHEN_DESTROYED GEISELEGG, then TIME_EXPLODE_WHEN_DESTROYED GEISELEGG
  3600. A destroyed object does not APPEAR again (the grate shot in MISS_02 came back for good in the MISS_03 save and
  blocked the way); an event "kill" on an inactive target falls back to burst + remove. Loading a save now also turns
  off the collision of destroyed objects. Checked with the user's P1L02M03.SAV (XA_LOADSAVE=1,2,3).
- Cheats and score: with the CHEATS page's infinite health or ammo on, combat.scorePercent = 0 (no points for kills
  or the time bonus). Not checked in a run (XA_HUNT killed nothing).

- TERROR_GOD (Dec 2026): the body turned its BACK to the player (the ENR004 gun arm reaches towards -y = the front, but yaw = yawOf(dp) put +y towards the player). Now yaw = heading + pi; measured with XA_TGDBG=1 (front-to-player dot -1.00 before, +1.00 after; XA_TGOLD=1 gives the old turn). XA_TGARM=<words> fixes the arm angle for tests. The arm's pitch sign is not checked in game.

- *_WHEN_DESTROYED trigger without placed objects (Dec 2026): L2 SHIELD/SHIELDGEF wait for GENERATOR, which is never placed (t-gener-04-1 ...): the port dropped the cell-block energy walls at the mission start (original longplay: blue walls stand). typeGone now lets such a TYP stand for all TYPs of the same behaviour (classesOf). Walls standing at the start checked in a render (L2 M4 cave mouth); that they drop after the generators are shot is not tried in game.

- Player shots (Dec 2026): the crosshair is projected from heli.pos + aim*180, the guns sit 1.6 below the centre; parallel shots ran under the crosshair. They now converge on the crosshair point (180 units) unless a target is locked. The original (RE 0x693c6: straight ahead) was not re-checked; revert in main.cpp (toCross) if it feels wrong.

- Shift+F11 frame recorder (Dec 2026; plain F11 until 2026-12-18): the next 120 frames (every frame, at most 1280 wide, BMP) go to <exe>\screenshots\rec_<n>\f<nnn>_L<level>M<mission>_x_y_z_yaw.bmp (about 2 MB each, ~230 MB). For flicker. XA_AUTOREC=1 records at once (tests). F12 names: openassault_<n>_L<level>M<mission>_x_y_z_yaw_pitch_roll.bmp.

- Turret drawing (Dec 2026, the user: the L2 M9 ship guns shot at him without facing him). The gun models point along -y
  at part angle 0 (measured on all six levels: rohr pivot -> austritt muzzles, rest yaw pi; Rz(turm) turns like the world
  yaw, Rx(rohr, +) lowers the barrel). The port passed the yaw relative to the placement without the half turn and the
  pitch with the wrong sign, so standing turrets were drawn facing away. Now `EnemySystem::turretAim` turns the gun's world
  aim (the same aimYaw / aimPitch that gates and fires the shots) into the instance's model space. Checked in L2 M9 from
  the cockpit (the big guns' muzzles face the player). The turn speed (turm_rotate_speed, 0x73a10) is unchanged; a shot
  still needs the gun within 64/4096 (yaw) and 128/4096 (pitch) of the aim point. Other levels' turrets not looked at.

- TERROR_GOD cloak (Dec 2026, GitHub issue 2 point 4: the big robot in L2 M1 flickered): the port drew the cloaked phase
  (tgT < 0, 200 of every 1000 ticks) and the random flashes near the phase ends by hiding the instance every 2 ticks.
  The original (0x5a0e4) keeps the unit's own model (+0x98) and the model of its TYP's WATER_TYP (+0x9c) and shows the
  second one then (0x8dc8c, 0x8ddfa): TERROR_GOD -> WATER_TERROR, a translucent green copy. Now the model is swapped
  (`e.landModel` / `e.waterModel` for KTerror); the flicker stays only as a fallback without such a model. Checked with
  XA_WATCH=403 in L2 M1 (cloaked look at 13.2 s). The arm pose on the cloak model was not compared with the original.
  The user's F11 recording: the robot vanished in 31 of 120 frames.

- Wasps through rock (Dec 2026, GitHub issue 2 point 5: the friends in the battleship mission flew outside the tunnel):
  `wespeMove` had no wall collision, only a ground clamp, so WESPE units (friends and enemies) flew through rock while
  attacking. The original (0x7e942..0x7eb31) runs the object collision 0x7afb8 after the move and undoes a blocked step
  (flag +0x130); the port now does the same (raycast along the step + 0.7 radius, the step is dropped and the drift
  zeroed). Friendly wasps also pick only targets they can see (an obstacle more than 40 units before the target rules it
  out; their own body is skipped). `XA_WASPDBG=1` prints the blocks. Not seen in the tunnel itself: in scripted tests
  the battleship does not sail.

- Target marks (Dec 2026, GitHub issue 2 point 6: doors, the L1 train / plane and the L2 lifts had marks but could not be
  locked): the original (0x3c1b0) marks only objects whose TYP is named in a mission goal condition (TypList 0x21af58),
  enemy behaviours 0x53..0x7d and the static houses / doors / shields 0x45..0x4a; UNSELECTIBLE and energy are ignored.
  The port marked every enemy unit and every friend; now it marks the goal TYPs only (friends too), see FORMATS.md
  "Célpontjelölések". The smart bomb still takes every enemy on the screen; a locked target without a mark still gets
  one. Checked by screenshots in L2 M9 (turrets marked, friend wasps not) and L2 M1 (the robot, not a goal, unmarked).

- Water glitter and shore foam (Dec 2026, the user wanted something like the sun-glittering water of a shooter's screenshot):
  the Enhanced water switch (`ENH_WATER`) now also adds, in the fragment shader, sun glitter (a wave-slope normal from value
  noise, a low light at (0.4, 0.3, 0.42), sharp highlight + a soft lobe; it must be noise: a few sines gave a regular
  grid of bright tiles) and animated white foam where a water page blends into the bank. The water mask for both is read
  from a blurred mip (level 4) so the texels do not show. Only on textured water (L1 river, seas); checked in L1 M3
  (XA_HELIPOS=287.4,-1735.3,-59.6,-0.079,0.05,0, CFG ENERGYANIM=1 ENH_WATER=1). Untextured water pieces still only ripple.
  Strength and look are guesses: tune in `kFS` (renderer.cpp, "sun glitter" / "shore foam").

## Android version (Dec 2026, package hu.openassault.android)
- `py android\tools\build.py [--no-native]` -> `D:\ai\compiled\Extreme Assault Android\OpenAssault.apk` (arm64 only, minSdk 26,
  target 35, debug key; no gradle: NDK 27.2 + aapt2 / javac / d8 / zipalign / apksigner). Work files:
  `D:\ai\workdir\openassault\android`. SDL2 comes from `build\sdl2-src` (a PC build has to fetch it first). The APK holds no
  original data: the launcher imports the player's own folder or ZIP (OpenAssault.zip works as it is laid out).
- Engine: `src/core/appdir.h` (`XA_BASE` = writable folder instead of the exe's), `src/game/touch.*` (the touch controls'
  values, `touch::show(mode)`, JNI), OpenGL ES 3.0 (`esSource()` in renderer.cpp rewrites the shaders; part matrices as
  3 x vec4). PC test of the ES path: `XA_GLES=1`; of the sticks: `XA_TOUCH=f,t,d,h`. `XA_LOG=<file>` redirects stdout.
- Java: `LauncherActivity` (import, settings, help), `GameActivity` (SDL, own process `:game`, Back = Esc), `TouchPad` (two
  floating sticks, fire button that is also the right stick, rocket, bomb, Thunderbolt, next gun, lock, view, pause).
  The mode numbers and Control indices in TouchPad.java must match touch.h / profile.h.
- Tests on a phone: `args.txt` in `/sdcard/Android/data/hu.openassault.android/files/` (one argument a line, after `env`
  NAME=VALUE lines; `SDL_AUDIODRIVER=dummy` mutes), log in `log.txt` beside it.
