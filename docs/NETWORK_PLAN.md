# Többjátékos mód – terv (2026-12-06)

Cél: az eredeti hálózati játék (IPX, legfeljebb 4 játékos) szabályai szerint játszható többjátékos mód UDP-n, és
ugyanez offline, gépi ellenfelekkel. A visszafejtett szabályok: `docs/NETWORK.md`. Az eredeti protokollal nem
leszünk kompatibilisek (IPX helyett UDP, saját üzenetformátum), a játékszabályok viszont az eredetiéi.

## Alapelv: egy játékmód, többféle résztvevő
A hálózati játék és az offline mód ugyanaz a játékmód (`NetGame`), csak a többi résztvevő forrása más:

```
NetGame (szabályok, pontszám, újraéledés, bázis, idő, vége)
  ├─ LocalPlayer   – a saját jármű (a meglévő Heli + Combat)
  ├─ RemotePlayer  – hálózatról jövő állapot és események
  └─ BotPlayer     – gépi ellenfél: ugyanazt a Heli-fizikát kapja, csak a bemenetet MI adja
```

Minden résztvevő ugyanazokat az eseményeket adja és kapja (állapot, lövés, találat, lelövés, robbanás, extra,
üzenet). A `NetGame` nem tudja, hogy egy ellenfél ember vagy bot. Így:
- az offline mód a hálózat nélkül tesztelhető és játszható;
- a hálózati kód csak egy szállító réteg a már működő játékmód alá.

## Szabályok (az eredetiből, `NETWORK.md`)
- Pályák: ARCTIC, CITY, DUEL, HIGHLAND (a meglévő szabad repülés betöltése: SWITCH_START táj, rejtett készletek).
- Legfeljebb 4 résztvevő, szín: kék, piros, sárga, zöld; opcionális csapatok.
- Cél: 5 / 10 / 15 lelövés, 5 / 10 / 15 perc, korlátlan. Csapatjátékban a csapat összes lelövése.
- Kezdés és újraéledés: a saját színű `NET_START_PLAYER_n` pontok közül véletlenszerűen, a pont irányával;
  lelövés után 200 tick (≈2,9 s) zuhanás, utána teli pajzs (9900) és alap lőszer.
- Saját bázis (`NET_START_HEAD_PLAYER_n`): tickenként +5 pajzs 9900-ig; a radaron színes jel.
- Sebzés: a lövő gépe dönti el a találatot, az áldozat gépe a lelövést (ahogy az eredetiben). Tank: fél sebzés.
- Extrák: nincs / energia nélkül / mind; a felvett extra mindenkinél eltűnik, később újra megjelenik.
- Ütközés be/ki, radar be/ki.
- HUD: hálózati cockpit (`HI_NET.RLE` / `LO_NET.RLE`), pontszámtábla (név, lelövés, pajzssáv), hátralévő idő,
  üzenetek („X has shot you down.” stb., INGAME 195–243).
- Csevegés: F9 mindenkinek, Shift+F9 csapatnak, Alt+F9 ellenfélnek; hangüzenetek Alt+1–5 (SPEAK_E\NETWORK\SET1–5).
- Eredménytábla a végén (lelövés, vereség).

## Eltérések az eredetitől (javaslat)
- **Simítás:** az eredeti a távoli járművet ≈12 frissítés/s mellett simítás nélkül rakja át (ugrál). Javaslat:
  interpoláció 100 ms-os pufferrel, kapcsolható (Enhanced alatt), alapból be.
- **Megbízható események:** az IPX LAN-on ritkán vesztett csomagot, az interneten gyakoribb. A lelövés, robbanás,
  extra, üzenet sorszámot kap, nyugtázva és ismételve megy; az állapot (pozíció) nem, mert úgyis jön a következő.
- **Csillag topológia:** az eredeti mindenki-mindenkinek küldött. Javaslat: a gazda továbbít (relay), így
  interneten csak a gazdánál kell port-továbbítás. A szabályok (ki dönt a találatról) ugyanazok maradnak.
- A TEN / Mplayer szolgáltatás és a demó-korlát nincs.

## Hálózati réteg
- Saját vékony UDP-réteg (Winsock2 / BSD socket), új függőség nélkül: `src/net/udp.{h,cpp}`.
  Windowson `ws2_32` linkelése; a `xacore`-ba nem kerül (ott nincs SDL / rendszerhívás).
- Port: alapból 27515 (beállítható). Csatlakozás: IP-cím:port, plusz LAN-keresés broadcasttal (a gazda
  másodpercenként hirdeti a játékot, ahogy az eredeti 0x38 üzenete).
- Üzenet: fejléc (mágikus szám, protokollverzió, típus, küldő, sorszám, nyugta), utána a tartalom; kis-endian,
  rögzített méretű mezők. Verzióeltérésnél a csatlakozás udvarias hibaüzenettel elutasítva.
- Üzenettípusok: HELLO / WELCOME / REJECT, LOBBY (beállítások, játékosok, kész jelzés), START, STATE (≈20/s,
  hely, sebesség, szögek, pajzs, fegyver), SHOT, HIT (sebzés a célpontnak), KILL (lelövő, áldozat), EXPLODE (egység
  vagy épület azonosítója), EXTRA (felvétel / újramegjelenés), CHAT, VOICE, LEAVE, PING, END (eredmények).
- Időtúllépés: 4,3 s csend után „kapcsolat megszakadt” jelzés, 21 s után kiesik (mint az eredetiben).
- A világobjektumokra világindexszel hivatkozunk (mindkét gép ugyanazt a pályát tölti be, a sorrend azonos);
  az eredeti pozíció-egyezéssel kereste meg őket.

## Menü
Főmenü > „Hálózati játék” (GFX 200), az eredeti szövegeivel:
- „Új játék” (GFX 204): beállítások (cél, terep, jármű, extrák, ütközés, radar, csapatok), a saját név és szín.
- „Csatlakozás” (GFX 205): elérhető játékok (LAN) + IP-cím megadása.
- Játékosok és csapatok (GFX 206), indítás (GFX 252) a gazdánál.
- „Gyakorlás gépi ellenfelekkel” (port-szöveg): ugyanez a beállítóoldal, a szabad helyekre botok kerülnek
  (nehézség: könnyű / normál / nehéz).
- A mostani „Hálózati pályák (szabad repülés)” megmarad.
A beállítások a profilba kerülnek (`NETNAME`, `NETCOLOR`, `NETPORT`, `NETLAST` = utolsó cím, a játékbeállítások).

## Gépi ellenfél (BotPlayer)
- A saját járműfizikát (Heli / tank) kapja `HeliInput`-tal, mint a játékos.
- Egyszerű állapotgép: célkeresés (legközelebbi ellenfél, rálátás), támadás (fordulás + tüzelés, rakéta
  rálátásnál), visszavonulás a bázisra alacsony pajzsnál, extrák felvétele, újraéledés.
- Útkeresés: a pályán a NET_START és bázispontok közötti egyszerű rács / magasság-tartás a talaj fölött
  (helikopter), tanknál a talaj követése és akadálykerülés sugarakkal.
- Nehézség: reakcióidő, célzási szórás, tüzelési arány. Az `ENM_HELI.DEF` / `ENM_TANK.DEF` értékei (sebzés,
  sebezhetőség) az eredeti szerint a távoli járművekre vonatkoznak; a botoknál is ezeket használjuk.

## Fájlok
- `src/game/netgame.{h,cpp}` (xacore): szabályok, résztvevők, pontszám, újraéledés, bázis, vége; nincs benne hálózat.
- `src/game/bot.{h,cpp}` (xacore): BotPlayer.
- `src/net/udp.{h,cpp}`, `src/net/session.{h,cpp}`, `src/net/protocol.{h,cpp}`: szállítás, lobbi, sorszámok.
- `src/main.cpp`: menüoldalak, a `NetGame` bekötése a játékhurokba (távoli járművek rajzolása a szín szerinti
  NET_ADV sablonnal, HUD, csevegés). A `main.cpp` már nagy; a hálózati HUD és menü külön fájlba kerülhet.

## Ütemezés (mérföldkövek, mindegyik után működő, kipróbálható állapot)
1. **Játékmód offline, buta botokkal**: `NetGame`, kezdőpontok, újraéledés, bázis, lelövésszámláló, idő, vége,
   eredménytábla, hálózati cockpit és pontszámtábla; botok, amelyek csak repülnek és lőnek. Teszt: fej nélküli
   meccs botok ellen (`XA_NETBOTS=3`), a meccs véget ér.
2. **Botok MI-je**: célkeresés, támadás, visszavonulás, extrák, nehézség.
3. **UDP-réteg és lobbi**: csatlakozás IP-vel, LAN-keresés, beállítások, indítás; két példány ugyanazon a gépen
   (127.0.0.1) fej nélkül.
4. **Szinkron**: állapot + interpoláció, lövés, találat, lelövés, robbanás, extrák; megbízható események.
5. **Csevegés, hangüzenetek, kilépés, időtúllépés, eredmények**; utána fordítás (PORT.TXT) és jegyzetek.
Kihagyható / később: megszakadt játék folytatása (NETGAME.DAT), interneten NAT-átjárás (port-továbbítás kell).

## Tesztelés
- Offline: `--netgame ARCTIC --bots 3` fej nélkül, rögzített véletlenmaggal, a meccs vége és a pontszám kiírva.
- Hálózat: két (vagy négy) rejtett példány ugyanazon a gépen, eltérő `XA_SAVEDIR`-rel, `--host` / `--join 127.0.0.1`,
  szkriptelt repüléssel; a napló összeveti a két gép pontszámát és állapotát. Csomagvesztés-szimuláció
  (`XA_NETLOSS=10` %) a megbízható események teszteléséhez.
- A meglévő 24-es láncteszt minden lépés után (a küldetésmód nem sérülhet).

## Kockázatok
- A `main.cpp` játékhurka egyetlen játékosra épül (kamera, HUD, ütközés); a távoli járművek és a botok bekötése
  ott a legtöbb munka.
- A botok viselkedése nincs az eredetiben (ott nem voltak botok), ezért ez saját tervezés.
- Internetes játékhoz a gazdánál port-továbbítás kell; ezt a menüben jelezni kell.

## Állapot
### 1. mérföldkő (2026-12-06): kész, játékban még nem kipróbálva
- `src/game/netgame.{h,cpp}` (szabályok), `src/game/bot.{h,cpp}` (gépi ellenfél), `Combat::participants` /
  `fireAsParticipant` / `onParticipantHit` (a résztvevők gömbként találhatók, a lövés a lövőjét nem találja, a bot
  lövése a világot nem rombolja), a `main.cpp` `netStep` / `netSpawnBot` része.
- Menü: Főmenü > „Hálózati pályák és gyakorlás”: Jármű, Gépi ellenfelek (0 = szabad repülés, 1–3), Cél, Ellenfelek
  szintje; profil: `NETBOTS`, `NETOBJ`, `NETSKILL`. A botok helikopterek a színük NET_ADV_HELI_PLAYER_n modelljével,
  a nevük az eredeti pilóták beceneve (GFX 184–187).
- Szabályok: a saját színű kezdőpontok, újraéledés 200 tick után, a saját bázis tölti a pajzsot, sebzés fele
  (tanknál negyede), lelövés jóváírása az utolsó támadónak (10 s-on belüli találat), vége: lelövéshatár vagy idő,
  eredménytábla (GAME OVER, lelövés, vereség), a HUD-on pontszámtábla pajzssávval, idő, üzenetek, radar, célkör.
- Teszt: `--netgame ARCTIC --bots 3 --objective 1 [--botskill 0..2]`; `XA_NETAUTO=1` a játékost is bot vezeti,
  `XA_NETSEED=n` rögzített véletlen. Fej nélkül: `--fly 0,0,0,0,900 --shot x.bmp` a meccs végéig fut, a konzolra
  kiírja a lelövéseket és a végeredményt (`Net game over after ...`). Mind a négy pályán végigmegy.
- Hiányzik még: hálózati cockpit (HI_NET.RLE), a botok kijelölése rakétához (G/H), tank-botok, a járművek egymással
  ütközése, az extrák beállítása és újramegjelenése, csevegés és hangüzenetek (ezek a 4–5. mérföldkőben).

### 3. mérföldkő (2026-12-06): UDP-réteg, lobbi, szinkron – működik, kétpéldányos teszten végigment
- `src/net/udp.{h,cpp}` (nem blokkoló UDP), `src/net/protocol.{h,cpp}` (12 bájtos fejléc, `OAN1`), `src/net/session.{h,cpp}`
  (gazda/kliens, lobbi, Hello/Welcome/Lobby/Start, a gazda továbbítja a klienscsomagokat, időtúllépés: 300 / 1500 tick).
- Kapcsolók: `--host MAP [--port N] [--players N]`, `--join IP[:port]`. Tesztváltozók: `XA_NETWAIT` (lobbi
  várakozás másodpercben), `XA_NETTANK`.
- Szinkron: minden gép a saját játékosát vezeti, a többi slot távoli helikopter/tank. State 20/s, Shot a lövéseknek,
  Hit a találatnak (megbízható: háromszor küldve, a másolatokat a fogadó eldobja), Kill a lelövésnek.
- A találatot a lövő gépe számolja, és a sérült gép alkalmazza. A lelövést az áldozat gépe mondja ki.
- Teszt: `nettest.ps1` két rejtett példány localhoston, ARCTIC, 237 s. Mindkét gép ugyanazt a végeredményt írta
  (Hotshot 5/3, Viper 2/3, Piecemaker 3/4), a 14 lelövés mindkét naplóban megjelent, hibaüzenet nem volt.
- Nincs még ellenőrizve: a távoli járművek pozíciója és képe játékban, a csomagvesztés, és a négy játékos.
- Hiányzik még: a hálózati cockpit (HI_NET.RLE), a botok rakétacélzása (G/H), a tank-botok, a járművek ütközése,
  az extrák beállítása és újramegjelenése, csevegés, eredmények szinkronja. Ezek a 4–5. mérföldkőben.

### 4–5. mérföldkő (2026-12-06): a többi funkció – kész, fej nélkül tesztelve, játékban még nem kipróbálva
- Kijelölés (G/H) a többi járműre is (`lockedTarget = -100 - slot`); a rakéta rájuk is célra tart, a gépágyú a
  kijelölt járműre céloz, előretartási pont a jármű sebességéből. Lelövéskor a kijelölés megszűnik.
- Extrák: beállítás (Nincs / Energia nélkül / Mind, `NETEXTRAS`, `--extras`), a felvett extra minden gépen eltűnik
  (`Extra` üzenet, azonos hely és fajta), és `(6 − játékosok) · 600` tick múlva újra megjelenik.
- Ütközés a járművek között (beállítás: `NETCOLLIDE`, `--collision`): egyszerű szétlökés 8 egységen belül. Az eredeti
  pontos hatása nem ismert.
- Eredmények: a gazda a végén elküldi a végső táblát (`Results`), a kliensek átveszik.
- Hálózati cockpit: `HI_NET.RLE`, a pontszám és az idő a bal alsó panelen nem látszik.
- Csevegés: F9 (Enter küld, Esc elvet, legfeljebb 37 karakter), az üzenet 8 s-ig látszik. Hangüzenetek: Alt+1–5
  (SOS, visszavonulás, lelövés után, fenyegetés, provokáció), a saját lelövéskor magától a 6-os. A hangkészlet a slot
  szerinti (SET1–4), mert az eredeti menüválasztás nincs visszafejtve.
- Tank-botok: „Ellenfelek járműve”: Helikopter / Tank / Vegyes (`NETBOTVEH`, `--botvehicle`). A tank a talajon
  halad, akadálynál tolat és fordul, lelövéskor azonnal felrobban.
- Teszt: gyakorlás 3 vegyes bottal, ARCTIC: végigment, a naplóban lelövések, extrafelvételek és hangüzenetek vannak.
  A naplóban nincs jelölve, melyik lelövés tankot ért, és az extrák újramegjelenése sincs külön naplózva, ezért
  ezek még nincsenek igazolva. Kétpéldányos meccs (2 bot, tank/heli vegyes) 273 s-ig futott, eredmény mindkét gépen
  egyezett. A botok neve azonos volt az emberi játékoséval; ez javítva (a már foglalt pilótanevek kimaradnak).
- Nincs még: LAN-keresés, menüből indítható hálózati játék (lobbi-oldal), csapatjáték, csomagvesztés-teszt.
