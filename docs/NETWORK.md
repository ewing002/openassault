# Hálózati játék az eredetiben – első átnézés (2026-12-06)

Állapot: felderítés. A portban csak a szabad repülés van meg (Főmenü > Hálózati pályák), hálózati kód nincs.
Címek: `XA_3DFX.EXE`, `re/xa3dfx.img` / `re/obj2.asm` szerint.

## Adatok
- `DATA\NETWORK\{ARCTIC,CITY,DUEL,HIGHLAND}\`: saját OBJECT.TYP, WORLD.DIR, GOURAUD.DIR, OBJECTS, SCAPES, TEXTURES,
  valamint `ENM_HELI.DEF` és `ENM_TANK.DEF`: a többi játékos helikopterének és tankjának értékei (a küldetéspályák
  `enemy*.def`-je helyett; betöltés 0x5d05a / 0x5d127, a hálózati pálya mappája 0x5c60c, `MISS_01.SCR`-t is keres).
- Egy pályafájlban több táj (LEV11/12/13, NET*), a SWITCH_START dönti el, melyik látszik (lásd CLAUDE.md).
- Típusok (viselkedésnév-tábla 0x17d154–): `NET_ADV_HELI_PLAYER_1..4`, `NET_ADV_TANK_PLAYER_1..4` (a négy játékos
  járműve, a NOSCAPE sablonok közt), `NET_START_PLAYER_1..4` és `NET_START_HEAD_PLAYER_1..4` (kezdőhelyek; a
  START_n objektumok modellje GZUG.3DI), `GROUND_ONLY_TANK` (`*TNKCOLO`: csak a tank ütközik vele?), `NOHELI.3DW`
  (színes lapok és áthúzott helikopteres táblák: tankzónák). A `netrestartclone` (0x60a83) az újraéledési helyek listája.
- Cockpit: `GLOBAL\COCKPIT\FULL\LO_NET.RLE` / `HI_NET.RLE` (0x547a7), a hálózati játék saját műszerfala.
- Hang: `DATA.SFX\SPEAK_E\NETWORK\SET1..5\` (`SPEECH.TXT` + `NWnn.DAT`): öt hangkészlet (férfi/női), szövegek: segítségkérés
  (10–15), visszavonulás (20–22), lelövés utáni szöveg (30–49), fenyegetés (50–57). A SPEAK_D (német) itt nincs meg.
- Mentés: `SAVEGAME\NET.CFG` (`PLAYER %s GAME %s VOICE %ld VESSEL %ld`, írás 0x96a2b / 0x97214),
  `SAVEGAME\NETGAME.DAT` (0x9664e, 0x9676a).

## Menü (GFX.CHR)
- 200 NETWORK PLAY: 201 „Local Area Network (IPX)”, 202 „T.E.Network (TEN)” (a TEN megszűnt online szolgáltatás), 464 „Mplayer”.
- 203 IPX beállítások: 204 új játék, 205 csatlakozás, 227/460 elérhető játékok, 194 „-no game available-”, 461 megszakadt játék
  folytatása, 462 „-Lost connection-”, 463 „-Game interrupted-”.
- Beállítások (230–239, 255, 258, 295): radar, név, játéknév, létrehozó, játékosok száma, csapatok száma, cél
  (192 perc / 198 korlátlan / ölések?), szín (244–247 kék, piros, sárga, zöld), terep (226 elérhető terepek), jármű
  (196 tank, 197 helikopter), hang (256 férfi, 257 női), extrák (259 nincs, 292 energia nélkül, 293 mind, 294 gyakorlás?), ütközés.
- 206 játékosok és csapatok, 228 eredmények (250 ölések, 251 vereségek), 252 indítás, 253 befejezés, 243 „STARTING GAME...”.
- 465–470: a demóváltozat üzenete.
- Parancssor: `nonetwork` kikapcsolja az IPX-et (0x8ebd3).

## Játék közben (INGAME.CHR)
- F9 üzenet mindenkinek, Shift+F9 a csapatnak, Alt+F9 az ellenfélnek, F10 az üzenetek visszanézése (240–242 fejlécek).
- Alt+1 SOS, Alt+2 visszavonulás, Alt+3 lelövés jelentése, Alt+4 egy ellenfél fenyegetése, Alt+5 provokáció
  (ezek a SPEAK_E\NETWORK hangjai).
- 220–224: „X has shot you down.”, „You shot down X.”, „X has left the game.”; 195 „You are now alone.”; 199 GAME OVER;
  80 TIME, 83 TIME HAS RUN OUT; 243 mentés nem lehetséges.

## Kód
- IPX réteg (Blue Byte saját, `BBIPX_Init` 0xbf740): egy valós módú kezelőt (0x150000–0x1500b5) a DOS-memóriába
  másol, a 0x60–0x66 megszakítások közül szabadot keres (IRET-re mutató vektor), DPMI 0x200/0x201-gyel beállítja;
  csomagpuffer-gyűrű: [0x18b1fc] darab, [0x18b1fe]+0x12 bájt. `CreateIPXConnection` hibaüzenet 0x96cd0.
- Küldés: 0xbfb74 (al = üzenettípus, adat, hossz). Fejléc: +0 típus, +1 saját játékosszám [0x2e17f3], +2 idő
  (0xaf860), +6 12 bájtos IPX-cím (célcsomópont), +0x12 az adat. Fogadás: 0xbfc80 (7 hívó: 0x94ecf, 0x9540a,
  0x95817, 0x96257, 0x97451, 0x975a9, 0x97753).
- Üzenettípusok (a küldő függvény elején a típus): 0x37, 0x38, 0x3a, 0x3c, 0x3d, 0x3f, 0x41, 0x43, 0x44, 0x45,
  0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50 (küldők 0x93ed3–0x94dc8, 0x95156–0x955c1,
  0x976a1–0x97f83, 0x9914c). A játék közbeni üzeneteket lásd lent („Játék közbeni protokoll”).
- Becsült méret: a hálózati játéklogika kb. 0x93e00–0x99a00 (~23 KB kód), a menü kb. 0x96000–0x97800.

## Portolási lehetőségek
1. Helyi, hálózat nélküli mód (gyakorlás): a hálózati pályán ENM_HELI/ENM_TANK értékű gépi ellenfelek a
   NET_START_PLAYER helyeken, ölésszámláló, idő, újraéledés a netrestart helyeken, NET cockpit, a hangkészletek.
2. Valódi többjátékos mód UDP-n (az IPX helyett): ugyanaz a játékszabály, plusz a csomagok (állapot, lövés, találat,
   lelövés, üzenet, csatlakozás). Az eredeti protokollal nem kell kompatibilisnek lennie (DOSBoxos IPX-tunnel nélkül
   úgysem érhető el), a játékszabályokat viszont az üzenetkezelőkből kell visszafejteni.
Következő visszafejtési lépés mindkettőhöz: a fogadó oldal (0xbfc80 hívói) üzenetkezelője, és az üzenettípusok
tartalma (melyik a helyzet, a lövés, a találat, a lelövés), valamint a lelövés utáni újraéledés.

## Ghidra-s dekompilálás (2026-12-06)
- Ghidra 12.2: `D:\ai\workdir\Fury of the Furries\tools\ghidra-dl\ghidra_12.2_PUBLIC`, JDK: Eclipse Adoptium jdk-25
  (`JAVA_HOME`); `re\ghidra\run.bat` ide mutat. A kimenetek: `D:\ai\workdir\openassault\ghidra-xa\` (net.c, recv.c, events.c).
- Időzítő: a 0xaf860 a 0x261044-es számlálót adja, ez a játék 70 Hz-es tickje.

## Fogadás
- 0xbfc80 = fogadás: a beérkezett csomagok közül (`[0x18b1fc]` darab, 0x30 bájtos ECB-k, a +8 bájt 0 = megjött) a
  legkisebb időbélyegűt adja vissza (fejléc és adat mutatója), és a puffert újra hallgatásra teszi (0xbf564).
- Szűrés: a fogadók csak a saját típustartományukat fogadják el, és a küldő IPX-címét a játékos-táblához mérik.
  - Lobbi (0x94eb4): 0x37–0x3d. 0x38 = meghirdetett játék (legfeljebb 12, 0x22 bájtos bejegyzések 0x259b40-tól, név +
    cím + időbélyeg), 0x3d / 0x40 = a játék törlése a listából, 0x3a = csatlakozási válasz: 0x1f bájtos játékosrekord
    (a játékos-tábla 0x2e1710 + n·0x1f: +2 aktív, +3 név, +0xc jármű?, +0xd csapat, +0xe IPX-cím, +0x1a utolsó üzenet ideje).
  - Indítás előtti beállítások (0x97753-as hurok a 0x976a4 elején és a 0x97451 / 0x96257 hurkok): 0x46–0x50 ill. 0x37–0x50.
- Saját játékosszám: `0x25c525`, játékosok száma: `0x25c526`, a játék gazdája a 0-s.

## Játék közbeni protokoll
A játékhurok képkockánként egyszer hívja a 0x976a4-et (0x36d34): ez kiolvassa a beérkezett 0x46–0x50 csomagokat, és
visszatérési kóddal jelzi a játéknak, mi jött (1, 2, 4, 8, 0x10, 0x20), a hozzá tartozó adatot a megadott pufferbe
másolja. A játék a saját eseményeit a 0x97ddc(adat, fajta) hívással küldi (18 hívóhely):

| fajta | típus | küldő (játék) | tartalom | fogadó |
|---|---|---|---|---|
| 1 | 0x49 | 0x646fd (helikopter), 0x66498 (tank) | jármű állapota, 0x19 bájt: x, y, z (3×4), 3 szög (3×2), +0x12 ölések, +0x14 vereségek, +0x16 állapotszó, +0x18 bájt (jármű?). Legfeljebb 6 tickenként (≈12/s) | 0x94500: 0x259ee8 + n·0x19, utolsó üzenet ideje; ölés/vereség < 100 átvéve; kód 1 → a játék minden más játékos helyét és szögét kapja (+0x4b: él/friss) |
| 4 | 0x4a | 0x6906a–0x6d9cc (8 hely, fegyverek) | lövés, 0x3e bájt (+0 a lövő száma, +0x3b állapotszó, +0x3d bájt) | 0x94684 → kód 4: a játék létrehozza a távoli lövedéket |
| 2 | 0x4b | 0x6f421 (a saját lövedék eltalált egy távoli járművet, 0xe1215 ütközés) | 3 bájt: sebzés (szó) + a célpont száma, csak a célpontnak | 976a4: kód 2, a sebzés fele (tanknál, ha a játékosrekord +0xc = 2, negyede); a támadó: 0x25c51a |
| 0x10 | 0x4c | 0x56e25 (a pajzs 0 alá ment, `0x25391c = 200`), 0x37101 | 2 bájt: [lelövő, áldozat]; 99 = nincs lelövő | 0x948a0: ha én vagyok a lelövő → „You shot down X” (név 0x2598b0), csapattárs esetén jelző, egyébként saját ölés +1 (0x259d10); az áldozat veresége +1 (0x259d08) |
| 0x20 | 0x4d | 0x6e7be (6-os eset: robbanás) | 16 bájt: helyzet (x, y, z) + adat | kód 0x10: robbanás a távoli gépen |
| 0x40 | 0x4f | 0x79e0e (extra felvétele) | 18 bájt; csak ha az extrák be vannak kapcsolva (`0x2e17d4`) | kód 0x20: az extra eltűnik |
| 8 | 0x48 | 0x3784c, 0x3fdc5, 0x3fead (kilépés) | 4 bájt: ölés, -, vereség | 0x9400c: „has left the game” (`0x2e179c`) |
| – | 0x46 | 0x9914c (F9 / Shift+F9 / Alt+F9) | szöveg (≤ 0x25 karakter): mindenkinek / csapatnak / ellenfélnek | „%s: %s” a névvel (0x2e1690) |
| – | 0x50 | 0x9914c (4-es mód) | hangüzenet (Alt+1–5), 0x80 bájt | a szöveg a 0x252714-es táblából (SPEECH.TXT), „%s: %s” |
| – | 0x47 | 0x94a50 (9 hívó, 0x99425–0x99962) | hangminta lejátszása | 0x94adc: „%s: ” + minta |
| – | 0x45 | 0x94430 (a gazda, 60 tickenként) | üres; a gazda pingeli a még nem jelentkezett játékosokat | |
| – | 0x4e | 0x94bcc | 0x23 bájt: játékosrekord + ölés + vereség (újracsatlakozás, eredmények) | 0x94c90 |
| – | 0x3a | 976a4 | a kiesett játékos rekordja mindenkinek (60 tickenként) | |

Időtúllépések (976a4): 300 tick (≈4,3 s) csend után a játékos „elveszett” (0x259e60), 1500 tick (≈21 s) után kiesett
(0x259eb0), ekkor a rekordját szétküldi. 600 tickig (≈8,6 s) friss az állapota (+0x4b). A 0x97ddc 180 tick után
indítja a játékot (0x25c51f), addig a gazda 60 tickenként 0x45-öt küld.

Sebzés (0x56e25, a játékos pajzsa): hálózati játékban (0x183482) tank járműnél (0x25c48c[én] = 2) a sebzés fele.
Lelövés után 200 tick (≈2,9 s) a 0x25391c számláló (újraéledésig?).

Pontosítások: az állapot +0x16 szava a pajzsenergia (a HUD-sáv: pajzs / 9900), a jármű-bájt `0x25c48c[n]`: 1 = helikopter,
2 = tank. A 0x4c-ben az ölés/vereség tömbjei: `0x259d10[n]` = ölések, `0x259d08[n]` = vereségek (mindkettő < 100).

## Játékszabályok (2026-12-06)
- Beállítások (a meghirdetett játékban, menü 0x91c67–0x92170, kiírás 0x92e64):
  - `0x2e17d2` cél (1–7): 1–3 = 5 / 10 / 15 ölés, 4–6 = 5 / 10 / 15 perc, 7 = korlátlan („%s: 5 %s”, GFX 250 Kills,
    192 Minutes, 198 Unlimited).
  - `0x2e17d3` radar be/ki (GFX 230), `0x2e17d4` extrák: 0 nincs, 1 energia nélkül, 2 mind (GFX 258/259/292/293),
    `0x2e17d5` ütközés be/ki (GFX 295), `0x2e17d6` terep (név), `0x2e17d1` játékosok száma.
  - Játékosrekord (0x2e1710 + n·0x1f): +0xd csapat, a szín `0x25c484[n]` (0–3: kék, piros, sárga, zöld), a jármű `0x25c48c[n]`.
- Játék vége (0x964e0, minden képkockán): ha egy játékos ölései (csapatjátékban a csapat összesített ölései) elérik a
  határt, vagy lejár az idő (`0x25bd08` tick a kezdés óta, `0x25c488`), `0x25c514 = 1` (vége, eredmények).
  Ha `0x253c00` = 0 (demó?), a határ mindig 5 ölés. Az idő kijelzése 0x41f08 (hátralévő idő, perc:mp).
- Kezdőhely (0x613df): a játékos a saját színének `NET_START_PLAYER_n` pontjára kerül (viselkedés 0xf/0x11/0x13/0x15),
  annak irányával. A restart-lista: 0x21c598 darab (≤ 31), 0x20 bájtos elemek 0x1e7898-tól (+4 típus, +0x10 x, +0x14 y,
  +0x18 z, +0x1c a szögek mutatója), a 0xe–0x15 viselkedésű objektumokból (0x60a2c).
- Újraéledés (0x40f6d, a játékhurok): lelövéskor `0x25391c = 200` (≈2,9 s) zuhanás/robbanás; ha lejár, a jármű a
  sablonból újraépül (0x1a1c80), pajzs 9900, a lőszer alapértékre (ha `0x1834ac` = 0), és a saját szín
  `NET_START_PLAYER_n` pontjai közül egy véletlenre kerül (0x7176c), annak irányával.
- Saját bázis (0x36b5e): a saját szín `NET_START_HEAD_PLAYER_n` pontjához érve (gömbütközés, a jármű sugarának fele) a
  pajzs tickenként 5-tel töltődik 9900-ig. A radar ezeket a pontokat színes jelként mutatja (0x56743).
- Távoli járművek (a játékhurok 0x371c3): a 0x49 állapotból a hely és a szögek közvetlenül átíródnak (nincs simítás,
  ≈12 frissítés/s). A modell a szín szerinti sablon: helikopter 0x1e90bc + szín·0x20, tank 0x1d239c + szín·0x20 (ezek a
  NOSCAPE `NET_ADV_HELI/TANK_PLAYER_n` sablonjai). A távoli helikopter rotorja forog; lelövés után 200 tickig zuhan
  (`0x192ec8[i]`), és a lövedékei törlődnek; ha ő volt a kijelölt cél, a kijelölés megszűnik.
- Találat a saját járművön (kód 2, 0x37085): pajzs −= sebzés; 0 alatt halál (`0x25391c = 200`), 0x4c a támadóval,
  hang (0x99384, 6) és rázkódás.
- Robbanás (0x4d, kód 0x10): a +0xc fajta 1 = földi egység (lista 0x1e4cd8), 6 = épület (0x1dad18); a pontosan azonos
  helyű objektum minden gépen megsemmisül (pontszám-felirattal).
- Extrák (0x4f, kód 0x20): a pontosan azonos helyű és típusú extra eltűnik, és egy legfeljebb 60 elemes sorba kerül
  (0x198640 időzítők, 0x21be00), onnan később újra megjelenik.
- NETGAME.DAT (0x9663c): a játékos-tábla, ölések, vereségek mentése a megszakadt játék folytatásához.

Nyitott: az ütközés-kapcsoló pontos hatása (a járművek egymással?); az extrák újramegjelenési ideje; a „Training”
(GFX 294) helye; a csapatok és a szín kapcsolata (szín = csapat?).

## Kiegészítések (2026-12-06, a 3. mérföldkő után)
- Extrák újramegjelenése (0x79e13 a saját felvételnél, 0x37742 a távoli 0x4f-nél): a felvett extra rekordja a
  0x19b780-as sorba kerül (legfeljebb 60 = 0x3c elem), az időzítője (0x198640) `(6 − [0x25c521]) · 600` tick, ahol
  0x25c521 = 0x25c526 a játékosok száma. 2 játékosnál 2400 tick (≈34 s), 4-nél 1200 (≈17 s). A 0x3787e képkockánként
  a 0x253660 tickkel csökkenti, lejáratkor az extra ugyanott újra megjelenik.
- Hangüzenetek (0x99384, ugrótábla 0x9936c, 6 eset): a véletlen szám (0x7176c) tartománya esetenként 1: 10–15,
  2: 20–22, 3: 30–49, 4: 50–67, 5: 70–79, 6: 80–95; ha a hangkészlet [0x25c51d] > 2, rövidebb: 10–11, 20, 30–31,
  50–59, 70–71, 80–82 (a SET3–5 mappákban valóban csak ezek a minták vannak). Az 1-es (SOS) csapatjátékban csak a
  csapattársaknak megy, egyébként mindenkinek (99). A 6-os a saját jármű lelövésekor szól. A hangkészlet és a menü
  „férfi/női” választásának kapcsolata nincs visszafejtve.
- Hálózati cockpit: a 3DFX változat `GLOBAL\COCKPIT\3DFX\HI_NET.RLE` képe a HI.RLE, csak a bal alsó SCORE / idő
  panel nélkül.
- A kijelölés: a távoli jármű kijelölhető cél (a 0x371c3 lelövéskor törli a kijelölést, ha ő volt a cél).
