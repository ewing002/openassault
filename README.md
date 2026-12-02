# OpenAssault

A Blue Byte **Extreme Assault** (1997) natív újraírása modern Windows és Linux rendszerekre, OpenGL 3.3-mal.
Nem használ DOSBoxot és nem emulál. A program az eredeti játékadatokat olvassa (DATA\LEVELxx), és saját motorral rajzolja ki.

## Futtatáshoz szükséges
A program nem tartalmaz játékadatot; kell hozzá az Extreme Assault saját példánya. A játék mappájában ezek kellenek:
- `DATA` – kötelező (pályák, modellek, textúrák, szövegek).
- `DATA.SFX` – kötelező (hangok és beszéd).
- `MUSIC` – elhagyható. Ha nincs, a játék zene nélkül fut. Ha van, a GOG-kiadás CD-hangjait várja benne OGG fájlokként,
  `track_NN.ogg` néven (két számjegyű sorszámmal: `track_02.ogg` … `track_20.ogg`, a kis-nagybetű mindegy).
  Melyik pálya melyik sávot játssza, azt a játék `INIT.CFG` fájljának `CDAUDIOTRACKS` sora adja meg.
- `HDTEX` – elhagyható, a HD textúrák csomagja.

## Állapot
A 13 lépéses ütemterv és az extrák elkészültek – a részletes lista, a fordítás, a tesztelés és a visszafejtési
munkamódszer a `CLAUDE.md`-ben, a formátumok és szabályok a `docs/FORMATS.md`-ben vannak.

## Indítás
Tedd az `openassault.exe`-t a játék mappájába vagy egy almappájába (pl. `D:\ai\visszaforditasok\Extreme Assault\openassault\bin\`).
```
openassault.exe [--level 1..6] [--mission 1..98] [--fullscreen] [--size 1920x1080] [--game <játék mappa>] [--nomenu]
```
A legegyszerűbb az `OpenAssaultLauncher.exe` (Windows): gombokkal indítja a játékot, és ugyanitt beállítható a
nyelv, a HD textúra, a teljes képernyő, az ablakméret és a teljes képernyős felbontás (Asztal = az asztal felbontása).
Ha nem nyúlsz hozzá, a beállított idő után (alapból 10 mp, a Játék gombon visszaszámol) magától elindítja a játékot;
az Automatikus indítás sorban ez kikapcsolható.
A játékban ugyanez a Beállítások → Grafikai részletesség oldalon van (`OPENASSAULT.CFG`: `WINDOWSIZE=1280x720`, `FULLSCREENSIZE=0x0`);
a `--size` kapcsoló az ablakméretet egyszer felülírja. Új fordítási sablont és textúraexportot is készít, parancssor nélkül.
Paraméter nélkül a főmenü indul (nyilak/egér + Enter); `--level`/`--mission` közvetlenül a küldetést indítja.
A szövegek alapból magyarul jelennek meg (a `lang` mappa az exe mellett), angolra a Beállítások → Nyelv sorral lehet váltani.
Új fordításhoz az `openassault.exe --export-lang DE` kiírja a `lang\DE\` mappába az eredeti angol szövegeket
(a játék adataiból); a lépések a `lang\README.TXT`-ben vannak.
Saját HD textúrák: az `openassault.exe --extract <mappa>` kiírja a pályák textúráit PNG-be (`<hash>.png`, lista:
`INDEX.TXT`). A szerkesztett vagy felskálázott képet ugyanazon a néven a játék `HDTEX\` mappájába kell tenni; csak
bekapcsolt HD textúránál töltődik be. Bármilyen méretű PNG/JPG/TGA/BMP jó, az alfa csatorna az átlátszóság.
## Vezérlés
Az alapértelmezett kiosztás. A billentyűk, az egérgombok és a kontroller gombjai a Beállítások → Vezérlés oldalon átállíthatók
(a botok kiosztása és megfordítása is).

| Funkció | Billentyűzet | Egér | Kontroller |
|---|---|---|---|
| Előre / hátra | W, Fel / S, Le | | bal bot fel/le, D-pad fel/le |
| Fordulás | Balra, Jobbra | egér vízszintes mozgatása | jobb bot balra/jobbra, D-pad balra/jobbra |
| Oldalazás | A / D | | bal bot balra/jobbra |
| Emelkedés / süllyedés | Szóköz, E / Ctrl, Q | | jobb bot fel/le, RB / LB |
| Gyorsítás | Shift | | bal bot lenyomása (L3) |
| Tűz (a fegyverek előre lőnek) | F | bal gomb | RT |
| Fegyverváltás | Tab, 1 / 2 / 3 | görgő | Y |
| Irányított rakéta (a kijelölt célpontra) | R | jobb gomb | LT |
| Okosbomba / thunderbolt | B / T | | B / X |
| Célpont kijelölése (két gomb) | G / H | középső gomb | R3 / L3 (bot lenyomása) |
| Pilótafülke / külső nézet | F2, V | | Back |
| HUD be / ki | F4 | | |

- **Egér:** a vízszintes mozgás fordítja a helikoptert, és ugyanúgy gyorsul és lassul, mint a kontroller botja. Függőlegesen nem
  céloz: szabad célzás az eredetiben sincs, a fegyverek a kijelölt célpontra ±13°-on belül maguktól céloznak.
- **Külső nézet:** körbenézés: Alt (kontrolleren az A gomb) nyomva + egér (jobb bot), elengedéskor visszaáll. Fix oldalak: F3
  körbeléptet (mögötte, jobbról, elölről, balról), Alt (vagy A) + nyíl (vagy D-pad) közvetlenül választ.
- **Menük:** nyilak / egér + Enter, Esc vissza; kontrolleren a bal bot vagy a D-pad lép, A = Enter, B = vissza. A kérdésekre
  I vagy Y (igen), N (nem); kontrolleren A / B.
- **Játék közben:** Esc = a küldetés megszakítása (kérdés), kontrolleren Start. Az eligazítást a Szóköz, Esc, Enter vagy egérkattintás
  (kontrolleren A) átugorja.
- **Egyéb billentyűk:** F1 szabad kamera (WASD, Q/E, jobb egérgomb a nézelődéshez), F6 látótáv, F7 / F8 látótávolság-szorzó
  csökkentése / növelése, F12 képernyőkép, Alt+Enter teljes képernyő / ablak.

## Fordítás
Windows, egy kattintással: `build.bat` (ellenőrzi az eszközöket, a hiányzókat felajánlja a telepítésüket, és a
kész programokat `dist\OpenAssault\` alá teszi).
Windows (Visual Studio 2022 vagy MinGW): `cmake -B build && cmake --build build --config Release`
(az SDL2-t a CMake automatikusan letölti, ha nincs telepítve).
Linux: `sudo apt install libsdl2-dev cmake g++`, majd ugyanígy.
Windows-exe Linuxon: `cmake -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake -DCMAKE_PREFIX_PATH=<SDL2-mingw>/x86_64-w64-mingw32`.

A fájlformátumok leírása: `docs/FORMATS.md`.
