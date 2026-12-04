# OpenAssault – átadási jegyzet Claude Code-nak

A Blue Byte **Extreme Assault** (1997, DOS / 3Dfx) natív újraírása C++17 / SDL2 / OpenGL 3.3 alapon,
Windowsra és Linuxra. Cél: **pontosan úgy viselkedjen, mint az eredeti** („pont ugyan olyan”). Minden
játékmenet-szabályt az eredeti `XA_3DFX.EXE` visszafejtéséből veszünk, nem kitalálunk. Az eredeti
játékadatokat (DATA, DATA.SFX, MUSIC) futásidőben olvassuk; a program nem tartalmaz eredeti adatot.

Hatókör: csak az egyjátékos rész. A hálózati játék (DATA\NETWORK: ARCTIC, CITY, DUEL, HIGHLAND; NET_* típusok) a
felhasználó döntése szerint **nem kell**, ne valósítsd meg.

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
- Energiafal-animáció (2026-12-04, a felhasználó kérésére): Beállítások > Részletek > „Energiafal-animáció” (alapból ki,
  `ENERGYANIM` a profilban). Bekapcsolva az energiafalak textúrázott lapjain fényes sávok haladnak fölfelé (a fragment
  shaderben, `uScroll` = idő; a világ z koordinátája szerinti szinusz). UV-eltolás nem jó, mert a textúrák közös
  256x256-os lapon vannak, átcsúszna a szomszédba. Melyik objektum: STATIC_SHIELD / SHIELD_ENEMY viselkedés, vagy
  SHLD / SHIELD a típus- vagy modellnévben (L2 HANGAR UM-1 kapu: T-SHLD-04-1, BLOCK_ENEMY, modell L2GESHLD).
  Ez nem az eredeti: az eredetiben a kapu áll (a felhasználó videó alapján ellenőrizte). Képen ellenőrizve, játékban még nem.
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
  A port saját szövegei: `lang/<KÓD>/PORT.TXT` („angol = fordítás”, `@name = ` a menüben látszó név).
- `src/core/lang.*`: keresi a `lang` mappát (exe mappája, szülője, nagyszülője), `overlay` (TextDB::load hívja),
  `tr` (port-szövegek), `toFont` (UTF-8 → betűkód). Alapból magyar (`OPENASSAULT.CFG LANGUAGE=HU`), a menüben
  Beállítások → Nyelv váltja (a menü szövegei azonnal), `XA_LANG=EN` tesztre. Az EN az eredeti szöveg változatlanul.
- Betűk: a CP850-es betűkészletekből hiányzó É Á Ó Ő Ű ő ű betöltéskor készül (`Font::addHungarian`: a sima betű +
  az ó ékezete, duplán a hosszúaknál) a szabad 0x91 0x92 0x98 0x9b 0x9c 0x9d 0x9e cellákba.
- `py tools\langcheck.py HU`: lefordítatlan azonosítók, ismeretlen betűk, 128 karakternél hosszabb futószövegek,
  valamint a PORT.TXT kulcsai a `lang::portStrings()` listájához mérve. **Új `lang::tr()` szöveget ebbe a listába is fel kell venni.**
- Új nyelv sablonja: `openassault.exe --export-lang DE` → `lang\DE\` az eredeti angol táblákkal (a felhasználó
  játékadataiból, CP850 → UTF-8, változatlan elrendezéssel) és egy „angol = angol” PORT.TXT-vel; meglévő mappát
  nem ír felül. Az eredeti szöveget a repó és a zip nem tartalmazza. Fordítói leírás: `lang/README.TXT` (angolul).
  `XA_NOBOX=1` teszthez kihagyja az üzenetablakot.
- A beszéd (SPEAK_E) angol marad; a grafikába égetett feliratok (pl. a HUD „SCORE”) sem fordíthatók.
- A Y/Z mellett az I is „igen” a kérdéseknél.

## Indító (OpenAssaultLauncher.exe, csak Windows)
- `tools/launcher/launcher.cpp`: tiszta Win32 (comctl32 v6 manifesttel, DPI-tudatos), az openassault.exe mellett fut.
  Funkciók: Játék indítása, Nyelv (a `lang` mappák + `@name`), HD textúrák és Teljes képernyő. Ezeket az
  `<exe>\SAVEGAME\OPENASSAULT.CFG` LANGUAGE / HDTEXTURES / FULLSCREEN kulcsába írja, a többi sort meghagyja.
  Fordítás készítése (`--export-lang`), Textúrák kinyerése (`--extract <lang szülője>\textures`), mappák és útmutató
  megnyitása. Az openassault.exe-t rejtve, `XA_NOBOX=1`-gyel futtatja, és a kilépési kódból ír saját üzenetet.
- Automatikus indítás (a felhasználó minden launcherre érvényes szabálya): ha nincs egér- vagy billentyűbevitel, a
  beállított idő után magától indítja a játékot (Ki/3/5/10/15/20/30/60 mp, alapból 10; `SAVEGAME\LAUNCHER.CFG`
  `AUTOSTART=N`). A visszaszámlálás a Játék gombon látszik. 100 ms-os időzítő, 1 mp türelmi idő, utána a 4 px-nél
  nagyobb egérmozgás, a lenyomott gomb vagy bármely beállítás megérintése leállítja. Az ablak középen nyílik és előtérbe
  kerül. `OA_LAUNCHER_TEST=1` kikapcsolja a bevitel figyelését (UI-teszthez; a 123-as azonosító az időválasztó).
- `GAMEDIR=` a `LAUNCHER.CFG`-ben: ha az exe fölött nincs DATA (pl. `D:\ai\compiled\Extreme Assault`), a launcher
  innen veszi a játék mappáját, és `--game`-mel indítja a játékot. A `deploy.py` a `compiled` mappát is frissíti
  (exe, launcher, xa_check, lang), és beírja a `GAMEDIR`-t.
- A szövegei angolok, és a játékéval együtt fordíthatók: `lang/<KÓD>/PORT.TXT`. A listájuk a `lang::portStrings()`
  végén van; új szövegnél ide is fel kell venni.
- A `deploy.py` a build mappából a launchert is kirakja az exe mellé és a zipbe.
- UI-teszt: indítás, `PrintWindow` képernyőkép, `BM_CLICK` a gombokra. A vezérlő-azonosítók: 100 Play, 101 Lang,
  102 HD, 103 Full, 104 Code, 105 MakeLang, 106 LangFolder, 107 Guide, 108 Extract, 109 HdFolder. Vigyázz: a
  mappanyitó gombok Explorert nyitnak a felhasználó képernyőjén.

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

- F11 frame recorder (Dec 2026): the next 120 frames (every frame, at most 1280 wide, BMP) go to <exe>\screenshots\rec_<n>\f<nnn>_L<level>M<mission>_x_y_z_yaw.bmp (about 2 MB each, ~230 MB). For flicker. XA_AUTOREC=1 records at once (tests). F12 names: openassault_<n>_L<level>M<mission>_x_y_z_yaw_pitch_roll.bmp.
