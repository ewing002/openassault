# Extreme Assault (1997) – visszafejtett fájlformátumok

Minden többbájtos érték little-endian. A koordináták egész számok („game unit”), a Z tengely felfelé mutat.

## Szöveges fájlok (*.TYP, *.DEF, *.SCR …)
Bájtonként XOR 0xFF (bitenkénti NOT). A `3DI` / `[` kezdetű fájlok sima szövegek.

## TEXTURES\TEXTURE.DIR / TEXTURE.LIB
A DIR szöveges, soronként: `név  2  index  offset  méret  időbélyeg`. A LIB-ben egy textúra kétféle lehet:
* 131072 bájt: nyers 256×256-os RGB565,
* `VISN` fejléces, tömörített kép (lásd lent).

### VISN (JPEG-szerű kodek, `src/assets/visn.cpp`)
```
0  "VISN"
4  u16 szélesség, u16 magasság
8  u8 minőség (1..100, JPEG-skála)
9  u8 formátum (2 = 8×8 blokk, 4:4:4)
10 bitfolyam: 16 bites LE szavak, MSB-től olvasva
```
* Két kanonikus Huffman-tábla (Cb/Cr és Y). A kódhosszakat egy fix, 17 szimbólumos metatábla kódolja (delta + nulla-futam).
* Blokkonként: 6 bit = AC-együtthatók száma, 12 bit = DC−0x800, utána AC-szimbólumok cikcakk sorrendben. Szimbólum ≤ 0x74: érték = sym−0x3A; 0x75–0x80: (sym−0x74) bites előjeles érték.
* Kvantálás: a szabványos JPEG luma/chroma táblák a minőséggel skálázva, AAN-szorzókkal; AAN IDCT, majd >>3.
* Sorrend 8×8-as egységenként: Cb, Cr, Y. YCbCr→RGB565 együtthatók: 1.402, −0.34414, −0.71414, 1.772.
* A C++ port mind a 138 LEVEL01-es textúrán bitre azonos az eredeti asm rutinnal (unicorn emulátorral ellenőrizve).

## OBJECTS\PROTOTYP.DIN / PROTOTYP.BIN
DIN: 18 bájtos bejegyzések: `char név[14]`, `u32 offset a BIN-ben`.

Objektum a BIN-ben:
```
0x00 s32 sugár
0x04 s32 minX,maxX,minY,maxY,minZ,maxZ
0x32 chunk-lista: (u16 tag, s32 érték) … 0xFFFF-ig
```
Az offsetek az érték mezőhöz képest relatívak, és visszamutathatnak más objektumokba is (a LOD-ok megosztják az adatot).

| tag | jelentés |
|-----|----------|
| 0x00 | csúcsblokk az aktuális alkatrészhez: `u16 n`, n × `s32 x,y,z` (a pivothoz képest) |
| 0x04 | normáltábla: `u16 n`, n × `s16 x,y,z` (1.0 = 16384) |
| 0x14 | poligon BSP-fa |
| 0x40 | alkatrész nyitása (push): rekord `s32 pivot x,y,z, u32 csúcs-vége, u32 azonosító, 0` – a pivot a szülőhöz képest értendő |
| 0x44 | alkatrész zárása (pop), ugyanarra a rekordra mutat |
| 0x48 | az alkatrész animációs változójának bájtoffsete (TYP: VARIABLE_OFFSET; 3 × s16 szög: alfa, béta, gamma) |
| 0x9C | mint a 0x48, de az alkatrész mindig a kamera felé fordul (halo, füst, láng) |
| 0x4C+4·m | LOD-választó (m = DETAIL_METHODE): `u16 n`, n × `u32 modellindex` (részletestől a durváig) |
| 0x78 | érték = modellindex: a geometria egy másik modellé (.3D1 → .3D0) |
| 0x18, 0x24, 0x28, 0x70, 0x74, 0x7C, 0x80, 0x94 | jelzők (még nincs feldolgozva) |

A csúcsindexek az összes alkatrész csúcsainak összefűzött tömbjére vonatkoznak. A 0x40-es rekordok sorrendje nem azonos a TYP PARTMETHODS sorrendjével; a kettőt a változóoffset köti össze.

BSP-fa csomópont: `s16 -1, s16 normálindex, s32 távolság, u16 elülső méret`, utána az elülső, majd a hátsó részfa.
Levél: `u16 darabszám`, majd poligonok:
```
u16 rajzolási típus  (0 lapos, 4 gouraud, 8/16 textúrázott, +4 színkulcsos átlátszó)
s16 normálindex (1-alapú, előjeles), s32 síktávolság
u16 rekordhossz (ezzel a 8 bájtos előtaggal együtt)
u16 szín (RGB565), u16 n, n × u16 csúcsindex
textúrázott: n × (u16 u, u16 v) [0..32767], u32 textúralap
gouraud:     n × u16 árnyalás, u16 rámpa
```
A 0xF01E/0xF01F (magenta) lapos poligonok láthatatlan ütközőfelületek.

## SCAPES\WORLD.DIR / WORLD.BIN
A DIR a *.3dw csoportokat sorolja fel (`név 11 offset`). A BIN 38 bájtos rekordokból áll:
```
u32 ?, u32 objektumosztály, u32 prototípus-index, s32 sugár,
s32 x, y, z, s16 szög[5]   (4096 = 360°, az utolsó kettő: dőlés, irányszög)
```

## OBJECT.TYP (XOR 0xFF)
A `[TYP]` bejegyzések sorszáma az objektumosztály (WORLD.BIN és PROTOTYP.DIR 4. oszlopa).
* `BEHAVIOR` – a viselkedést megvalósító kód neve (pl. ADV_HELI, TREE, GROUND),
* ROTATE_PART futásidőben (2026-12-04): a TYP-esemény 5-ös típusú (betöltő 0x4f71b, táblázat 0x2173c8 + n·0x26, másolat
  0x214dc8). A képkockánkénti eseményhurok (0x58309, ág 0x5918a → 0x59194) a TYP minden objektumánál az alkatrész
  szögszavait (`[obj+0x1c] + rész·6`, három előjeles szó) a SPEED értékek · tick értékkel növeli, előjelváltás nélkül.
  A port ugyanígy számol. Rajzolás: a PARTMETHODS-kezelők (0xe837d–0xe8540, ugrótábla 0x1845c8) a szögszavakat
  `[obj+0x1c] + eltolás` helyről, előjelváltás nélkül adják át: bx = a0, cx = a1, dx = a2.
  - 0xe29b3 (tárolás sorfolytonosan): [cc·cd − sb·sc·sd, −(sb·sc·cd + cc·sd), −cb·sc; cb·sd, cb·cd, −sb;
    sb·cc·sd + sc·cd, sb·cc·cd − sc·sd, cb·cc] (b = a0, c = a1, d = a2).
  - 0xe2b16: ugyanez negált szögekkel, transzponált elrendezésben. 0xe2979: csak z ([c, −s, 0; s, c, 0; 0, 0, 1]).
  - A vertextranszformáció (0xe1ddc) sorvektoros (x' = x·m0 + y·m3 + z·m6), a tényleges forgatás tehát a
    transzponált.
  - A port képletei: TranslateRotate = S·0xe29b3ᵀ·S, RotateGaAlBe = S·0xe2b16ᵀ·S (S = diag(1, −1, 1), numerikusan
    ellenőrizve). Ugyanez az S van az illesztett elhelyezésben is, így az irány egyezik a tárgyakéval.
* `ROTATE_PART i SPEED a b g` – az i. PARTMETHODS-alkatrész szögei tickenként ennyivel nőnek (4096 = 360°),
* `[PARTMETHODS]` – `NAME név MÓDSZER VARIABLE_OFFSET n`; a módszer NO_ROTATE, ROTATE_BE_AL_GA, ROTATE_GA_AL_BE, TRANSLATE_ROTATE vagy ROTATE_LIKE_CAMERA.
* Tengelyek: alfa = X, béta = Y, gamma = Z (függőleges). A világrekord szögei: `szög[2..4]` = alfa, béta, gamma.

## ENEMY.DEF (GLOBAL és pályánként, XOR 0xFF)
`[BEGIN] NÉV` … `[END]` blokkok `kulcs érték` sorokkal. A NÉV a TYP `BEHAVIOR` értéke, akár változattal (pl. `BLITZ_ENEMY.invade`); a pálya fájlja felülírja a GLOBAL-t.
Fontos kulcsok: `get_damage` (életerő), `score`, `cause_damage`, `shoot_*`, `speed`, `rotatespeed`, `accelerate`, `brake`, `shield`.
Az `ENEM_PAR.DEF` a kulcsnevek és a belső paraméterindexek megfeleltetése.

## Robbanás-animációk (DATA\GLOBAL\EXPL*, EXPSMOKE)
`EXPLO.nnn` = tömörítetlen 24 bites TGA képkocka (48×48, illetve EXPLSML: 16×16), fekete háttér → összeadó keverés.
EXPLAIR\SMALL, EXPLGRND\SMALL: 16 kocka (001–016), EXPSMOKE: 16 kocka (000–015), EXPLSML: 8 kocka (000–007).

## Hangok (DATA.SFX\SOUND)
Szabványos 8 bites mono WAV-ok; `SAMPLES.SET`: `NÉV.WAV hangerő(0–100)`.

## Útvonalak (PATH\*.PTH, XOR nélkül)
`[PATHFILE]`, soronként `POS x y z TIME t FLAG f SPEED s` (játékegység, sebesség tickenként), `[ENDPATHFILE]`.
A TYP `PATH` kulcsszava rendeli az objektumhoz; `PATHACTIVATIONAREA`, `ACTIVATIONAREA`, `SHOOTACTIVATIONAREA` távolságok ezred-játékegységben (= 1000 egység).

## Küldetések (MISSIONS\MISS_nn.SCR, XOR 0xFF)
* `[ENEMYSCAPE] név.3dw` – az aktív ellenfélkészlet(ek) a WORLD.DIR csoportjai közül (a többi enemy*/enemx* rejtve),
* `[MISSIONTIME] p:mp`, `[SCALEADVSHOOTS] %`, `[SCALEENEMYSHOOTS] %`, `[MUSIC] x.XMI`, `[SCAPE] SWITCH_…`,
* `[BRIEFING]…[ENDBRIEFING]` – eligazítás-szkript (SETCAMERA *.MOT, TEXT n POS x y …),
* `[MISSIONGOALS]`: `[SUCCESSFULL]`/`[FAILED]` blokkok `IF …` feltételekkel, utána a művelet: `[LOADMISSION] x`, `[LOADSUBMISSION] x`, `[CONTINUEMISSION] x`, `[LOADNEXTMISSION]`.
* Feltételek: `IF DESTROYED TYP név`, `IF DESTROYED NR n`, `IF COLLIDED TYP ADV WITH (SPHERE) x y z r`, `IF PATHLASTPOSREACHED TYP név`, `IF RESCUED …`, `IF ORDER n`.

## Betűkészletek (MENU\FONT\*.DAT)
TGA (24 vagy 16 bit), 256 azonos szélességű cella egymás mellett (cella = karakterkód). A magenta (255,0,255) átlátszó, a sárga cellák nem definiált karakterek.
S_HIGH (12×15), B_HIGH (17×22), S_LOW, B_LOW, FONT1212, FONT5X5E. A fájl végén Photoshop-metaadat van.
- A cellák a 850-es kódlapot követik (a menü GFX\FONT, FONTDARK, FONTUSEL, HEADFONT, PILOTFNT is). Kitöltött felső
  cellák: 80–85, 87–8E, 90, 93–97, 99, 9A, A0–A8, AD, B5, D6, E0, E1, E9, F8, F9. Magyarul ebből megvan: á é í ó ö ú ü
  Í Ö Ú Ü; hiányzik az É (a 0x90 È), az Á (a 0xB5 Ä/Å), az Ó (a 0xE0 egy második ó), valamint az Ő Ű ő ű.
- Az ékezetes nagybetűk a sima betű, fölötte az ékezettel; az ékezet és árnyéka hozzáér a betűhöz. A kisbetűs ó
  ékezete a sima o fölött tisztán áll. A PILOTFNT (6×7) ékezetei 1 sorosak.

## Szövegtáblák (*.CHR)
`[n]{szöveg}` bejegyzések (a szöveg több soros is lehet; `;`-vel kezdődő sor megjegyzés). GLOBAL\TEXT\INGAME.CHR (játék közbeni üzenetek), MENU\TEXT\GFX.CHR (menük), LEVELxx\MISSIONS\MISSION.CHR (eligazítás), SPEAK.CHR (beszédfájlok – a GOG-kiadásból hiányoznak).

## Eligazítás
Az SCR `[BRIEFING]` szkriptje tickekben (70/s) dolgozik: `SETCAMERA x.MOT`, `CAMERA_WAIT_FOR_END`, `TEXT n POS x y WIDTH karakter` (1024×768-as koordináták), `TEXT_ALWAYS`, `TEXT_OFF n`, `TEXT_WAIT_FOR_END`, `DELAY n`, `SELECTTARGET típus`, `SETCAMERATO típus ISO ZOOM z ANGLE fok TIME t`, `HELIMOTION x.HLM`, `DISTORT n`, `ZOOM_FROM_COCKPIT_TO_BRIEFING`, `ZOOM_FROM_BRIEFING_TO_COCKPIT`.
* *.MOT: `[CAMERAFILE]`, soronként `SRCPOS x y z SRCTIME t DSTPOS x y z DSTTIME t FLAG f` (kamera helye és nézési pontja).
* *.HLM: `[HELIMOTIONFILE]`, soronként `POS x y z ANGLE a b g`.

## Időalap
A tick 60 Hz (visszafejtve): a küldetésidő-számláló egysége 1/60 s (perc = v/3600, mp = (v/60)%60). Képkockánként az utolsó 4 kocka
átlagos tickszáma (max. 15) vonódik le.

## Visszafejtett játékértékek (XA_3DFX.EXE)
* `[MISSIONTIME] m:ss` (0x51737): `idő += (m*60+s)*60*133/100` – összeadódik, a megmaradt idő átvihető; 0-nál nem történik semmi.
* Pajzs [0x253960], max 0x26AC = 9900; a sáv szélessége `kép_szél * pajzs / 9900`, helye (275,10); halhatatlanságnál villog.
* Új játék: pajzs 9900, fegyver 0, lőszer 1000/1000/0, szintek 0, 3. fegyver nincs, rakéták 0 (nehézség 1) ill. 2 (nehézség 2).
* Tüzelési mód = ⌈lőszer/2000⌉ (max 2). Gépágyú: 16/8/5 tick, 1/2/3 cső; POWER_SHOOT: 24/16/12 tick; lövésenként −10 lőszer.
  Lövedéktípus a szint szerint: MG_SHOOT, _1, _2 (300/400/600), POWER_SHOOT, _1, _2 (1500/2400/3200), ROCKET_SHOOT 10000.
* Viselkedéstábla 0x17CF50 (0x56 bájtos rekordok: név, második név). 0x81 NEVER, 0x82 RANDOM, 0x83 RANDOM_SELDOM, 0x84 RANDOM_BETTER,
  0x85 RANDOM_SHIELD, 0x86 RANDOM_AMMO, 0x87… az extrák (SMARTBOMB, FREEZEBOMB, RADAR, INVISIBLE, WEAPON1-3MUN, WEAPON1-3LEVEL, ROCKETS,
  IMMORTAL, SHIELD, MAXSHIELD, MEGASHIELD, NAVCOM, MAGMA_ACTIVATE, MAGMA, HOSTAGE).
* Extra-ledobás (0x731a1): közös ölésszámláló; RANDOM ha ≥ 3+rand%2, SELDOM ha ≥ 10+rand%3 (utána nullázódik). Típus rand%101 alapján:
  RANDOM/SELDOM: <50 WEAPON1MUN, <90 WEAPON2MUN, különben ROCKETS; BETTER: <5 SMARTBOMB, <80 MAXSHIELD, <90 FREEZEBOMB, különben ROCKETS;
  RANDOM_SHIELD: <75 SHIELD, különben MAXSHIELD; RANDOM_AMMO: <40 W1MUN, <80 W2MUN, különben ROCKETS. A ledobott extra a pálya
  (föld alá rejtett) extra-készletéből kerül a roncs helyére.
* Felvétel (ugrótábla 0x79390): SMARTBOMB/FREEZEBOMB +1 (max 99), WEAPONnMUN +2000 (max 6000), WEAPONnLEVEL +1 (max 2),
  WEAPON3LEVEL a 3. fegyvert engedélyezi, ROCKETS +1 (max 6), IMMORTAL 10000 (tickenként −6 ≈ 28 s), SHIELD +2000, MAXSHIELD = 9900.
* HUD-fegyverpanel (0x3ee4e): WEAPON1.DAT lőszersáv (44,11) és (44,31), szélesség `min(lőszer,4000)/4000`; WEAPON3.DAT (45,52);
  ikonok 1BIS3/2BIS3/3BIS3 (szint szerint) – forrás (0|35, 0, 35×23) → (9,7), (·, 29, 35×20) → (9,30), (·, 55, 35×23) → (9,50); jobb oszlop = kiválasztott.
* HUD-számok (0x44ee8, balról, vezető nullákkal): pontszám 7 jegy (56,437), idő (12,418) és (43,418), okosbomba (569,35),
  thunderbolt (569,56), MAGMA/100 (569,77) – CPDIGITS; lőszer/10 3 jegy DIGITSLO-val (LORES, 7×6) a (130,16/36/56) helyen;
  rakétaikonok (537+15i, 11). Üzenetek (INGAME.CHR 14–25) 120 tickig, y = 354, középre igazítva.
* Fegyvernevek: RAZOR GUN, LASER CANNON, FIRE FLASH. A FREEZEBOMB extra a THUNDERBOLT (ROCKET_THUD lövedék, 20000);
  az okosbomba (0x3c0a8) minden követett célpontra indít egy SMARTBOMB_SHOOT-ot, ha nincs: „NO TARGET AVAILABLE”.
* Ellenséges lövedék (0x8915a): shoot_typ 0 → ENEMY_SHOOT_SMALL, 1 → ENEMY_SHOOT. Lövedéksablonok: 0x5e7d0-tól
  (viselkedésindex → 32 bájtos rekord, pl. ENEMY_SHOOT 0x1eb088, SMALL 0x1eb048, SMALL_ROCKET_ENEMY 0x1eae68).
* A DEF-paraméterek a TYP-rekordban: 0x1ece74 + 4*index (index az ENEM_PAR.DEF szerint), TYP-rekord 0x114 bájt.
* ENEM_PAR.DEF: a DEF-kulcsok paraméterindexei (pl. shoot_typ 5, not_shoot_t 29, cause_damage 33, get_damage 34, score 35).

## Pilótafülke-HUD (GLOBAL\COCKPIT)
* `*.RLE`: 16 bites RLE kép. s16 tokenek: negatív n = n átlátszó pixel, pozitív n = n darab RGB565 pixel következik.
  A 3DFX\HI.RLE 1024 pixel széles sorokból áll (1024×480), ebből 640×480 a látható HUD; FULL\LO.RLE 320×200.
  HI = teljes HUD, HI_SHD = csak pajzs + célzókör, HI_NET = hálózati változat, D6-MAIN/D6-SHW = keret.
* `ITEM\HIRES\*.DAT`: TGA-k (16 bites esetén magenta kulcsszín): CPDIGITS (számjegyek 13×16), SHIELD (pajzssáv), HAIRCR (célkereszt),
  TARGET/TARGETF (célpont-jelölő), VORHLT (előretartási pont), ROCKET, WEAPON1/3, 1BIS3–3BIS3 (fegyverszintek).
* Elemek helye a 640×480-as képen: pajzssáv (275,10); rakétaikonok x 538–624, y 13–31; számlálók x 565–597, y 35–51 és 56–72;
  idő x 9–70, y 418–434; pontszám x 9–147, y 437–453; radar középpont (581, 401), sugár ~47.

## Zene
A GOG-kiadásban a CD-hang `MUSIC\track_NN.ogg`. Az INIT.CFG `CDAUDIOTRACKS=13@17@…` sora a DATA.SFX\MUSIC XMI-fájljainak ábécésorrendjéhez
(BOSS, DEAD, END, GAMEOVER, LEV1A, …, MISSION, TITEL) rendeli a CD-sávokat. A küldetésfájl `[MUSIC] lev1a.XMI` sora választ.

## Menü (DATA\MENU)
* GFX\*.DAT: TGA-k. TITEL (címkép), MENU (háttér, tartalompanel kb. x 130–620), CREDITS, FONT/FONTDARK/FONTUSEL (256×12 px cella),
  HEADFONT (256×17 px), LINIE/LINEDARK (421×3 vonal), PLAYER, MPATH, HIGSCOR, PILOT2–4. TEXT\GFX.CHR: a menüszövegek.

### Indítóképek és forgó logó
- Indulás (0x9fe02): `MENU\GFX\bluebyte.DAT` 170 tickig (időzítő 0x261044, ugyanaz, mint a játéké) vagy gombnyomásig
  (billentyű / egér, 0xb3000), utána a `MPATH.DAT` (Mplayer-reklám, ha a fájl megvan) 100 tickig, alul a GFX.CHR 182
  „Press any key...” FONT.DAT-tal, középre, y = 431. Végül a `TITEL.DAT` gombnyomásig, a 182-es szöveg y = 460-on, és
  a PILOTFNT-tel `VERSION R 1.2.3 3DFX` a (4, 470) helyen. Áttűnés nincs.
- A menü tartalomfelülete (0xafc78) a (120, 20) pontnál kezdődik, 501×441. A lapok fejléce (HEADFONT) y = 70-en, ennek két
  oldalán a `MENU\BACKGRND\EAL0000..0031.DAT` (64×48, magenta kulcs) forgó logó (0xa17ef): számláló menükockánként +8,
  0x200-nál nullázódik, a képkocka = számláló/16; a két példány középpontja x = 250 ∓ d, y = 82 (a felülethez képest),
  d = 100, francia nyelven (0x253aec = 2: GERMAN/ENGLISH/FRENCH) 130. A port 60 menükockát vesz másodpercenként
  (kb. 1,07 s egy fordulat), és a 68 pixelnél szélesebb fordított fejléc mellett is 130-at használ.

### Lebegés (0x6458e)
- Ha a játékos nem kormányoz előre, oldalra és fordulni sem ([0x193388], [0x193254], [0x193390] = 0), a helikopter
  minden képkockán tickszámmal szorozva elmozdul: x += sin(((T + fázis)·27) & 0xfff) / rand(1500..3000),
  z += sin((T·33) & 0xfff) / rand(1000..8000) (egész osztás; T = 0x21c218 tickszámláló; a szinusztábla a
  `DATA\IMG\TRIG.IMG`, 4096 elem, 16383 = 1). Kormányzáskor új fázis: rand(0x400..0x1000). Ha 50 ticknél régebben a
  földön áll (0x253c24, ideje 0x21be7c), nincs lebegés. Ez kb. ±18 cm oldalra és ±7 cm fel-le.
- Az eligazítás alatt is fut, és a rotor is forog (az objektumok frissítése megy tovább). A port a rotorszöget az
  eligazításban is lépteti, és a lebegést a repülés és az álló eligazítás tickjeiben is számolja.

### Pilótafülke-kamera fordulásnál (0x62f98, 0x66c31)
- Tickenként (helikopter): a fordulási bemenetből (R, ±12) cél = R·6144; C ezt 0x800-as lépésekkel követi, D += (C − D)·32/512.
  A kamera extra gamma-szöge [0x253b50] = D/512 (teljes fordulásnál ±144 a 4096-ból, ≈ ±12,7°), a fordulás irányában
  előresiet. A magasság-bemenetből (H, [0x1933a8]) A felfelé H·1024-ig, lefelé H·2048-ig lép 0x200-zal, B ugyanígy
  simul, az extra alfa [0x253b4c] = B/512 (fel +24, le −48). A tanknál (0x647e5) csak a fordulási rész van.
- A kameramátrix (0x66c31) a helikopter szögeiből és az (alfa + nézetirány, 0, gamma) extra szögekből készül; a fülke
  modellje a helikopter szögeivel rajzolódik, ezért fordulásnál a keret oldalra csúszik a képen. A nézetirány
  [0x1933ca..ce] a körülnézés (balra/jobbra/hátra), 0x73b1c-vel simítva.

### Átvezetők (HELIMOTION) kamerája (0x67fbd)
- Kezdéskor [0x21bf1c] = tick, a cél [0x21bef4..fc] mindig a HELIMOTION aktuális (interpolált) pontja. A kamera
  helye a cél + k·(10000, 15000, 0), k = 0..9: a legtávolabbi pont, amelytől a következő lépés szakasza még szabad
  (0x57570: GROUND, BUILDING_FRIENDLY és egység-listák).
- 250 tickig ez az álló kamera nézi a helikoptert; 250 és 400 tick között a 6-os követőnézet felé közelít tickenként
  ((t − 250)/4 + 4)/128 aránnyal; utána a 6-os nézet (40000 távolság, −0xa0 bólintás).
- A kép szélesvásznú: egy felvétel alapján 480 sorból fent és lent 72 sor fekete (640×336-os kép). A sávot rajzoló
  hívást az exe-ben nem találtam meg.

## Küldetésterület (MISSIONS\*.BRD)
`[CAMERAFILE]` formátum; a `DSTPOS x y z` pontok XY-ban a küldetésterület sokszöge (a SRCPOS és a z csak a szerkesztő kamerája).
Az eredeti (0x3dd3f) a területen kívül töltött ticket számolja: 180 tick után „RETURN TO MISSION AREA!” (INGAME.CHR 0)
másodperc-visszaszámlálással, 780 tick után a küldetés elbukik.

## Küldetéscél-szintaxis
`IF DESTROYED [NR n] TYP a[,b]`, `IF RESCUED NR n TYP t` (felvett túszok), `IF ORDER k <feltétel>`, `IF COLLIDED TYP ADV WITH (SPHERE) x y z r`,
`IF PATHLASTPOSREACHED TYP t`. [SUCCESSFULL]: minden feltétel; [FAILED]: bármelyik. Feltétel nélküli [SUCCESSFULL] + [LOADNEXTMISSION]:
az eligazítás (pl. HELIMOTION) után azonnal. [CONTINUE]: nincs saját művelete.
- `TYP a,b` (0x38bf0): a felsorolt típusok darabszámai összeadódnak. NR nélkül egyikből sem maradhat egy sem; NR-rel
  az összesen elpusztítottak száma ≥ n. Nem „bármelyik típus”: az L1 MISS_04 shoot_house1,shoot_house2 feltételéhez
  mind a 12 háznak pusztulnia kell.
- Tárgyak lerakási szögei (WORLD angle[2..4] = x, y, z): a forgatás Rx(−x)·Ry(+y)·Rz(−z), a függőleges tengely
  körüli forgatás a legbelső (`worldObjectRotation`).
  - A z-szög az óramutató járásával megegyezően forgat: az L1 börtönének négy generátora (0, 1014, 2042, 3064) csak így
    néz befelé.
  - Az x és az y előjele és a sorrend illesztésből jön: a talajon fekvő, döntött tárgyakra (pókok lejtőn, tornyok) a
    6 sorrend × 8 előjel közül csak a z-belső, x−, y+ változatok illeszkednek (L3 25/26, L5 11/11, L6 1/1).
  - A HLM eligazító repülések szögeit a port ugyanezekkel az előjelekkel használja (bólintás −x, dőlés +y, irány −z).
    Ellenőrzés: a negált irány 0,994-gyel mutat a haladás felé; a dőlés a kanyar belseje felé esik.
  - Az egységek kezdő iránya és a játékos indulási iránya is −a4. A PLUTO szöge nő, vagyis az óramutató járásával
    megegyezően forog.

## Ellenfelek (XA_3DFX.EXE, Ghidra-val visszafejtve)
* Viselkedés-elosztó: 0x88184; `switch (viselkedésindex)` (0x53 BUILDING … 0x7c R_TURM, név a 0x17CF50 táblában).
  Viselkedésfüggvények: WESPE 0x7d970, MOSQUITO 0x7ec44, BLITZ 0x7f99c, PANTHER 0x818bc, BUGGY 0x82950, AMBUSH 0x839c8,
  TUNNELPATH 0x84b4c, DRILL 0x84360, MARS 0x85e44; G_TURM/R_TURM: csak célzás+lövés.
  - Az elosztó indexe = viselkedés − 0x53, ugrótábla 0x880c8. G_TURM (0x7b) kódja 0x8cfcf, R_TURM (0x7c) kódja 0x8cc39.
  - Az R_TURM a 0x7c4d0-t mindig SMALL_ROCKET_ENEMY lövedékkel hívja (0x8ce9c: ebx = 0x1eae68).
  - A G_TURM a 0x7c4d0-t a shoot_typ szerinti lövedékkel hívja (0x8d096, a 0x8915a-ban választott sablon): 0 → ENEMY_SHOOT_SMALL,
    1 → ENEMY_SHOOT.
  - A DEF-ben minden G_TURM-nak van `rocket_min_range 10` kulcsa, de ez nem tesz rakétássá. A port korábban emiatt minden
    G_TURM-mal rakétát lövetett (pl. az L2 alagút EBOLA-tornyaival); 2026-12-03 óta javítva.
* DEF-paraméterek: a TYP-rekordban 0x1ece74 + 4*index; az indexek az ENEM_PAR.DEF szerint (pl. speed 0, rotatespeed 1,
  shoot_random 2, shoot_speed 3, shoot_salven 4, shoot_typ 5, minalpha 21, maxalpha 22, gamma 23, shoot_typ2 24,
  turm_rotate_speed 25, shoot_number 28, not_shoot_t 29).
* Célzás és lövés (0x7c4d0): célpont = a lövedék és a játékos (átlagolt) sebességéből számolt találkozási pont (0x7c1fc);
  a torony („turm”) és a cső („rohr”) képkockánként `eltérés * clamp(turm_rotate_speed * tick, 2, 480) / 512` arányban fordul
  (0x73a10); lövés, ha az eltérés < 64 (vízszintes) ill. < 128 (függőleges) egység (4096 = 360°); két lövés között
  shoot_salven tick; shoot_number lövés után not_shoot_t tick szünet. Járművek nem támadó állapotban shoot_random/1000
  eséllyel lőnek tickenként; tornyok mindig, ha a játékos a lőtávon belül van.
* WESPE (0x7d970) állapotgép: 0x80 megközelítés (sebesség×3) a céltávolságig (kezdetben wespe_max_r) → 0x400 emelkedés a játékos
  magassága + wespe_high_offset szintre (max 300 tick) → 0x800 lebegés wespe_wait_shoot_t → 0x100 célzás/lövés wespe_shoot_t →
  0x1000 oldalazás wespe_fly_left_t (váltakozó irány) → lebegés → célzás → újra megközelítés, céltávolság = távolság − wespe_delta_r
  [good_r, max_r] között. wespe_min_r-nél közelebb vagy találatkor (hit_reaction %) 0x200 hátrálás (sebesség×−2, orral a játékos
  felé) távolság + delta_r-ig. Lövés a 0x100 és 0x200 állapotban (különben shoot_random). Sebességszorzók: 0x7a6c4..0x7a6d0 = 1, 3, −2, 1.
* OBJECT.TYP területek (ACTIVATIONAREA +0x30, SHOOTACTIVATIONAREA +0x34, PATHACTIVATIONAREA +0x38) ×1600 nyers egységként
  tárolódnak (0x4fca0). A hiányzó kulcs (−1) helyére a betöltés végén (0x50e1d) a viselkedés alapértéke kerül a 0x17CF50-es
  névtábla rekordjának +0x40 / +0x44 / +0x48 mezőjéből (nyers egység; 0 = sosem teljesül). Néhány (aktiválás / lövés / útvonal):
  WESPE 500000/300000/800000, MOSQUITO 600000/400000/800000, BLITZ 450000/350000/800000, PANTHER és BUGGY 400000/300000/800000,
  SPIDER(360) 450000/350000/800000, ESEL(_AS) 500000/0/800000, BARRACUDA 450000/300000/800000, G_TURM, R_TURM, AMBUSH,
  TUNNELPATH, MOVINGWALL 445000/345000/800000, FLOH 300000/300000/2000000; BUILDING_ENEMY, BLOCK_ENEMY, MARS, ADLER, PLUTO 0.
  A teljes tábla az enemies.cpp `areaDefaults` függvényében. A területpróbák tengelyenkénti dobozok (|dx|, |dy| < r).
* Földi járművek (BLITZ 0x7f99c, PANTHER 0x818bc, BUGGY 0x82950), közös rész:
  - Útvonal (0x20f3c8, 0x1e bájtos rekord: pos +0/+4/+8, TIME +0x12, SPEED +0x16, FLAG +0x1a): indul, ha a játékos az első
    pont PATHACTIVATIONAREA dobozában van; addig a jármű áll. FLAG 1 = fél sebesség, 0x10 = SPEED érvényes (csak ekkor!),
    2 = dupla, 4 = nem lő, 8 = a végén elölről, 0x20 = ha a játékos az ACTIVATIONAREA-ban van és TIME=0, harcol. A pont elérve
    2×sugáron belül; TIME>0 esetén ennyi tickig áll. Útvonalon dupla fordulási sebesség, a sebesség azonnali.
  - Útvonal vége után (FLAG 8 nélkül) a támadó logika fut: ébred, ha a játékos az ACTIVATIONAREA-ban van vagy riasztott
    (0x7c > 0), különben áll (0x77 & 0x20).
  - Találat (0x7a860): 350 tick riasztás (0x7a6c0), az első találat újraindítja az állapotgépet; a többi tétlen egység, amelynek
    other_activation_r dobozában van a megtalált egység, szintén riaszt.
  - Kormányzás (0x7f8b0 / 0x7f6b4 tapogatók): előre (0°, 7×4096), ha akadály: ±280 egység (9 ill. 11×4096), oldalt ±500
    (4×4096). Szabad úton 0x7d448 fordul a célra (clamp(diff, ±16r)·r/512, r = clamp(rotatespeed·tick, 2, 480)); oldalt
    akadály → elfordul tőle, előre akadály → fél sebesség, a szabad oldal felé fordul (fordulás rotatespeed·tick/div, div 32-ről
    ugyanazon esetben felére csökken). Ütközéskor (0x7afb8) a mozgás visszavonva, következő képkockán véletlen irányba fordul.
  - Lépésenként (0x8077e): tárgyütközés (0x7afb8), GROUND-talaj és meredekség (0x7ac34, 15000), küldetésterület (0x7ab7c),
    majd víz (0x7abb4).
    - A víz a WATER lista (0x21c56c): valódi poligonérintés, az e108a 2-es eredménye (az 1-es csak befoglaló doboz).
    - Ha a típusnak van WATER_TYP-modellje ([AI+0x9c] ≠ −1), átvált rá, és mehet tovább (a mederben). Ha nincs, a lépés
      ütközésnek számít.
    - Az L1-en majdnem minden BLITZ/PANTHER/BUGGY-típusnak van vízi modellje (WATER_BLITZ, WATER_PANTHER, WATER_BUGGY),
      ezek átkelnek a folyón. Az L5/L6 WATER_BLITZ2-jének nincs típusa, ezek megállnak a víznél.
    - A port: a talaj csak GROUND (a vízfelszín nem). A vízi modellt a sablonobjektumból veszi, ha a modellek közt nincs
      ilyen osztályú.
  - Sebesség: a kívánt sebesség felé tengelyenként accelerate (gyorsítás) ill. brake (lassítás) · tick/60 lépéssel (0x7bb0c).
* BLITZ: 8 megközelítés tank_good_r-ig → 2 áll tank_shoot_t tickig → 0x10 megfordul és elhajt 1000 tickig vagy
  good_r + tank_escape_ofset távolságig → 8. Találatkor hit_reaction %-kal 0x10 (távolság + escape_ofset). Lövés: útvonalon,
  riasztva, álló helyzetben, egyébként shoot_random.
* PANTHER: 8 megközelítés panther_good_r-ig → 2 áll és lő; panther_max_r-en túl újra 8, panther_min_r-en belül 0x10 tolat
  (orral a játékos felé) good_r-ig. Ha a löveg nem éri el a célt (minalpha/maxalpha, 0x7c4d0 0x1000 bit), 200 tickig
  véletlenszerűen előre (0x80) vagy hátra (0x100) mozog. Mindig lő.
* BUGGY: 8 megközelítés buggy_good_r-ig → 2 áll buggy_shoot_t → 0x20 tolatva fordul (1400 egység, rotatespeed·tick/képkocka)
  → 0x10 elhajt (céltáv += buggy_escape_ofset, max 1000 tick) → 8. Találatkor (hit_reaction %) 0x40 cikázó menekülés
  buggy_escape_t tickig (véletlen irány ±1000) → 0x80 negyed sebességgel a játékos felé 150 tick → 2. Csak rakétát lő,
  buggy_rocket_t tickenként.
* ENEMY.DEF változatok (pl. BLITZ_ENEMY.invade) a hiányzó kulcsokat az alapblokkból öröklik.
* MOSQUITO (0x7ec44, sikló, mindig előre repül speed sebességgel, csak a célszögek változnak): előbb végigrepüli az
  útvonalát (2 pontnál rövidebbnél az elsőt kihagyja), az utolsó pont az „otthona”. Állapotok: 2 köröz (gl_min_r-nél
  messzebb az otthontól visszafordul) → ha a játékos az ACTIVATIONAREA-ban van: 4 vár rand(gl_max_wait) tickig → 0x10
  támadó rárepülés (csak ekkor lő) gl_end_attack_r-ig (2D) → 0x20 felhúzás (pitch 150) és fordulás gl_go_higher_t tickig →
  0x40 haza (találatkor 100 tick cikázás) gl_min_r / 40 egységig → 2. Ha a játékos gl_attack_direkt-en belül van az
  otthonhoz (2D), 0x80: egyenesen nekirepül, ütközéskor felrobban, 1500 sebzés. Billenés: cél = gl_neigung_faktor ·
  maradék yaw-hiba / tick; yaw, roll, pitch 0x7d4d8 simítással rotatespeed-del; sebesség accelerate/brake.
* DEATHSTORM / BIENENSTOCK (0x8093c): repülő BLITZ. Útvonal 3D dobozokkal (z fél méret, pont 1,5 sugáron belül).
  8 megközelítés 3D-ben tank_good_r-ig; tank_escape_ofset > 0 esetén 0x10 elfordul és elrepül (1000 tick vagy
  távolság + ofset), véletlen emelkedéssel/süllyedéssel (±16/32 meredekség), különben lebeg. Pitch ±400 egység.
  Tapogatók, gyorsulás mint a földi egységeknél; ébren mindig lő.
* Robbanási lánc (0x717d0, 0x71f70, 0x7281c): minden robbanás a sugarán (a TYP / ENEMY.DEF `explosionrange` n × 1600 egység; FLOH 12)
  belüli objektumoknak 20 tickkel később (R − távolság) × 0,04 erősségű sebzést ad (a 0x7281c a típus sebzési tényezőjével szorozza,
  0x1ecefc, a 0x17cf80 viselkedéstáblából). Már várakozó áldozatot kihagy. Így megy fel a L2 eleji öt akna láncban. A port a tényezőt
  nem ismeri: `kBlastGain` = 3, az eredeti pályakezdésen hangolva (egy akna felrobbantása mind az ötöt viszi).
* MOVINGWALL.fan (L2, a ventilátor): get_damage 5000, felrobbantható; a forgó lapátok ütközőhálója a portban befagyott, ezért a lövéseket
  gömbbel is vizsgáljuk (`Target::sphereHit`), különben a lapátok közt átmennek.
* FLOH / BANDIT (0x78f00, akna): csak a játékos ACTIVATIONAREA dobozában (z fél) aktív. FLOH áll, BANDIT 100
  egység/tick sebességgel sodródik a játékos felé, 20 tickenként újracélozva (pitch = magasságkülönbség/50, ±256).
  A játékost érintve (sugár·7/8) felrobban. KILLER (0x85b0c): ha a játékos belép az első útvonalpont (vagy saját
  helye) körüli ACTIVATIONAREA dobozba, végleg felébred és speed sebességgel (accelerate/brake) a játékosra tart;
  érintésre (játékossugár + mine_coll_ofset) cause_damage sebzés, bármi másnak ütközve is megsemmisül.
* KOLIBRI_ENEMY: a diszpécserben nincs ága, nem csinál semmit.
* AMBUSH (0x839c8, rejtőzködő): az útvonala első pontján vár (2); ha a játékos az ACTIVATIONAREA-ban van (vagy riasztás) és
  letelt a várakozás, kimegy az útvonal végéig (8, speed), ott hi_shoot_t tickig áll és lő (0x10, találat hi_reaction_t-re
  rövidíti), majd tolatva visszamegy (strict_path: előbb hátat fordít, 0x40), és hi_wait_t-ig újra vár. go_on_ground 0:
  repül (függőleges sebesség max 200). Lövés: 0x10-ben, riasztva ki-/bemenet közben (ha hi_no_wait_shoot 0), egyébként
  shoot_random.
* TUNNELPATH (0x84b4c): az útvonal pontjaiból gráf (szomszédok az útvonal mentén, 7 egységen belüli pontok összevonva,
  0x88a88). Ébresztés: PATHACTIVATIONAREA doboz vagy riasztás. 4: következő szabad csomópont – tu_free_go %-kal véletlen,
  különben a játékoshoz közelebbi (de tu_min_radius-on kívüli), ha a játékos már közelebb van, a tőle elvezető (cos < 0,4;
  tu_escape_back: tolatva). 2: odamegy (tu_turn_before_go-nál nagyobb irányhibánál helyben fordul; strict_path: pontos
  egyenes). 8: tu_shoot_t tickig áll, a játékos felé fordul (tu_turn_to_enemy). Mindig lő.
* MARS (0x85e44): útvonalát egyenesen repüli (pont 3 sugáron belül), utána lebeg (8, csak ekkor lő). panther_min_r-en belül
  vagy találatkor 2: véletlen irányú kitörés (függőleges ±speed/8) 50 (találat: 100) tickig; panther_max_r-en túl 0x10:
  rárontás a játékosra 50 tickig. Magassága a játékos alatt 10 és felett 50 egység között marad.
* SPIDER sebesség (2026-12-04): a pillanatnyi sebesség ([+0xa0], 0x77f39) képkockánként a DEF `speed` felé
  közelít: += (cél − akt.) · 24 · tick / 512 (a port ugyanígy). Ha a pók állapota ([+0x60]) 2, a lépéshez a
  sebesség felét használja (0x77f8a), a tárolt sebesség marad. A 2-es állapotot a sebzés (0x7281c) állítja be
  2000 alatti energiánál (4000 alatt 1). A L2/L3 SPIDER360 DEF-értékei: speed 150, rotatespeed 6,
  spider_frame_speed 500 (a lábciklus 60 képkocka-egység: 500/512 tick-enként, kb. 1 mp).
* SPIDER / SPIDER360 (0x8c4ab / 0x8c710 → 0x77534, argumentumok: DEF speed, rotatespeed, egy harmadik DEF-érték (a
  lábak képkocka-sebessége, [0x94] += érték·tick/0x500, 60-nál körbefordul), ciklus 100, ACTIVATIONAREA, jelzők 0xb / 0xc).
  A döntések azonosak a 0x7635c járműrutinéval (útvonal, hazatérés, menekülés ≤ 2000 HP-nál, hátrálás közelről, célpont a
  játékos pontosan); a 8-as jelző itt a „találatkor döntés + ±1000..3000 elfordulás rand%193+64 tickig” (a 0x7635c-ben ez
  a 2-es), a 0x40-es: találatkor ±(500..1500) elfordulás rand%51+200 tickig. Ezen felül: a pók bármely felületen jár,
  a lábak animációját a 2-es / 4-es jelző kapcsolja be (0x78898 → 0x7623c, lásd lent). A lövés a visszatérés után 0x7c4d0
  (ENEMY_SHOOT_SMALL sablon), ha a rutin nem jelez „nem lő” pontot, és [0x84] ≠ 1.
  Mozgás (0x77f39-től), az objektum szögei: [+0x1c] → a0, a1, a2 szavak (a2 az irány):
  - **Járás** ([0x7c] = 0):
    - A régi helyzetet és a célszögeket elmenti.
    - a0 és a1 tickenként 20-as lépéssel közelít a célhoz, a2 a DEF rotatespeed szerint (0x73a10).
    - A test a saját irányában (0xe2b16 mátrix · (0, sebesség·tick, 0)) lép előre.
    - Ezután az összes felületet lekéri, amely a sugár felén belül van (0xe0ff0 / 0xe108a), és síkokká alakítja (0xe1948:
      16384-re normált normál, d).
    - Ha nincs felület, 175/tick-kel esik; ha 20 sugárnál többet esett az utolsó talaj ([0xb0]) alá, 0x7281c megsemmisíti.
    - Az 1-es jelzővel (SPIDER) lefelé néző síkot érintve (normál z < −32) visszaáll a régi helyzetre és célszögekre,
      majd ugrásba vált: [0x7c] = 1, sebesség = −100 · normál. Ez a mennyezet felé mutat, de a gravitáció erősebb, így
      lassan indul az esés.
    - Egyébként a legközelebbi sík tartja (0x7132c): a középpont síkra vetítve + normál · (400 + a modell +0x22
      magassága).
    - A sík normáljából lesznek az új célszögek: a1 = −(atan(n) − 0x400), a0 ugyanígy a1-gyel elforgatott normálból.
      A test „fel” iránya tehát a normál.
    - Csak a GROUND / GROUND_LAVA objektumokon jár (lista 0x21c568, 0x1d6218-as tömb); ezek síkjai számítanak a
      fenti lépésekben, minden más objektum akadály.
    - Végül (ugrás közben is) a sugár felén belüli más objektumok visszaállítják a régi helyzetet és célszögeket,
      a célirány a régi + 12·tick (tárgyak, 0x21c57c) vagy − 12·tick (BUILDING_FRIENDLY 0x21c5a4, egységek
      0x21c578), és 200 tickig nincs döntés. A fákon (0x21c580) átmegy.
  - **Ugrás** ([0x7c] = 1):
    - a0 0x800, a1 0 felé fordul tickenként 16-tal; a test háttal esik.
    - A helyzet a sebesség·tick értékkel nő, z −= 175·tick, a sebesség képkockánként ·62/64.
    - Egy 10000/16384-nél nagyobb normál-z-jű síkon landol ([0x7c] = 0).
    - Meredekebb síkról a járássebesség kétszeresével pattan le a normál irányában.
  - **Lábak** (0x78898): a képkocka ([0x94]) a DEF `spider_frame_speed` (ENEM_PAR 7, minden DEF-ben 500) szerint
    lép: felületen `érték·tick/512` (0x7857c), eséskor és a mennyezetről leváláskor `/0x500`; 60 fölött −60.
    Ugrás közben áll. Minden frissítéskor a 0x7623c kulcskocka-táblákból kapják a szögeiket a VARIABLE_OFFSET 6, 12,
    18, 24 (… 30, 36) részek (FussB2, FussA1, FussA2, FussB1, FussB3, FussA3). A 2-es jelző (SPIDER) 4 táblát
    használ (0x70f00, 0x70f3c, 0x70f78, 0x70fb4), a 4-es (SPIDER360) 6-ot (0x70ff0 … 0x7111c, az első négy
    ugyanaz). Rekord: 10 bájt `{int képkocka; short alpha, beta, gamma}`, a 0, 5, 30, 35, 60 kockákon, −1 zárja.
    Két rekord között lineáris, a rövidebb úton (0x73b74), `& 0xfff`. Az értékek ±170 / ±284 (a 360-as hátsó
    párjánál a beta 113), tehát a láb emelése 15°, lendítése 25°.
  - Szögek (0x784ef..0x78588): a sík normáljából a1 = −(atan2(n.z, n.x) − 0x400), majd a normált −a1-gyel
    visszaforgatva a0 ugyanígy az (y, z) részből (0xe315f = atan2(eax, ebx), 4096 egység). A közelítés szögenként a
    0x73a10 (eltérés a rövidebb úton · clamp(sebesség·tick, 2, 480)/512), járáskor 20, ugráskor 16 a sebesség. A test
    mátrixa a lerakott objektumoké (a port `worldObjectRotation`-je: Rx(−a0)·Ry(a1)·Rz(−a2)), ebben a1 = asin(n.x),
    a0 = atan2(n.y, n.z); a kezdőszögek a lerakási szögek. A port 2026-11-16 óta így számol (`tiltTowards`), a
    járművek dőlése is (16-os sebesség). A járművek célszögei (0x77015..0x77064) egyszerűbbek: a0 = atan2(n.y, n.z),
    a1 = atan2(n.x, n.z), egymástól függetlenül.
  - A talaj- és tárgylekérdezések (0xe108a → 0xe122c) nem nézik, melyik terület látható: a GROUND lista minden
    tájkészlet talaját tartalmazza, a modellmutatók (0x187b6c) a betöltéskor rögzülnek. A pókok és járművek tehát a
    nem látható területeken is járnak. A port tájváltáskor a rejtett készleteket `setScapeHidden`-nel jelöli: a játékos
    számára nem szilárdak, az ellenségek frissítése és mérése (`includeHiddenScape`) viszont látja őket. Korábban az
    L3 kráterfalán álló pókok átestek a talajon, ha a játékos máshol volt.
  - A régi leírás a port korábbi változatáról: a normált simította a szögek helyett; a test forgatása = a +z-t a normálba vivő
    legrövidebb forgatás · Rz(irány). A felület feletti magasságot a lerakott helyzetből méri (sugár mentén lefelé, ha
    nincs találat, 0,4).
  - Mozgó egységek (0x21c578): a port ütközővilágából a mozgó egységek ki vannak véve, ezért külön gömbpróba dönt
    (`movingUnitNear`: fél sugár + a másik fél sugara). Ilyenkor −12·tick, 200 tick, ahogy a járműveknél is. Az álló
    ellenséges egységek háromszögei szintén „egység”-nek számítanak (−12). A játékossal nincs ütközés: a játékos nincs
    a 0x21c578 listában.
* Objektumlisták a betöltőben (0x60769, a viselkedésindex szerint): 0x38 GROUND / 0x39 GROUND_LAVA → 0x21c568,
  0x3a TREE → 0x21c584, 0x3b WATER → 0x21c56c, 0x44 BUILDING_FRIENDLY → 0x21c5a4, 0x9e / 0x9f → 0x21c570,
  0xa0 / 0xa1 → 0x21c588, ellenfelek (0x53..0x7d) és extrák (0x80..0x99) → 0x21c5a8; a lista hossza a címen, az
  elemek 32 bájtosak.
* Az elosztó ugrótáblája: 0x880c8 + 4·(viselkedésindex − 0x53), 0x53..0x7c (0x891f9). A viselkedésindexek a 0x17CF50-es
  névtáblában 0x56 bájtos rekordokban vannak (0x57 PLUTO, 0x68 ESEL, 0x69 ESEL_AS, 0x6d SPIDER, 0x6e SPIDER360, 0x72 BARRACUDA).
* A modellek eleje a helyi −y tengely felé néz. A járműrutin M·(0, −sebesség, 0) irányban lép (0x76e3d), a pók
  ugyanígy (0x782d5). A port mesterséges intelligenciája olyan irányszöggel dolgozik, amely mellett a haladás
  iránya (−sin, cos). A mozgó egységek ezért π-vel elforgatva rajzolódnak, és homeYaw + π irányból indulnak
  (`faceFlip`). Kivételek, mert a lerakott helyzetükhöz képest forognak: TERROR, PLUTO, MOVINGWALL/BLOCK és az álló
  tornyok. A tornyok célzása a kirajzolt szöghöz képest számolódik. Ellenőrzés: `XA_WATCH` + `XA_WATCHSIDE`
  oldalnézet. Előtte minden mozgó ellenség háttal haladt.
* ESEL / ESEL_AS / BARRACUDA (0x8a768, 0x8a8b2, 0x8b997): mindhárom a közös 0x7635c járműrutint hívja rögzített
  argumentumokkal; az ENEMY.DEF speed/rotatespeed értékét nem használják.
  | | sebesség | fordulás | döntési ciklus | jelzők |
  |---|---|---|---|---|
  | ESEL | 175 | 6 | −1 (nincs) | 0 |
  | ESEL_AS | 175 | 6 | −1 | 4 |
  | BARRACUDA | 350 | 12 | 15 tick | 9 |
  Jelzők: 1 ringatózik a vízen (z += sin(fázis)·tick / rand(600..800), fázis += 12·tick), 2 találatkor véletlen
  elfordulás (±1000..3000 egység, rand%193+64 tick), 4 csak az útvonalán mozog, 8 nem hagyhatja el a vizet (hajó).
  - Útvonal: mint a földi járműveknél (PATHACTIVATIONAREA az első pontnál, addig áll; útvonalon a ciklus 8 tick,
    dupla fordulás; TIME, FLAG 1/2/4/8/0x10/0x20).
  - Útvonalon kívül: ha a játékos nincs az ACTIVATIONAREA dobozban és nincs riasztás, visszamegy a kiinduló helyére
    (2 sugáron belül megáll); különben a játékos a cél.
  - Ciklusonként új irány: legfeljebb 2000 HP-nál menekül (cél = 3·poz − 2·játékos, 50 tick); ha
    ((dx/32)² + (dy/32)²)/256 < 4000 (kb. 32 egység), elhátrál (cél = poz + 2·(poz − játékos)), a sebesség erre a
    képkockára (4000 − q)·2·sebesség/4000-rel nő, 5 tick. −1-es ciklusnál (ESEL) sosem választ új irányt: egyenesen
    megy tovább, csak akadálynál fordul.
  - Sebesség: a kívánt felé tickenként 24/512 aránnyal (0xa0). Az irány 0x73a10-zal fordul (fordulás·tick).
  - Akadály: tárgy (0x21c57c) → a mozgás visszavonva, célirány = jelenlegi + 12·tick, 200 tick nincs döntés;
    egység/játékos (0x21c5a4, 0x21c578) → −12·tick; túl meredek talaj (normál z < 10000) vagy vízből kilépő hajó → 250 tick.
    Fák (0x21c580) alatt a jármű átgázol (a fát kidönti). Ha nincs alatta talaj, 100/tick sebességgel zuhan, és
    20 sugárnyi esés után megsemmisül.
  - Vízben (0x21c56c lista) a nem hajó jármű a WATER_TYP modellre vált (pl. WATER_ESEL), sebessége 2/3.
    - A modellt minden képkockán visszaállítja a szárazföldire ([AI+0x98]); vízzel érintkezve [AI+0x9c] lesz, ha
      nem −1.
    - A sebesség akkor 2/3, ha az aktuális modell a vízi (0x76d7c).
    - A WATER_TYP kulcsot a TYP-betöltő 0x503c4-nél olvassa: típusnév, vagy NOTHING, ha nincs.
  - Talaj (0x76ee6): csak a GROUND / GROUND_LAVA lista (0x21c568) síkjai számítanak, a legmagasabb tartja
    (vetület + modellmagasság + 400). Ennek normálja a dőlés célja: a0 és a1 tickenként 16-tal fordul (0x73a10).
    Ha a normál z < 10000/16384, a lépést visszavonja (túl meredek). A listát tájkép-szakaszonként tölti újra
    (0x5b493 / 0x5e2ad), ezért a még be nem töltött szakaszon nincs alatta talaj.
  - A port a járművet úgy forgatja, mint a pókot: a +z-t a talajnormálba vivő forgatás · Rz(irány). Az áttetsző
    vizet csak a vízfelismeréshez tartja meg, szilárdnak nem számít.
  - A modellcsere működik: az L1 konvojának (481–483) útvonala többször átmegy a folyón (RIVER_COLI). Az L5-ön nincs
    WATER objektum.
  - Akadály a portban (0x771a0): a sugár felén belüli háromszögek az új helyzetben.
    - GROUND / WATER: nem akadály.
    - TREE: ha él, megsemmisül (az életereje 0 lesz, 0x7732e), és a jármű megy tovább.
    - BUILDING_FRIENDLY vagy egység: −12, minden más: +12. Mindkettő a régi célirányhoz adódik, 200 tick döntés nélkül.
    - A hajó csak akkor lép, ha alatta WATER van (0x77104), különben +12, 250 tick.
  - ESEL és ESEL_AS nem lő. BARRACUDA (0x8ba03): ha a játékos a SHOOTACTIVATIONAREA dobozában van (|dz| < fele;
    a nehézségi maximum 0x253620 korlátozza, láthatatlanság alatt 1), tickenként számláló fut: 5-nél az 1., 15-nél
    a 2. indítóból SMALL_ROCKET_ENEMY rakéta, 1000 után nullázódik. SHOOTACTIVATIONAREA nélkül az alapérték (300000) él.
  - A portban mindez megvan (`vehicleAI`): GROUND talaj, dőlés, meredekség, zuhanás, vízi modell és 2/3-os
    sebesség, fák kidöntése, a hajók WATER-felismerése. A fák kidöntése és az akadályok játékban nincsenek ellenőrizve.
* ACTIVATION_WHEN_DESTROYED <TYP> = 7-es esemény (0x4ffce). 0x59d1c: amíg a megnevezett TYP-ből van objektum (0x57704: élő,
  vagy APPEAR_WHEN_DESTROYED-re várakozó a 0x1a5da8 / 0x1a5168 listákban), az objektumon [0x84] = 1 („szunnyad”: a
  0x7c514 nem lő). Mivel a [0x84] az útvonalpont-várakozás időzítője is, a szunnyadó egység áll (pl. L3 BIG-GATE a
  GENERATOR-GATE, HEBEBUEHNE a GENERATOR-BUEHN, L4 AMBUSH/KILLER csapdák a TOR kapuk, mennyezetek a generátorok
  pusztulásáig). A 0x89077-es [0x84] == 1 próba csak egy különleges DEF-paraméterű üzemmódé (0x85620), nem a szunnyadásé.
  A portban: `Enemy::dormant` – a mesterséges intelligencia és a lövés szünetel, amíg `typePresent` (main.cpp, ugyanaz a
  „még a listákban van” logika, mint az IF DESTROYED-é) igaz; a PLUTO fordítva használja (lásd lent).
  A tájváltó kapuknál (SWITCH_TO_*, `ACTIVATION_WHEN_DESTROYED`) a váltás a pusztulás eseménye: a port csak akkor váltja
  át a tájat, ha a TYP az adott küldetésben előbb élt (a kapu „fegyverzett”), különben a L2 MISS_01 t-gener-04-2 típusa,
  amelyből a betöltött készletekben nincs objektum, azonnal „elpusztultnak” számítana, és a SWITCH_TO_RED feketére váltana.
* PLUTO (0x8947b, LEVEL06 BIG_END_SHIP, az anyahajó, ACTIVATION_WHEN_DESTROYED FUEHLER): épp a szunnyadó állapotban
  aktív, azaz amíg a FUEHLER csápok léteznek (a megjelenésük előtt is). Ekkor 0x877d8, majd [0x84] = 0:
  - forog: gamma += tick/2 (egy fordulat 8192 tick);
  - az ENDSHIP.PTH első két pontjának magassága között ingázik (a pontok xy-ja azonos): a függőleges sebesség ±100/tick
    felé 50-es gyorsítással (0x7bb0c), 1000 egységen belül a másik pont a cél;
  - villám: tickenként egy véletlen sugár a játékostól (tengelyenként ±0x40000) – ha a hajótestet éri, onnan 32 tickes
    csapás indul ([0xfc], [0x108]); a forráspont képkockánként ±2048-cal remeg. 128000 egységen belül a játékos
    tickenként a FLASH1 cause_damage-ét kapja (L6: 3), a sugár mentén 12800-anként FLASH1 sprite.
  Megsemmisülve (élete 9 000 000, az eND_GEN_BIG generátorok EXPLODE_WHEN_DESTROYED eseménye öli meg):
  - 0x27100 fölött: t = 450-ről csökken, tickenként (rand%450 > t) eséllyel robbanás a hajó körül (xy ±0x46023, z ±0x1400a,
    méret 50000 − 100·t), a hajó helyzete képkockánként ±0x400-zal remeg; t < 0 után zuhan (cél −10000 egység/képkocka,
    gyorsítás 300) 0x27100-ig;
  - lent t nő: 1024 fölött négy FLASH2 oszlop emelkedik (1250/tick) a hajó körül 0x5dc0·16384/1024 távolságban
    (yaw + k·90°), a robbanások mérete 50000 + 100·t, 30 tickenként FINALFACE sprite (32 db); 2048-nál eltűnik (0x7295c).
  - A FLASH2 viselkedésű típus az L6-on az ESCAPEPOD: a négy „oszlop” négy felszálló mentőkabin, 0-s szögekkel, a
    0x21c594 effektlistában (sablon 0x1eb2e8). A FINALFACE a hajó középpontjában jelenik meg (sablon 0x1eb328): az
    i. darab (0..31) akkor látszik, ha 30·(i+1) < t. Szögei: (0x33b·(i+1)) mod 1300 − 400, (0xa43·(i+1)) mod 4096,
    (0xe2b·(i+1)) mod 4096, mindegyikhez képkockánként + rand%20 (0x89a96). A modellt a NOSCAPE készlet sablonobjektuma
    adja. Az effektlista minden képkockán újraépül, a FLASH2-nek nincs DEF-sebzése.
* CONNECT_TO_FLYING <TYP> (0x506f2: típus +0x66, jelző +0x64 |= 8): betöltéskor (0x58cc4, 0x621e9) a gyerek az első
  ilyen TYP-ű objektumhoz kötődik, eltárolja a helyzetkülönbséget (+0xc8..0xd0) és a szülő, ill. saját szögeit
  (+0xd4.., +0xda..). 0x70b12 minden képkockában: gyerek helye = szülő helye + a szülő szögváltozásával forgatott eltolás,
  gyerek szögei = saját kezdőszögek + szögváltozás.
* IF DESTROYED TYP ADV (L2 és L4 MISS_11, a záró repülések): a betöltő a játékos típusait (ADV_HELI, ADV_TANK,
  ADV_COCKPIT_*, NET_*, CAMERA; 0x608b4) nem teszi a 0x21c57c / 0x21c578 listákba. A darabszám ezért 0, és a cél
  az eligazítás végén azonnal teljesül, akár visszatér az eligazítás a cockpitba (L2 MISSION2), akár nem.
* Az IF DESTROYED (célrekord-jelző 0x20, kiértékelés 0x38bf0) az objektumlistákban még meglévő objektumokat számolja;
  egy egység a halálidőzítője végén kerül ki belőlük (0x7295c). Ezért az anyahajós küldetés (L6 MISS_98) csak a teljes
  robbanássor után teljesül.
* A portban (enemies.cpp `plutoAI`, `applyRigid`): a FUEHLER-figyelés a hajó saját ellenségkészletére szűkül (az L6-ban
  készletenként egy anyahajó van), a gyerek is a saját készlete anyahajójához kötődik. Az ütközési háromszögek a hajóval
  együtt forognak (`CollisionWorld::transformOwner`). A FLASH2 (mentőkabinok) és a FINALFACE darabok modellként rajzolódnak (`EnemySystem::extras`).
* Találat (0x7281c): a 0x76 bájt 2-es és 4-es bitje beáll, [0x44] = a játékos távolsága × 1,5. Amíg a 2-es bit áll,
  az egység úgy viselkedik, mintha a játékos az aktiválási területen belül lenne (útvonal indul, pók/akna ébren); a bit
  törlődik, ha a játékos ennél messzebb kerül.
* TERROR_GOD (diszpécser 0x5f ág): számláló 0..terror_not_trans_t, majd −terror_trans_t-re ugrik; negatív szakaszban a
  másik (álcázott) modell látszik – itt villogással jelezve, sebezhetetlen. A látható szakasz két végén véletlenszerűen
  villog. Fegyver csak 0 < t < not_trans_t − 100 között. Lebeg: 200 tickig süllyed (−100), majd emelkedik a kezdő
  magasság fölé. Rakéták: terror_rocket_t − 70, rocket_t és rocket_t + 70 ticknél (SHOOTACTIVATIONAREA dobozban).
  - Karok (kód: 0x8db9b, ENR004 részei): lövési szakaszban a 0x7c4d0 a 4-es szögcsoport alfáját (12. szögszó, 1. rész = fegyveres
    kar) a játékosra emeli (minalpha..maxalpha, turm_rotate_speed); egyébként 0x73a10-zel −0x400 felé tér vissza
    (10·tick lépés, 0x8dd88). |rakétaszámláló − rocket_t| < 100 alatt a 16. szögszó (4. rész, rakétavető, béta)
    (100 − |eltérés|)·tickkel forog (0x8e030).
  - Halál: energia 0 → [+8] = 15 (0x7289a). 15-nél robbanás (0x717d0, sugár·224 %), utána tickenként csökken, 0-nál a 0x7295c
    (1-es jelző) eltávolítja, és a 0x725a0 a DESTROYED_TYP-et (TERROR_GOD_ZERS) a törmeléklistába teszi: sebesség
    rand(0x1400..0x1e00) az objektum Y tengelye mentén (0x664ac mátrixának 1. oszlopa; a 0x7a1bc frissítés y-t kivonja, így
    hátrafelé, a játékostól el), béta-pörgés rand(±1750..2250), jelzők 0xb5: gravitáció 0x80/tick, pörgés-csillapítás 1022/1024.
    Tickenként pozíció += v/64, szög += pörgés/64. Tájba ütközéskor robbanás (sugár·150 %) és eltűnik (0x7a111).
  - A port a szintvégi képernyő alatt a robbanásokat és a roncsot tovább futtatja (a videóban a „MISSION SUCCESSFUL” alatt is zuhan).
* IMPERATOR (diszpécser 100-as ág): amíg a játékos a SHOOTACTIVATIONAREA-ban van, számláló fut; imper_smoke_t..imper_beam_t
  füst a csőnél, imper_beam_t..imper_beam_end_t sugár (IMPERATOR_BEAM) a cső irányában, imper_end_t után újraindul.
  A rendes fegyver csak imper_beam_t előtt lő.
  - Füst (0x8d4d7): 8 tickenként egy 0x717d0-robbanás (25000, 25000, jelzők 0x10020) a csőnél.
  - Sugár (0x8d505): képkockánként egy IMPERATOR_BEAM objektum kerül a 0x21c594-es effektlistába (sablon 0x1eaf08) a
    cső helyére és szögével. Csak akkor, ha a csőtől a játékosig nincs útban baráti épület (0x21c5a4), egység
    (0x21c578) vagy talaj (0x21c568), ezt 0x7a714 ellenőrzi.
  - Sebzés (0x8ea6f): képkockánként egyszer a játékos gömbjét az effektlistával ütközteti (0xe119e). Találatkor
    0x56e28 a találat típusának `cause_damage` DEF-értékét (0x1ece74 + 33·4) vonja le, és megszólal a 0x17-es hang
    (0x571cc). A hangazonosító a 0x180608-as, 32 bájtos névtábla indexe: 0x17 = BMBLITZ.WAV. Ha az azonosító már
    szól egy slotban, csak a helye frissül, így érintés közben folyamatosan szól.
  - IMPERATOR_BEAM DEF-blokk egyik DEF-fájlban sincs. A TYP-rekord DEF-mezőit sem a TYP-, sem a DEF-betöltő nem
    nullázza (csak a meglévő kulcsokat írja, 0x4d6e6), így friss indításkor 0: a sugár nem sebez. A port ezt követi
    (DEF-érték, ha nincs, 0).
  - Az ENEM_PAR.DEF a DEF-kulcsok indexlistája (cause_damage 33). A get_damage (34) 1000000/érték alakban tárolódik.
* ADLER (0x74): álló, kétcsövű torony (adler_line választja a csőelrendezést), mindig lő.
* MOVINGWALL / BLOCK_ENEMY (0x85854): ha a játékos a PATHACTIVATIONAREA dobozba ér (legalább 2 pontos útvonal),
  speed egység/tick sebességgel pontról pontra halad; a végén FLAG 8 esetén visszafordul (ingázik), különben megáll.
  Liftek, kapuk, vonatok, zúzó mennyezetek; az ütközési háromszögek vele mozognak. Az ellenséges halmazokon kívüli
  mozgó elemek mindig aktívak.
* Érintési sebzés: STATIC_SHIELD, SHIELD_ENEMY, MOVINGWALL, BLOCK_ENEMY – ENEMY.DEF cause_damage a játékosnak
  (a port: másodpercenként legfeljebb 30-szor, a 2026-12-04-es döntés szerint; a `main.cpp` `touchCool`).
  - Eredeti (2026-12-04): a játékos mozgatórutinja (helikopter 0x62d3c, tank 0x64710; a főciklus 0x36446 / 0x3646a
    képkockánként egyszer hívja) a 0x53–0x58 viselkedésű objektumokkal ütköztet (0xe1215). Érintéskor a típus teljes
    `cause_damage` értékét levonja a pajzsból (0x56e28: 0x253960 −= érték, várakozás és tickszorzó nélkül;
    pl. 0x63b0f, 0x642aa, 0x64f3f, 0x65192, 0x6618d). Az ütem tehát képkockánként egyszer, a képfrissítéstől függ.
  - Képkockánkénti tick (0x253660, 0x2ffdc): az utolsó legfeljebb 4 képkocka idejének átlaga, felső korlát 15,
    szorozva a játéksebességgel (0x21c228). Képkocka-korlát nincs.
  - A SHIELD_ENEMY viselkedése (0x8e5ef, ugrótábla 0x880c8 + 1·4) maga nem sebez, csak a mozgását jelzi (+0xec bit 8).
* FLICKER_WHEN_DESTROYED <TYP> (OBJECT.TYP): az energiafal (pl. SHIELD, IMP_SHIELD) lekapcsol, ha a megnevezett típus
  (GENERATOR, t-gener-56-1 …) összes példánya megsemmisült.
* TOR / STATIC_SECRETDOOR(_0): rombolható ajtók/falak (get_damage), külön mozgásuk nincs.
* Pálya vége ([LOADNEXTMISSION] FINALMISSION / GOTOMENU, 0x354b4): a játék megáll, középen doboz nyílik, benne
  INGAME.CHR 9 (NEXT OPERATION AREA REACHED), 80 (TIME: perc:mp az összesített játékidőből), 81 (SCORE, 0x253ae0) és
  7 (PRESS F12 FOR NEXT MISSION); billentyűre a következő műveleti terület (GOTOMENU: menü). A pontszám és a játékidő
  pályáról pályára öröklődik.
* Pontozás: megsemmisítéskor ENEMY.DEF score × nehézségi szorzó (0x21bdbc: nehézség 0/1 → 100 %, 2 → 150 %, 3 → 200 %).
  Időbónusz (0x3da64): küldetés teljesítésekor a hátralévő küldetésidő (0x253aa0) 60-szoros sebességgel visszaszámol
  („BONUS: mm:ss”, INGAME.CHR 82), másodpercenként 100 pont × szorzó.
* Extrák (0x79390): MAGMA (MAGMATRIEB) = magma-hajtómű: üzemanyag 10000, aktív állapotban tickenként −15 (~11 s); a
  helikopter előre tolása tickenként +90-nel nő a hajtási sebességig (heli 3780, tank 1800 nyers egység/tick), kikapcsolva
  −180/tick. MAGMA_ACTIVATE (SPEED_UP párnák): ha a hajtómű nem jár, MAGMA_SPEED_AND_TIME sebesség/idő szerint (idő × 15
  üzemanyag) bekapcsolja; a párna nem fogy el. HUD: üzemanyag/100 a (569,77) helyen. RADAR, NAVCOM, MEGASHIELD és
  INVISIBLE az eredetiben csak üzenetet ír ki, hatásuk nincs.

### Hangok, beszéd, DISTORT (RE)
- `DISTORT n` (briefing parancs, típusbit 1, végrehajtó 0x578e4): elindítja a DISTORT.WAV-ot (0x1c minta, hangerő 80), n tickig véletlen zajt rajzol a képre (a szkript addig vár), a végén leállítja a mintát (0x914d4).
- TEXTBEEP (0x18) az időbónusz számolásakor szól: minden 50 pont után (0x3dae0, hangerő 100). OPENTEXT (0x19) egy szöveg megnyitásakor, ENDTEXT (0x1b) egy szöveg végén.
- ENEMY.DEF `soundeffekt x.wav` / `SOUNDEFFEKT_ONLY_WHEN_MOVING` (0x4d219): a hangazonosító típusonként a 0x20b328 listában van. A 0x39757 ciklus minden egységre, amely tengelyenként a látótávon belül van, egy ismétlődő térbeli hangot tart fenn. A 0x571cc legfeljebb 16 hangot (slotot) kezel. A "csak mozgáskor" típusnál az egység 8-as mozgásbitje kell.
- 066.WAV: figyelmeztetés a küldetésterület elhagyásakor (3 s kint, 0x3dbcd); 008.WAV: közeledő rakéta; 077.WAV: sikeres küldetés.

### Pilóták, nehézség, mentés, toplista (RE)
- A négy pilóta indexe ([0x2539c0]) egyben a nehézségi szint (GFX.CHR 188..191: Easy, Normal, Difficult, Extreme). Ettől függ:
  - az ENEMY.DEF választása: GLOBAL\ENEMYn.DEF és LEVELxx\ENEMYn.DEF (0x5d1f4; a 0. pilótánál ENEMY.DEF). A GLOBAL fájlok eltérnek: sebzés, pontszám, not_shoot_t stb.;
  - a pontszorzó (0x2fed8);
  - a játszható műveleti területek száma: 2 / 4 / 6 / 6 (0x35908; a határon a játék a menübe tér vissza, INGAME 26 „LOADING...”);
  - pilóta > 0 esetén az extrák 1500 tick élettartamot kapnak (0x590a0, 0x735f2; nincs bekötve, a csökkentést nem találtam).
- Pilótarekord: 0x2199c8 + p·0x62. +0x10 terület, +0x18 küldetés, +0x20 pontszám, +0x08/+0x0c idő, a többi a fegyverzet.
- Mentés (0x5a44c): minden sikeres küldetésnél a következő küldetésre SAVEGAME\PpLllMmm.BIN (a 0x62 bájtos rekord) és .DAT (a halmazok jelzői és a megváltozott objektumok 0x1c bájtos rekordjai). Területváltáskor a mentés: terület+1, 1. küldetés. Induláskor pilótánként a legelőrehaladottabb .BIN töltődik be (0x9e409).
- Az új játék, ha a pilótának már van haladása, rákérdez („ARE YOU SURE?”), majd törli a mentéseit. A pilótaképernyőn a Delete „DELETE PILOT INFORMATION?” után töröl.
- CHOOSE PILOT (0x9eaa1): PLAYER.DAT 2×2 portré, alattuk PILOTFNT betűvel: nehézség, „Operation area L of N”, „Mission M”, „Points n”. A nem kijelölt portrék sötétebbek.
- HISCORE.BIN (0xa1e58): 10 × {name[16], score, diff}. Alapértékek: VIPER 500000 … BANDIT 20000. Menübe visszatéréskor a pontszám bekerül, a nevet helyben kell begépelni (13 karakter). Formátum: `%2ld. %s(pontozva) %07ld %s(nehézség)`, háttér: HIGSCOR.DAT.
- Csalókódok a főmenüben: „oh dear” = csalókódok, utána Alt+1..6 = terület; „level6 ” (hatástalan); „emertxe” = assault mode. Részletek lent.
- OpenAssault: saját szöveges mentés (PpLllMmm.SAV) az exe melletti SAVEGAME mappában; a HISCORE.BIN formátuma az eredetivel azonos. Beállítások: OPENASSAULT.CFG.

### Küldetésfolyam, nehézségi küldetésfájlok, események (RE)
- **Pilótánkénti küldetésfájlok (0x5d9b7):** a játék előbb a LEVELxx\MISSION{pilóta+1}\ mappában keresi a küldetésfájlt (és a hozzá tartozó MOT/HLM/BRD fájlt), ha nincs ott, a MISSIONS\ mappát használja.
  - A MISSION4 (Extreme) szinte minden küldetést felülír.
  - Az L2 MISS_10 az Easy pilótánál a záró jelenet („válassz nehezebb pilótát”, GOTOMENU), a MISSION2/3 változatban FINALMISSION, vagyis innen jön a következő terület.
  - L4 MISS_11 a MISSION2-ben (Normal) a játék vége.
- **Akciók (0x52a76, végrehajtás 0x39434):**
  - [LOADMISSION] (0): 077-es beszéd, „MISSION SUCCESSFUL”, mentés.
  - [LOADSUBMISSION] (1): csendes váltás, mentés.
  - [CONTINUE] (3), [CONTINUEMISSION] (4).
  - [LOADNEXTMISSION] (0x35a0c): FINALMISSION = terület vége, GOTOMENU = vissza a menübe, egyébként csendes váltás mentés nélkül.
  - [LOADMISSION] GOTOMENU azonnal a menübe visz.
- **Fejléc-kulcsszavak:**
  - [DONOTSAVEGAME]: ehhez a küldetéshez nincs mentés.
  - [NOMISSIONBORDER]: nincs küldetésterület-határ.
  - A határ a radaron (0x55120): a zárt sokszög fehér (0xffff) egypixeles pontokból, kb. 2 radarpixelenként, csak a radarkör
    belsejében (szigorúan r² alatt); a radar többi jelzése előtt rajzolódik (a pontok tömbje 0x1b8de0, 8 bájtos x,y párok, darabszám 0x21be80).
  - HUD-kapcsoló (INIT.CFG `HUD=KEY@3`, GFX.CHR 38 „HUD on/off”): a [0x1933f2] jelzőt billenti (0x31367, csak élő játékosnál; küldetéskezdéskor 1).
    Kikapcsolva a HI.RLE helyett a HI_SHD.RLE rajzolódik (pajzs-keret, célívek, célkereszt), a pajzssáv marad, a panelek tartalma
    (fegyverek, lőszer, rakéták, bombák, pontszám, idő) elmarad, a radarkeret helyett csak sötétszürke (0x2104) gyűrű jön (580,400), r=47, benne a pontok.
    A port alapértelmezett billentyűje F4 (a vezérlés-beállításban átállítható).
  - [SHOWMISSIONTEXTALWAYS] (0x253ce6).
  - [SCROLLTEXT] n (0x5293f → 0x21be70): futó szöveg a képernyő alján.
    - Küldetés indulásakor (0x35be3) a MISSION.CHR n. szövege, ha 128 karakternél rövidebb, a 0x1a28a0 pufferbe
      kerül, az indulási idő a 0x21be24-be. Ha nincs [SCROLLTEXT], az előző szöveg fut tovább. A puffert a pálya
      indításakor törli (0x2fc65).
    - Rajzolás (0x41d78), ha nincs szünet és eligazítás: kivágott sáv x = 6, y = 459, 627×17 pixelben (lores: 5, 191,
      313×8). A szöveg az x = 627 − eltelt tick helyen áll a sávban, tehát tickenként 1 pixellel fut balra.
    - Amikor az eltelt idő meghaladja a hossz·betűszélesség + 627 értéket, újraindul.
    - A betűkészlet 0x1ec3d8; a port az S_HIGH-t használja (200, 240, 210) színnel.
    - A HI.RLE alsó zöld sávján fut. Széles képernyőn a port a két alsó panelfél közti rést a sáv középső darabjával
      tölti ki.
  - [SCALESPEED] HELI|TANK FORWARD|ROTATE|SLIDE|HEIGHT %: a mozgási sebességek szorzói (0x21bda4…, alapérték 100, csak területváltáskor áll vissza). Az L1 és L6 helis küldetései 115%-os fordulást adnak.
- **DESTROYED feltétel (0x57704):** akkor teljesül, ha az aktív listákban nem maradt élő objektum az adott típusból. Ez akkor is igaz, ha az adott nehézség ellenségfájljában nincs ilyen objektum (pl. L1 MISS_04 e-PANTHER-04-4).
- **\*_WHEN_DESTROYED események:**
  - Feldolgozás (0x4f215 → 0x2173c8, 0x26 bájtos rekordok; futás 0x582f4): ha a megnevezett típusból minden objektum elpusztult, eltávolították vagy felvették, az objektum:
    - REMOVE (0): eltűnik;
    - EXPLODE (1): felrobban;
    - TIME_EXPLODE n (2): n tick múlva felrobban;
    - FLICKER (3): 90 ticken át villog, aztán eltűnik;
    - APPEAR (4): megjelenik (addig nincs ott).
  - Ezen múlik például a ketrecbe zárt túszok megjelenése, a pajzsok lekapcsolása, a tojásokból kikelő pókok és a főellenség utáni robbanások.
- **Ledobott extrák (0x733df):** a kisorsolt extra-viselkedéshez (pl. 0x8b WEAPON1MUN_EXTRA) az első azonos
  viselkedésű rekordot keresi a betöltő 0x21c5a8 listájában (a tájfájlok ellenségei és extrái, 0x1d2418), ha
  nincs, a sablonkészletek listájában (0x21c5a0, 0x1c9a18; a 0x5ec.. sablonbetöltő a fix sablonhelyeken kívül
  mindent ide tesz). Ha egyik sem, a 0x21c5a8 0. rekordja, és csak akkor esik le, ha az extra (0x734ca,
  viselkedés 0x80..0x99). A rekordot lemásolja a 0x21c5a8 végére, helye a roncsé (a 2-es jelzővel + sugár/2
  magasság); a forrás a helyén marad, tehát bármennyi leeshet.
  - Helye (0x73504): a pusztító rutin (0x7295c) jelzője szerint. A diszpécser földi esetei (ESEL, ESEL_AS, BLITZ,
    DRILL, BLOCK/MOVINGWALL, PANTHER, BARRACUDA, BUGGY, SPIDER(360), ADLER, R_TURM, G_TURM, IMPERATOR,
    BUILDING_ENEMY, VAPORATOR) 2-vel hívják: az objektum helye + sugár/2 magasság. A légi esetek (MARS, PLUTO,
    BIENENSTOCK, WESPE, MOSQUITO, DEATHSTORM, FLOH, KILLER, BANDIT, TERROR_GOD) 1-gyel, a zuhanás végén
    (visszaszámláló, pl. WESPE 0x8a3f6): az objektum helye. A 8-as jelző a fák kidöntése (0x376bd …, lista
    0x21c584), ekkor nincs extra (0x73191). Az extrának nincs gravitációja: a lerakottak is jellemzően 4–20 egységgel
    a talaj fölött lebegnek. A port 2026-11-16 óta így teszi le (korábban a talajra + 3).
  - Az adatokban a tájfájlokban nincs extra, így minden ledobott extra a sablonkészletből (pl. noscape.3dw) jön.
    Minden pályán minden fajtának van mintája, kivéve az L4 túszt.
  - A portban: `Combat::setDropSources` (a küldetéskészleteken kívüli és a sablonkészletek extrái, betöltési
    sorrendben) és `spawnExtra`. Korábban a port a „pool” példányt áthelyezte és elrejtette, a küldetéskészletek
    felszín alatti extráit is felhasználva.
  - A barlangok padlóján álló extrák rendes extrák (L2 túszok).

### A játékos járművének mozgása (RE 0x331b7)
Tickenként fut (a 0x253660 tickszám × játékosok). A négy bemeneti tengely: S oldalazás 0x193254, F előre 0x193388, R forgás 0x193390, H magasság 0x1933a8. Mind ±12 közé van vágva; billentyűvel ±12, joystickkal a tengely értéke, egérrel a középponttól mért eltérés (0x2000 mód). A sebességek játékegység/tick (1000 = 1 GL), a szögek 65536/fordulat egységben vannak.
- **Helikopter (vehicle 1):**
  - oldalazás: v += (50·S − v)/16, a simított érték 25/tick-kel közelít. Elengedve v −= v/16 (|v| < 16 → 0), a simítás 30/tick.
  - előre: v += (120·F, hátra 60·F − v)/16 (F = 0 és |v| < 16 → 0). A simított érték azonos irányban 30/tick-kel, ellenirányban vagy elengedve 20/tick-kel közelít. Ehhez jön a MAGMA (+90/−180).
  - forgás: v += (160·R − v)/32, a simítás 60/tick. Elengedve v −= v/16 (|v| < 32 → 0), a simítás 50/tick. A yaw tickenként simított/8.
  - magasság: v += 1,25·H, elengedve 20/tick-kel áll vissza 0-ra, határ ±800.
  - dőlés: pitch = −v_előre·30/32, bedőlés = forgás + forgás·v_előre/2300 − 3·oldalazás, határ ±5000.
- **Tank (vehicle 2):**
  - oldalazás: 18·S, simítás 6/tick, elengedve /8-ad és 8/tick.
  - előre: 52·F, hátra 37·F; simítás azonos irányban 8/tick, egyébként 20/tick.
  - forgás: 140·R, simítás 35/tick, elengedve 70/tick.
  - MAGMA: +16/−48.
  - A H tengely a tank ágyújának emelkedése (0x2538a0, −400…90).
- **SCALESPEED:** a simított értéket szorozza (0x335f2, 0x3373f, 0x33939, 0x33a38).
- **Ütközés utáni lökés:** 0x253924/28, tickenként ×45/50-szel cseng le.

### Járműcsere (RE 0x37ec5)
- Viselkedés-azonosítók (a HOSTAGE = 0x99-ből számolva): 0x9a SCAPESWITCH_START, 0x9b SCAPESWITCH_TO, 0x9c LEVELEXIT, 0x9d KOLLISIONTEST, 0x9e GROUND_ONLY_TANK, 0x9f GROUND_ONLY_HELI, 0xa0 TANK_BASE, 0xa1 HELI_BASE. A 0x1934ac + id·2 jelző azt mutatja, hogy a pályán van-e ilyen objektum: 0x1934b0 = ADV_HELI, 0x1934b2 = ADV_TANK.
- Ha a tank (0x21c220 = 2) egy TANK_BASE-hez ér, és a pályán van helikopter, a játékos a legközelebbi HELI_BASE-en helikopterként folytatja. Ha a helikopter egy HELI_BASE-hez ér, és van tank, a legközelebbi TANK_BASE-en tankként folytatja.
  - A jármű adatait és modelljét a pálya sablonobjektuma adja (ADV, illetve ADV_PANZA a NOSCAPE halmazban), a szöget is a sablon elhelyezéséből veszi.
  - Érintésenként egyszer történik meg (0x1933ea / 0x1933e6, amíg nincs érintés, nullázódik).
- Bázisok: L1 (-94,3374 / -119,3464), L5 (323,3387 / 323,3331). Az L5 tankos küldetései (MISS_06, 08, 78: COLLIDED ADV_PANZA) erre épülnek.
- Az Alt+8 / Alt+9 csalókód (0x30d10, 0x30d89) azonnal helikopterre, illetve tankra vált.

### Pótlások (RE)
- **Időzített extrák (0x38905):** a +2 mezőben lévő élettartam (tick) tickenként csökken. Ha 0-ra ér, az extra eltűnik; az utolsó 300 tickben villog. A legyőzött ellenségekből kieső extrák (0x735f2) és a megjelenő (APPEAR) extrák a hostage kivételével (0x590a0) a 0-nál nagyobb pilótáknál 1500 tick élettartamot kapnak.
- **Tankágyú (0x33f89):** billentyűzetnél a sebesség ±2,5/tick lépésenként, elengedve 60/tick-kel áll vissza, határ ±400. A szög (0x2538a0) = szög − sebesség/64, tartomány −400…90 (4096 egység/fordulat).
- **Főmenü-kódok (0xa0458):**
  - „oh dear”: csalókódok bekapcsolva (CHEAT CODES ACTIVATED), utána Alt+1..6 = az adott műveleti terület;
  - „emertxe”: ASSAULT MODE; a helikopter előre 175%, a többi irány 140% (0x3075a);
  - „level6 ” (0xa0631): a 0x253c12 jelzőt billenti át. Ezt csak a beállítás (0x8ec16) és a csalókód írja, olvasni
    sehol nem olvassa az exe, tehát hatása nincs (fejlesztéskori maradvány).
  - Mindhárom kód (oh dear, level6, emertxe) a 0x64-es beszédet játssza le (0x58060, a 0x180608-as névtábla:
    121.WAV, DATA.SFX\SPEAK_E). A port is.
- **Játék közben:** Alt+8 / Alt+9 csalókóddal helikopterre, illetve tankra vált. F6 a látótávolságot váltja (INGAME 72..74). A FOGRANGEDETAIL három (köd eleje, köd vége) párja az alacsony, közepes és magas fokozat (INIT.CFG DETAILSIGHT).
- **Eligazítás hangja:** a LEVELxx\MISSIONS\SPEAK.CHR [szövegazonosító]{fájl1,fájl2...}; a fájlok helye: DATA.SFX\SPEAK_E\LEVELxx\. A TEXT parancs elindítja ezeket egymás után (0x3d2c9).
  - INIT.CFG BRIEFING: 0 csak szöveg, 1 szöveg és hang, 2 csak hang. A 2-es módban csak a TEXT_ALWAYS jelenik meg.
  - A TEXT_WAIT_FOR_END a hang végére is vár.
- Billentyűkiosztás (OpenAssault): Options → Controls Setup → ADJUST CONTROLS (GFX 10, 20..36, 52). Funkciónként két billentyű vagy egérgomb állítható, az OPENASSAULT.CFG fájlba KEYn=scancode,scancode sorként kerül (egérgomb: 1000+gomb). Az eredeti az INIT.CFG-ben tárolta (pl. FORBACK=KEY@<NO_KEY>@UP@DOWN).

### Eligazítás a cockpit monitorán (ZOOM_FROM_COCKPIT_TO_BRIEFING / ZOOM_FROM_BRIEFING_TO_COCKPIT)
- Az eredeti (0x2f385) eligazítás alatt a FULL\D6-MAIN.RLE keretet (+ D6-SHW.RLE árnyék) rajzolja a HUD helyett; a kép a
  keret belsejében fut (640x480 koordinátákban x 21..619, y 22..460).
- A ZOOM parancsok a pilóta szeméből a bal oldali zöld monitorra (és vissza) mozgatják a kamerát. A monitor a HELICOCK.3DI
  7-es textúralapjának zöld képernyője (u 2688..10240, v 5760..11904), a 55/56-os poligonok ferde paneljére vetítve:
  közép (-0.526, 3.221, -0.244) m a helikopter keretében, 0.40 x 0.28 m, normál (0, -0.823, 0.568). A zoom végén a kamera
  0.218 m-re áll a képernyő előtt, így a zöld kép pont kitölti a D6-MAIN keret belsejét (70°-os látószög).
- A ZOOM_FROM_COCKPIT_TO_BRIEFING mindig kívülről indul: a követő kamerából (a helikopter kívülről látszik) berepül a
  pilóta szemébe, onnan a monitorra (80 tick). Visszafelé belső nézetnél 45 tick a szemig, külső nézetnél 80 tick a
  követő kameráig.

### Látótávolság (OpenAssault kiegészítés)
- Options > Graphic Detail > View distance: 50..300 % 25 %-os lépésekben (OPENASSAULT.CFG VIEWDISTANCE), játék közben
  F7 / F8. A terület FOGRANGEDETAIL (DETAILSIGHT, F6) köd-közelét és -távolát szorozza.
- Monitor csak a ZOOM_FROM_COCKPIT_TO_BRIEFING és a ZOOM_FROM_BRIEFING_TO_COCKPIT között van. A zoom nélküli
  eligazítások (L1 MISS_51/57/98, L3 MISS_12, L6 MISS_08) és a visszazoom utáni parancsok (L3 SETCAMERA +
  HELISUBMOTION, L5 HELIMOTION) átvezetők: teljes képernyőn, a helikopter mindig kívülről látszik (belső nézetnél is).
- Teljes képernyő (OpenAssault): Options > Graphic Detail > Fullscreen On/Off, bárhol Alt+Enter; OPENASSAULT.CFG
  FULLSCREEN (asztali felbontás, SDL_WINDOW_FULLSCREEN_DESKTOP). A --fullscreen kapcsoló csak az adott indításra szól.

### Kontroller (OpenAssault kiegészítés, src/game/pad.*)
- Minden SDL game controller (XInput/Xbox, PlayStation, Switch Pro ...) automatikusan, menet közben csatlakoztatva is.
- Botok (alapból): bal Y előre/hátra, bal X oldalazás, jobb Y emelkedés/süllyedés (tanknál ágyúemelés), jobb X
  fordulás; holtsáv 18 %, arányos. Controls menü "Stick ..." sorai: Enter után a kívánt botot kitérítve hozzárendeli,
  balra/jobbra lapoz (-, LEFT X, LEFT X INV, ... RIGHT Y INV). OPENASSAULT.CFG STICKn = tengely*2 + fordított, -1 nincs. L3 = boost (mint a bal Shift).
- Gombok (állíthatók a Controls menüben, OPENASSAULT.CFG PADn = 2000 + gomb, 2030 LT, 2031 RT): RT tűz, LT rakéta,
  Y fegyverváltás, B smart bomb, X thunderbolt, RB fel, LB le, D-pad előre/hátra/fordulás, Back cockpit nézet.
- Menü: D-pad / bal bot mozgat, A = Enter, B = vissza, Start = Enter. Játékban Start = Esc (kilépés kérdés: A igen,
  B nem), A átugorja az eligazítást / továbblép a pálya végén. Találatnál és lezuhanáskor rezeg.

### HD textúrák (OpenAssault kiegészítés)
- HDTEX\<hash>.jpg a DATA mellett: minden 256x256-os textúralap 512x512-ben. Készítés: Real-ESRGAN
  realesr-general-x4v3 (4x, numpy-implementáció), majd Lanczos 2x-re, JPEG 92. <hash> = FNV-1a 64 a lap RGB565
  adatán (kisbetűs hex), így a pályák közös lapjai egy fájlban vannak (1045 lap, 756 egyedi). HDTEX\HDTEX.TXT jelzi a
  csomagot. Az átlátszóság (0x0000 színkulcs) mindig az eredeti lapból jön; hiányzó fájl helyett bilineáris 2x.
- Options > Graphic Detail > HD textures On/Off (OPENASSAULT.CFG HDTEXTURES), a következő pályától érvényes.
  Mindig: anizotróp szűrés (max 16x).

### Saját HD textúrák (OpenAssault kiegészítés)
- `openassault.exe --extract <mappa>`: a hat pálya minden 256x256-os lapja `<hash>.png` néven (ugyanaz a hash, mint a
  HDTEX-nél, a közös lapok egyszer: 756 fájl), a színkulcs átlátszó. Az `INDEX.TXT` soronként: hash, pályák, az
  eredeti lapnevek (TEXTURE.DIR). A PNG-író saját (tárolt deflate blokkok, zlib nélkül).
- A szerkesztett / felskálázott kép a `HDTEX\` mappába kerül ugyanazon a néven, és csak bekapcsolt HD textúránál
  töltődik be; kikapcsolva mindig az eredeti lapok látszanak. Keresési sorrend: .png .tga .bmp .jpg .jpeg (a saját
  PNG megelőzi a csomag JPEG-jét). Bármilyen méret jó (kicsinyítés területátlaggal, nagyítás bilineárisan 512-re). Ha a
  fájlban van alfa, az adja az átlátszóságot, különben az eredeti színkulcs marad.
- A HD kapcsoló a menüben már a `HDTEX` mappa létezésétől elérhető (a HDTEX.TXT nem kell).

### Célpontjelölések (0x3c1b0, 0x3b67b, 0x3bcb8)
- Mi kap jelölőt (0x3c1b0, 2026-12-10): csak azok az objektumok, amelyeknek a TYP-ja egy küldetéscél feltételében
  szerepel (a feltételek TYP-listája 0x21af58, csoportonként 0x68 bájt, darabszám a +0x40-en, csoportszám 0x253b28; a
  szkriptbetöltő 0x5312a tölti, „Condition TypList”). A TYP viselkedése 0x53..0x7d (ellenséges egységek, épületek,
  BLOCK_ENEMY, MOVINGWALL; ADV_FRIEND kéken) vagy 0x45..0x4a (STATIC_HOUSE_ENEMY, STATIC_DOOR, STATIC_SHIELD(_0),
  STATIC_SECRETDOOR(_0), 0x3c6e2). Az UNSELECTIBLE jelzőt és az életerőt nem nézi. A harmadik menet (0x3cd75, lista
  0x21be30 / 0x1a2a20, a 0x34855 tölti) az eligazítás SELECTTARGET-je. A port korábban minden ellenséges egységet
  jelölt; a smart bomb célpontjai továbbra is a képernyőn látható ellenségek.
- Minden jelölt egységre kör + 4 befelé mutató vonás (0x44190, vonás = r/3); r = a vetített befoglaló sugár / 3, 6..128
  (640x480). Ellenség: szürke 0x5acb (3dfx-en világos), ADV_FRIEND: kék 0x000b + TARGETF.DAT + kék energiacsík
  (FRIENDUNSELECTIBLE nélkül). UNSELECTIBLE / FRIENDUNSELECTIBLE típus nem jelölhető ki célnak.
- Kijelölt cél: TARGET.DAT (sárga kör + kereszt) + energiacsík a bal oldalán: szürke 0x8410 keret 7x30 a sprite
  bal széle - 8-tól, sárga 0xffe0 töltés 5 széles, energia*28 magas, alulról. Vorhalt: VORHLT.DAT, 1/10 tick
  simítással. HAIRCR.DAT be van töltve, de soha nincs kirajzolva.
- Célkiválasztás (0x3ad1b, 0x3b09e, 0x53914):
  - A kijelölt cél (0x253800) az objektum 0xed-bájtjának 4-es bitjében él (0x3b5de beállítja, 0x3b5aa minden
    objektumon törli). Billentyű nélkül nem változik, és induláskor nincs kijelölt cél.
  - Billentyűk (GFX.CHR 34, 291): „Lock Target No. 1” (0x253760, alapból 0x10d) → 0x253cc0; „Lock Target No. 2”
    (0x25375c, alapból „q”) → 0x253cc2 (0x31d87).
  - Jelöltek (0x20dbc8 lista, számláló 0x2537fc, csak kéréskor épül) a futó objektumtömbből (0x1d42d8, 32 bájtos
    elemek; futásidejű adatok 0x21c5b8, 0x146 bájt; darabszám 0x21c57c):
    - Ezt a tömböt a küldetés ellenséges készletéből (ENEMYSCAPE, 0x1aa418, darabszám 0x21be60) tölti fel a
      0x615f9-es ciklus, viselkedéstől függetlenül: ellenségek, épületek, extrák, ajtók. Minden elem életereje
      ([+4]) 10000-rel indul (0x61680; futás közben létrehozva 0x58c77). A tájkészletek objektumai (GROUND, TREE,
      WATER, BUILDING_FRIENDLY stb.) a betöltő (0x60769) saját listáiba kerülnek, sosem jelöltek.
    - tengelyenként a jármű látótávolságán belül (0x253620[jármű], F7/F8 ±25000), életereje > 0;
    - a képernyőn, a középponttól (0x253648 / 0x25364c) 128 pixelen (0x253604) belül;
    - nem takarja semmi (0xe6bb9, mélységpróba sugár·1,25-tel);
    - nem SHIELD_ENEMY (0x54), és nincs 0x10-es TYP-jelzője (`UNSELECTIBLE`, 0x508e8; az adatokban kis- és
      nagybetűvel is, pl. őrtornyok, shoot_house, romok).
    - Minden jelölthöz eltárolja a távolságát is.
  - No. 1 (0x3b16b): a képernyő közepéhez legközelebbi jelölt, a jelenlegi kivételével. Ha előtte léptetés volt
    (0x1930fc = 1), előbb törli a célt.
  - No. 2 (0x3b265): a jelenleginél távolabbi jelöltek közül a legközelebbi; ha nincs ilyen, a legközelebbi. Ha az
    előző lenyomás óta 40 ticknél több telt el (0x253844), vagy előtte No. 1 volt, a legközelebbinél kezdi újra.
  - A cél elpusztul (0x72a8a): törlődik, és No. 2 fut. Kikerül a látótávolság-dobozból: No. 1 fut.
  - Ha egy kérés (billentyű, elpusztult vagy túl messzi cél) nem talál célt, 60 tickig a „NO TARGET AVAILABLE” üzenet
    látszik (INGAME.CHR 27, 0x252780; 0x3b5f1, üzenetpuffer 0x21ae28, idő 0x182d14). A szövegmutatók tömbje
    0x252714 + 4·index. A 28-as „TARGET OUT OF RANGE” csak a hálózati játékban van (0x3b05f). A smart bomb ugyanezt
    a 27-est írja ki, ha nincs célpont (0x3c17a).
  - A portban a takarást sugárvetés vizsgálja. A jelöltek az aktív küldetéskészletek (`activeSets`) élő, nem rejtett
    objektumai; ha a kijelölt célnak nincs ellenségjelölése (épület, extra), külön jelölést kap. `XA_DEBUG` alatt
    minden kérés kiírja a jelölteket. A képernyőkör sugara magasság·128/480,
    a látótávolság a köd vége (r.fogFar). Billentyűk: G / középső egérgomb / R3 és H / L3.
- Kontroller rezgés (OpenAssault): Options > Rumble Off/Low/High (OPENASSAULT.CFG RUMBLE 0..2, 0 / 50 / 100 %).
  Gépágyú (heli 0.12/60 ms, tank 0.3/120 ms), rakéta 0.4/150 ms, smart bomb / thunderbolt 0.8/400 ms, találat a
  sebzéssel arányosan, lezuhanás 1.0/700 ms, közeli robbanás távolsággal és mérettel csökkenő. Gyengébb impulzus
  nem szakítja meg a még futó erősebbet.

### IF COLLIDED TYP … WITH (SPHERE) (RE 0x38ee3–0x39146, 2026-12-10)
- Ha a TYP a játékos *jelenlegi* járműtípusa (`[0x1e94bc]`: ADV helikopternél, ADV_PANZA tanknál), a gömböt a játékos helyzetével veti össze.
- Más TYP-nél a listában lévő, ilyen típusú objektumokat számolja (0xe1215 ütközésvizsgálat a gömbbel), és összeveti az ilyen objektumok számával
  (`+0x36` szó); NR nélkül mindnek benne kell lennie, NR-rel legalább NR-nek. A játékos járművei (ADV_*) sosem kerülnek a listába, ezért
  „COLLIDED TYP ADV_PANZA” helikopterrel 0 = 0, azonnal teljesül. Ez az L2 MISS_10 (záró jelenet): a briefing után magától lezárul
  (Easy: GOTOMENU, Normal/Hard: FINALMISSION). A port korábban mindig a játékos helyét nézte, így az L2 MISS_10 sosem ért véget
  (GitHub #2, 2026-12-06), és az L3 MISS_07 `fTRANSPORT-07`, L5 MISS_02 `f-theli-02-1` feltétele is rossz objektumot vizsgált.
