OpenAssault translations
========================

Every folder here is one language (HU = Hungarian). English is the original game text and needs no folder.

Making a new translation
------------------------
1. Run from a command prompt, in the folder of openassault.exe:

       openassault.exe --export-lang DE

   (DE = the code of your language). This writes lang\DE\ with the original English texts read from your
   Extreme Assault game data, and never overwrites an existing folder.
2. Translate the texts (UTF-8, any text editor):
   - DATA\MENU\TEXT\GFX.CHR            menus
   - DATA\GLOBAL\TEXT\INGAME.CHR       in-game messages
   - DATA\LEVELnn\MISSIONS\MISSION.CHR briefings, mission goals and messages of the six areas
     Change only the text inside [n]{...}; keep the numbers and the braces. Entries you delete stay English.
     Lines starting with ; are comments. Mission ticker texts must stay below 128 characters.
   - PORT.TXT   the texts OpenAssault added: "English text = translation", translate the right side only.
                @name is the language name shown in the menu.
3. Choose the language in Options > Language.

The fonts are the game's own (code page 850 plus the Hungarian letters), so letters outside them show as '?'.
Speech and the labels drawn into the graphics (e.g. the HUD "SCORE") stay English.
Developers can check a translation with: py tools\langcheck.py DE
