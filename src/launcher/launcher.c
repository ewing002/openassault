/* OpenAssault's launcher, part of openassault.exe: started without arguments it shows this window (lui.c, shared by all the ports),
 * Play starts the exe again with --play. The settings are the game's own file, SAVEGAME\OPENASSAULT.CFG (section [openassault]):
 * the keys are the game's (src/game/profile.cpp), every change is written at once.
 * Every text is English here and looked up in lang\<code>.txt when it is drawn (lang.c). */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lui.h"
#include "lang.h"

#define COUNT(a) (int)(sizeof(a) / sizeof((a)[0]))
#define VERSION "1.6.0"                                  /* the same as VER in android/tools/build.py */

static char dir[MAX_PATH], self[MAX_PATH], ini[MAX_PATH], scene[MAX_PATH], logo[MAX_PATH], langs[MAX_PATH], game_dir[MAX_PATH];
static HANDLE bench_proc;
static int game_ok, tuning;
static char status_text[600];

static int exists(const char *f) { return GetFileAttributesA(f) != INVALID_FILE_ATTRIBUTES; }
static int is_dir(const char *f) { DWORD a = GetFileAttributesA(f); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
static void join(char *out, const char *a, const char *b) { snprintf(out, MAX_PATH, "%.*s%s", (int)(MAX_PATH - 1 - strlen(b)), a, b); }
static void parent(char *d)                              /* "C:\a\b\" -> "C:\a\"; "C:\" -> "" */
{
    size_t n = strlen(d);
    if (n <= 3) { d[0] = 0; return; }                    /* the root of a drive: nothing above it */
    if (d[n - 1] == '\\') d[--n] = 0;
    char *s = strrchr(d, '\\');
    if (s && s - d >= 2) s[1] = 0; else d[0] = 0;
}

/* ------------------------------------------------------------------ the game's files
 * The game looks for DATA upwards from the exe (src/core/fs.cpp). A copy elsewhere (D:\ai\compiled\...) names the game in
 * SAVEGAME\LAUNCHER.CFG GAMEDIR= (written by tools/deploy.py); it is passed with --game. */
static int has_game(const char *d)
{
    char f[MAX_PATH];
    snprintf(f, sizeof f, "%.240sDATA\\LEVEL01\\OBJECT.TYP", d);
    return exists(f);
}
static void find_game(void)
{
    char d[MAX_PATH], f[MAX_PATH], line[MAX_PATH + 20];
    game_dir[0] = 0;
    for (snprintf(d, sizeof d, "%s", dir); d[0]; parent(d))
        if (has_game(d)) { snprintf(game_dir, sizeof game_dir, "%s", d); break; }
    join(f, dir, "SAVEGAME\\LAUNCHER.CFG");
    FILE *c = game_dir[0] ? NULL : fopen(f, "r");
    while (c && fgets(line, sizeof line, c)) {
        line[strcspn(line, "\r\n")] = 0;
        if (_strnicmp(line, "GAMEDIR=", 8) || !line[8]) continue;
        snprintf(d, sizeof d, "%.*s%s", MAX_PATH - 2, line + 8, line[strlen(line) - 1] == '\\' ? "" : "\\");
        if (has_game(d)) snprintf(game_dir, sizeof game_dir, "%s", d);
    }
    if (c) fclose(c);
    game_ok = game_dir[0] != 0;
}

static int ready(void) { return game_ok && !bench_proc; }
static int idle(void) { return !bench_proc; }
static const char *status(void)
{
    if (status_text[0]) return status_text;
    return game_ok ? "Ready for take-off" : "The game's files are missing: import them from your Extreme Assault";
}
static const char *files_note(void)
{
    static char t[MAX_PATH + 200];
    if (!game_ok) return "Choose your own Extreme Assault folder (the one with DATA and DATA.SFX), or a ZIP of it.";
    snprintf(t, sizeof t, "%s: %s", T("The game's files are here"), game_dir);
    return t;
}

/* ------------------------------------------------------------------ starting openassault.exe again */
static HANDLE launch(const char *options)
{
    char cmd[3 * MAX_PATH + 64], g[MAX_PATH];
    snprintf(g, sizeof g, "%s", game_dir);
    if (g[0] && g[strlen(g) - 1] == '\\') g[strlen(g) - 1] = 0;            /* a trailing backslash would escape the quote */
    snprintf(cmd, sizeof cmd, "\"%s\" %s --game \"%s\"", self, options, g);
    STARTUPINFOA si = { sizeof si };
    PROCESS_INFORMATION pi;
    if (!CreateProcessA(self, cmd, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        lui_ask("The game could not be started.", MB_ICONERROR);
        return NULL;
    }
    CloseHandle(pi.hThread);
    return pi.hProcess;
}
static void play(void)
{
    HANDLE p = launch("--play");
    if (p) { CloseHandle(p); lui_close(); }
}

/* ------------------------------------------------------------------ importing the game's files
 * From a folder (any depth up to 3 below the chosen one) or a ZIP (Windows' own tar.exe unpacks it). Only what the game reads is
 * copied: DATA, DATA.SFX, MUSIC, HDTEX, INIT.CFG, into the exe's folder. */
static const char *const wanted[] = { "DATA", "DATA.SFX", "MUSIC", "HDTEX", "INIT.CFG" };
static int copied, failed;
static void copy_tree(const char *from, const char *to)
{
    char p[MAX_PATH], q[MAX_PATH];
    WIN32_FIND_DATAA fd;
    CreateDirectoryA(to, NULL);
    snprintf(p, sizeof p, "%.250s\\*", from);
    HANDLE h = FindFirstFileA(p, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..") || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        snprintf(p, sizeof p, "%.200s\\%.50s", from, fd.cFileName);
        snprintf(q, sizeof q, "%.200s\\%.50s", to, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) copy_tree(p, q);
        else if (CopyFileA(p, q, FALSE)) copied++; else failed++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}
static int import_from(const char *folder, int depth)       /* 1: found and copied */
{
    char p[MAX_PATH], q[MAX_PATH];
    snprintf(p, sizeof p, "%.240s\\", folder);
    if (has_game(p)) {
        for (int i = 0; i < COUNT(wanted); i++) {
            snprintf(p, sizeof p, "%.200s\\%s", folder, wanted[i]);
            join(q, dir, wanted[i]);
            if (is_dir(p)) copy_tree(p, q);
            else if (exists(p)) { if (CopyFileA(p, q, FALSE)) copied++; else failed++; }
        }
        return 1;
    }
    if (depth >= 3) return 0;
    WIN32_FIND_DATAA fd;
    snprintf(p, sizeof p, "%.250s\\*", folder);
    HANDLE h = FindFirstFileA(p, &fd);
    int found = 0;
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.' || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        snprintf(p, sizeof p, "%.200s\\%.50s", folder, fd.cFileName);
        found = import_from(p, depth + 1);
    } while (!found && FindNextFileA(h, &fd));
    FindClose(h);
    return found;
}
static void remove_tree(const char *folder)
{
    char p[MAX_PATH];
    WIN32_FIND_DATAA fd;
    snprintf(p, sizeof p, "%.250s\\*", folder);
    HANDLE h = FindFirstFileA(p, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")) continue;
            snprintf(p, sizeof p, "%.200s\\%.50s", folder, fd.cFileName);
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) remove_tree(p);
            else DeleteFileA(p);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    RemoveDirectoryA(folder);
}
static void import_done(int found)
{
    find_game();
    if (!found) snprintf(status_text, sizeof status_text, "%s", T("Extreme Assault was not found there (a folder with DATA and DATA.SFX in it)."));
    else if (failed) snprintf(status_text, sizeof status_text, "%s (%d)", T("Some files could not be copied"), failed);
    else snprintf(status_text, sizeof status_text, "%s (%d)", T("The game's files were imported"), copied);
    lui_redraw();
    if ((!found || failed) && !getenv("OA_LAUNCHER_TEST")) lui_ask(status_text, MB_ICONERROR);
}
static int import_path(const char *path)                    /* a folder or a .zip; tests: openassault.exe --import <path> */
{
    copied = failed = 0;
    const char *dot = strrchr(path, '.');
    int found = 0;
    HCURSOR old = SetCursor(LoadCursor(NULL, IDC_WAIT));
    if (dot && !_stricmp(dot, ".zip")) {
        char tmp[MAX_PATH], sys[MAX_PATH], cmd[4 * MAX_PATH];
        GetTempPathA(sizeof sys, sys);
        snprintf(tmp, sizeof tmp, "%.200soa_import_%lu", sys, GetCurrentProcessId());
        CreateDirectoryA(tmp, NULL);
        GetSystemDirectoryA(sys, sizeof sys);
        snprintf(cmd, sizeof cmd, "\"%s\\tar.exe\" -xf \"%s\" -C \"%s\"", sys, path, tmp);
        STARTUPINFOA si = { sizeof si };
        PROCESS_INFORMATION pi;
        if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, tmp, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 600000);
            CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
        }
        found = import_from(tmp, 0);
        remove_tree(tmp);
    } else found = import_from(path, 0);
    SetCursor(old);
    import_done(found);
    return found && !failed;
}
static void import_folder(void)
{
    lui_stop_countdown();
    BROWSEINFOA b = { 0 };
    char name[MAX_PATH], path[MAX_PATH];
    b.hwndOwner = lui_window(); b.pszDisplayName = name; b.lpszTitle = T("Your Extreme Assault folder (with DATA and DATA.SFX)");
    b.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    LPITEMIDLIST l = SHBrowseForFolderA(&b);
    if (!l) return;
    int ok = SHGetPathFromIDListA(l, path);
    CoTaskMemFree(l);
    if (ok) import_path(path);
}
static void import_zip(void)
{
    char file[MAX_PATH] = "";
    lui_stop_countdown();
    OPENFILENAMEA o = { sizeof o };
    o.hwndOwner = lui_window();
    o.lpstrFilter = "ZIP (*.zip)\0*.zip\0";
    o.lpstrFile = file; o.nMaxFile = sizeof file;
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameA(&o)) import_path(file);
}

/* ------------------------------------------------------------------ textures: exported as PNG, edited copies go to HDTEX */
static void open_folder(const char *f) { CreateDirectoryA(f, NULL); ShellExecuteA(lui_window(), "open", f, NULL, NULL, SW_SHOWNORMAL); }
static int has_game_ready(void) { return ready(); }
static void export_textures(void)
{
    char o[MAX_PATH + 20], t[MAX_PATH];
    if (!ready()) return;
    lui_stop_countdown();
    join(t, dir, "textures");
    snprintf(o, sizeof o, "--extract \"%s\"", t);
    if ((bench_proc = launch(o))) snprintf(status_text, sizeof status_text, "%s", T("Exporting the textures ..."));
    lui_redraw();
}
static void open_textures(void) { char f[MAX_PATH]; join(f, dir, "textures"); open_folder(f); }
static void open_hd(void) { char f[MAX_PATH]; join(f, game_dir[0] ? game_dir : dir, "HDTEX"); open_folder(f); }

/* ------------------------------------------------------------------ benchmark and tuning (main.cpp --benchmark / --tune) */
static char bench_last[300];
static void read_bench(void)
{
    char f[MAX_PATH], line[300];
    join(f, dir, "benchmark.txt");
    FILE *b = fopen(f, "r");
    if (!b) return;
    while (fgets(line, sizeof line, b)) { line[strcspn(line, "\r\n")] = 0; if (line[0]) strcpy(bench_last, line); }
    fclose(b);
}
static const char *bench_note(void)
{
    static char t[400];
    if (!bench_last[0]) return "The benchmark has not been run yet";
    snprintf(t, sizeof t, "%s: %s", T("Last benchmark"), bench_last);
    return t;
}
static void benchmark(void)
{
    if (!ready()) return;
    lui_stop_countdown();
    if ((bench_proc = launch("--benchmark"))) snprintf(status_text, sizeof status_text, "%s", T("Benchmark is running ..."));
    lui_redraw();
}
static void tune(void)
{
    char o[40];
    if (!ready()) return;
    lui_stop_countdown();
    snprintf(o, sizeof o, "--tune %d", lui_get("TARGETFPS", 60));
    if ((bench_proc = launch(o))) { tuning = 1; snprintf(status_text, sizeof status_text, "%s", T("Measuring the settings ...")); }
    lui_redraw();
}
static void tune_result(void)
{
    char f[MAX_PATH], line[400];
    tuning = 0;
    join(f, dir, "tune.txt");
    FILE *t = fopen(f, "r");
    if (!t) return;
    if (fgets(line, sizeof line, t)) {                       /* "1 <text>" reached / "0 <text>" the fastest */
        line[strcspn(line, "\r\n")] = 0;
        snprintf(status_text, sizeof status_text, "%s: %s", T(line[0] == '1' ? "Set" : "The target cannot be reached; the fastest is set"), line + 2);
    }
    fclose(t);
    DeleteFileA(f);
}
static void open_shots(void) { char f[MAX_PATH]; join(f, dir, "screenshots"); open_folder(f); }
static void open_manual(void)
{
    char f[MAX_PATH];
    join(f, dir, "manual.html");
    lui_stop_countdown();
    ShellExecuteA(lui_window(), "open", f, NULL, NULL, SW_SHOWNORMAL);
}

static void timer(void)
{
    if (bench_proc && WaitForSingleObject(bench_proc, 0) == WAIT_OBJECT_0) {
        CloseHandle(bench_proc); bench_proc = NULL;
        status_text[0] = 0;
        if (tuning) tune_result(); else read_bench();
        lui_redraw();
    }
}

/* ------------------------------------------------------------------ language: lang\<code>.txt (launcher), lang\game\<code>.txt (the port's
 * texts in the game) and lang\<CODE>\DATA\... (the original's text tables by number, see lang\README.TXT). LANGUAGE=<code>, empty = the
 * system's. */
#define MAXLANG 40
static char lang_code[MAXLANG][16] = { "", "en" }, lang_text[MAXLANG][64] = { "System language", "English" };
static const char *lang_names[MAXLANG] = { lang_text[0], lang_text[1] };
static int nlang = 2;
static void find_in(const char *folder)
{
    char pat[MAX_PATH], line[300], code[16];
    WIN32_FIND_DATAA fd;
    join(pat, folder, "\\*.txt");
    HANDLE h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        char *dot = strrchr(fd.cFileName, '.');
        int k = 0;
        if (!dot || dot - fd.cFileName > 12 || nlang >= MAXLANG) continue;
        snprintf(code, sizeof code, "%.*s", (int)(dot - fd.cFileName), fd.cFileName);
        _strlwr(code);
        while (k < nlang && strcmp(lang_code[k], code)) k++;
        if (k < nlang || !strcmp(code, "template") || !strcmp(code, "readme")) continue;
        strcpy(lang_code[nlang], code);
        snprintf(lang_text[nlang], sizeof lang_text[0], "%s", code);
        snprintf(pat, sizeof pat, "%.200s\\%.50s", folder, fd.cFileName);
        FILE *f = fopen(pat, "rb");
        while (f && fgets(line, sizeof line, f)) {           /* its own name: the line  language => Magyar */
            char *to = strstr(line, "=>"), *s = line;
            if (!strncmp(s, "\xEF\xBB\xBF", 3)) s += 3;
            if (strncmp(s, "language", 8) || !to) continue;
            to += 2 + strspn(to + 2, " \t");
            to[strcspn(to, "\r\n")] = 0;
            if (*to) snprintf(lang_text[nlang], sizeof lang_text[0], "%.60s", to);
            break;
        }
        if (f) fclose(f);
        lang_names[nlang] = lang_text[nlang];
        nlang++;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}
static lui_item language[6];
static void find_languages(void)
{
    char g[MAX_PATH];
    join(g, langs, "\\game");
    nlang = 2;
    find_in(langs); find_in(g);
    language[0].n = nlang;
}
static int get_language(void)
{
    char c[16];
    lui_get_str("LANGUAGE", "", c, sizeof c);
    _strlwr(c);
    for (int i = 0; i < nlang; i++) if (!strcmp(c, lang_code[i])) return i;
    return 0;
}
static int game_template(const char *file);
static void ensure_game_texts(const char *code)              /* lang\game\<code>.txt for the language in use, if it is not there */
{
    char d[MAX_PATH], f[MAX_PATH];
    if (!*code || !strcmp(code, "system")) code = lang_system();
    if (!strcmp(code, "en") || strlen(code) > 12 || strpbrk(code, "/\\:.")) return;
    snprintf(d, sizeof d, "%.200s\\game", langs);
    CreateDirectoryA(langs, NULL); CreateDirectoryA(d, NULL);
    snprintf(f, sizeof f, "%.200s\\%s.txt", d, code);
    if (!exists(f)) game_template(f);
}
static void set_language(int i)
{
    lui_set_str("LANGUAGE", lang_code[i]);
    ensure_game_texts(lang_code[i]);
    lang_load(langs, lang_code[i]);
    status_text[0] = 0;
    lui_redraw();
}

/* ---- translating: save the texts, load a translated file. The game's texts are the port's own (menu lines, messages); the original's text
 * tables are numbered files: openassault.exe --export-lang <CODE> writes them from the player's own game (lang\README.TXT). */
#define NMORE 31
static const char *const more_texts[NMORE];
static const int nmore;
extern const char *const *oa_game_texts(int *n);          /* src/core/lang.cpp: the port's own texts in the game */
static int game_template(const char *file)
{
    FILE *f = fopen(file, "wb");
    if (!f) return 1;
    fprintf(f, "# texts: game\r\n# Write the translations after the arrows, save it as UTF-8, name it after the language (de-game.txt, fr-game.txt ...)\r\n"
               "# and load it with the launcher's button. A line without a translation stays English.\r\n"
               "# The original game's own texts (briefings, menus) are numbered tables: see lang\\README.TXT (openassault.exe --export-lang DE).\r\nlanguage => \r\n\r\n");
    int ngame = 0;
    const char *const *game_texts = oa_game_texts(&ngame);
    for (int i = 0; i < ngame; i++) fprintf(f, "%s => %s\r\n", game_texts[i], strcmp(T(game_texts[i]), game_texts[i]) ? T(game_texts[i]) : "");
    fclose(f);
    return 0;
}
static void save_texts(int game)
{
    char file[MAX_PATH];
    snprintf(file, sizeof file, game ? "xx-game.txt" : "xx-launcher.txt");
    OPENFILENAMEA o = { sizeof o };
    lui_stop_countdown();
    o.hwndOwner = lui_window();
    o.lpstrFilter = "*.txt\0*.txt\0";
    o.lpstrFile = file; o.nMaxFile = sizeof file; o.lpstrDefExt = "txt";
    o.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetSaveFileNameA(&o)) return;
    int bad = game ? game_template(file) : lui_template(file, more_texts, nmore);
    lui_ask(bad ? "The file could not be saved." : "The texts were saved.", bad ? MB_ICONERROR : MB_ICONINFORMATION);
}
static const struct { const char *code, *name; } known[] = {   /* every ISO 639-1 language, by name */
    { "ab", "Abkhazian" }, { "aa", "Afar" }, { "af", "Afrikaans" }, { "ak", "Akan" }, { "sq", "Albanian" },
    { "am", "Amharic" }, { "ar", "Arabic" }, { "an", "Aragonese" }, { "as", "Assamese" }, { "av", "Avaric" },
    { "ay", "Aymara" }, { "az", "Azerbaijani" }, { "bm", "Bambara" }, { "ba", "Bashkir" }, { "eu", "Basque" },
    { "be", "Belarusian" }, { "bn", "Bengali" }, { "bh", "Bihari" }, { "bi", "Bislama" }, { "bs", "Bosnian" },
    { "br", "Breton" }, { "bg", "Bulgarian" }, { "my", "Burmese" }, { "ca", "Catalan" }, { "ch", "Chamorro" },
    { "ce", "Chechen" }, { "ny", "Chichewa" }, { "zh", "Chinese" }, { "cu", "Church Slavic" }, { "cv", "Chuvash" },
    { "kw", "Cornish" }, { "co", "Corsican" }, { "cr", "Cree" }, { "hr", "Croatian" }, { "cs", "Czech" },
    { "da", "Danish" }, { "dv", "Divehi" }, { "nl", "Dutch" }, { "dz", "Dzongkha" }, { "eo", "Esperanto" },
    { "et", "Estonian" }, { "ee", "Ewe" }, { "fo", "Faroese" }, { "fj", "Fijian" }, { "fi", "Finnish" },
    { "fr", "French" }, { "ff", "Fulah" }, { "gl", "Galician" }, { "lg", "Ganda" }, { "ka", "Georgian" },
    { "de", "German" }, { "el", "Greek" }, { "gn", "Guarani" }, { "gu", "Gujarati" }, { "ht", "Haitian Creole" },
    { "ha", "Hausa" }, { "he", "Hebrew" }, { "hi", "Hindi" }, { "ho", "Hiri Motu" }, { "hu", "Hungarian" },
    { "is", "Icelandic" }, { "io", "Ido" }, { "ig", "Igbo" }, { "id", "Indonesian" }, { "ia", "Interlingua" },
    { "ie", "Interlingue" }, { "iu", "Inuktitut" }, { "ik", "Inupiaq" }, { "ga", "Irish" }, { "it", "Italian" },
    { "ja", "Japanese" }, { "jv", "Javanese" }, { "kl", "Kalaallisut" }, { "kn", "Kannada" }, { "kr", "Kanuri" },
    { "ks", "Kashmiri" }, { "kk", "Kazakh" }, { "km", "Khmer" }, { "ki", "Kikuyu" }, { "rw", "Kinyarwanda" },
    { "rn", "Kirundi" }, { "kv", "Komi" }, { "kg", "Kongo" }, { "ko", "Korean" }, { "kj", "Kuanyama" },
    { "ku", "Kurdish" }, { "ky", "Kyrgyz" }, { "lo", "Lao" }, { "la", "Latin" }, { "lv", "Latvian" },
    { "li", "Limburgish" }, { "ln", "Lingala" }, { "lt", "Lithuanian" }, { "lu", "Luba-Katanga" }, { "lb", "Luxembourgish" },
    { "mk", "Macedonian" }, { "mg", "Malagasy" }, { "ms", "Malay" }, { "ml", "Malayalam" }, { "mt", "Maltese" },
    { "gv", "Manx" }, { "mi", "Maori" }, { "mr", "Marathi" }, { "mh", "Marshallese" }, { "mn", "Mongolian" },
    { "na", "Nauru" }, { "nv", "Navajo" }, { "ng", "Ndonga" }, { "ne", "Nepali" }, { "nd", "North Ndebele" },
    { "se", "Northern Sami" }, { "no", "Norwegian" }, { "nb", "Norwegian Bokmal" }, { "nn", "Norwegian Nynorsk" }, { "oc", "Occitan" },
    { "or", "Odia" }, { "oj", "Ojibwa" }, { "om", "Oromo" }, { "os", "Ossetian" }, { "pi", "Pali" },
    { "ps", "Pashto" }, { "fa", "Persian" }, { "pl", "Polish" }, { "pt", "Portuguese" }, { "pa", "Punjabi" },
    { "qu", "Quechua" }, { "ro", "Romanian" }, { "rm", "Romansh" }, { "ru", "Russian" }, { "sm", "Samoan" },
    { "sg", "Sango" }, { "sa", "Sanskrit" }, { "sc", "Sardinian" }, { "gd", "Scottish Gaelic" }, { "sr", "Serbian" },
    { "sn", "Shona" }, { "ii", "Sichuan Yi" }, { "sd", "Sindhi" }, { "si", "Sinhala" }, { "sk", "Slovak" },
    { "sl", "Slovenian" }, { "so", "Somali" }, { "nr", "South Ndebele" }, { "st", "Southern Sotho" }, { "es", "Spanish" },
    { "su", "Sundanese" }, { "sw", "Swahili" }, { "ss", "Swati" }, { "sv", "Swedish" }, { "tl", "Tagalog" },
    { "ty", "Tahitian" }, { "tg", "Tajik" }, { "ta", "Tamil" }, { "tt", "Tatar" }, { "te", "Telugu" },
    { "th", "Thai" }, { "bo", "Tibetan" }, { "ti", "Tigrinya" }, { "to", "Tongan" }, { "ts", "Tsonga" },
    { "tn", "Tswana" }, { "tr", "Turkish" }, { "tk", "Turkmen" }, { "tw", "Twi" }, { "uk", "Ukrainian" },
    { "ur", "Urdu" }, { "ug", "Uyghur" }, { "uz", "Uzbek" }, { "ve", "Venda" }, { "vi", "Vietnamese" },
    { "vo", "Volapuk" }, { "wa", "Walloon" }, { "cy", "Welsh" }, { "fy", "Western Frisian" }, { "wo", "Wolof" },
    { "xh", "Xhosa" }, { "yi", "Yiddish" }, { "yo", "Yoruba" }, { "za", "Zhuang" }, { "zu", "Zulu" } };
#define NKNOWN (int)(sizeof known / sizeof known[0])
static char add_text[NKNOWN + 2][80];
static const char *add_names[NKNOWN + 2];
static void name_in(const char *file, const char *name)      /* "language => " becomes "language => Name" */
{
    static char b[200000];
    FILE *f = fopen(file, "rb");
    size_t n = f ? fread(b, 1, sizeof b - 200, f) : 0, k;
    if (f) fclose(f);
    b[n] = 0;
    char *p = strstr(b, "language => \r\n");
    if (!p) return;
    k = strlen(name);
    memmove(p + 12 + k, p + 12, strlen(p + 12) + 1);
    memcpy(p + 12, name, k);
    if ((f = fopen(file, "wb"))) { fputs(b, f); fclose(f); }
}
static void add_language(int i)
{
    if (i < 1) return;
    const char *code = i == 1 ? lang_system() : known[i - 2].code, *name = code;
    char f[MAX_PATH], g[MAX_PATH];
    for (int k = 0; k < NKNOWN; k++) if (!strcmp(known[k].code, code)) name = known[k].name;
    if (!strcmp(code, "en")) return;
    {
        char q[200];
        snprintf(q, sizeof q, "%s: %s (%s)?", T("Add this language and switch to it"), name, code);
        if (lui_ask(q, MB_YESNO | MB_ICONQUESTION) != IDYES) return;
    }
    snprintf(f, sizeof f, "%.200s\\%s.txt", langs, code);
    snprintf(g, sizeof g, "%.200s\\game\\%s.txt", langs, code);
    CreateDirectoryA(langs, NULL);
    snprintf(add_text[0], sizeof add_text[0], "%.70s\\game", langs);
    CreateDirectoryA(add_text[0], NULL);
    if (!exists(f)) { lui_template(f, more_texts, nmore); name_in(f, name); }
    if (!exists(g)) { game_template(g); name_in(g, name); }
    find_languages();
    for (int k = 0; k < nlang; k++) if (!strcmp(lang_code[k], code)) set_language(k);
    snprintf(status_text, sizeof status_text, "%s: %s", T("Language added; its files are in the lang folder"), name);
    snprintf(add_text[0], sizeof add_text[0], "%s", "Choose ...");
    lui_redraw();
}
static void fill_add_names(void)
{
    const char *sys = lang_system(), *sn = sys;
    for (int k = 0; k < NKNOWN; k++) if (!strcmp(known[k].code, sys)) sn = known[k].name;
    snprintf(add_text[0], sizeof add_text[0], "%s", "Choose ...");
    snprintf(add_text[1], sizeof add_text[1], "%s (%s)", sn, sys);
    for (int k = 0; k < NKNOWN; k++) snprintf(add_text[k + 2], sizeof add_text[0], "%s (%s)", known[k].name, known[k].code);
    for (int k = 0; k < NKNOWN + 2; k++) add_names[k] = add_text[k];
}
static int add_get(void) { return 0; }
static void save_launcher_texts(void) { save_texts(0); }
static void save_game_texts(void) { save_texts(1); }
static int import_texts(const char *file)                    /* de-launcher.txt / de-game.txt; which of the two it is says its first line */
{
    static char b[400000];
    char code[16], to[MAX_PATH], *t;
    const char *name = file;
    for (const char *p = file; *p; p++) if (*p == '\\' || *p == '/') name = p + 1;
    size_t c = strspn(name, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"), n;
    if (c < 2 || c > 3 || !strncmp(name, "xx", 2)) return 0;
    snprintf(code, sizeof code, "%.*s", (int)c, name);
    _strlwr(code);
    FILE *f = fopen(file, "rb");
    if (!f) return 0;
    n = fread(b, 1, sizeof b - 1, f);
    b[n] = 0;
    fclose(f);
    if (!strstr(b, "=>")) return 0;
    t = strstr(b, "texts:");
    int game = t ? !strncmp(t + 6, " game", 5) : strstr(name, "game") != NULL;
    CreateDirectoryA(langs, NULL);
    snprintf(to, sizeof to, "%.200s\\game", langs);
    CreateDirectoryA(to, NULL);
    snprintf(to, sizeof to, "%.200s%s\\%s.txt", langs, game ? "\\game" : "", code);
    if (!CopyFileA(file, to, FALSE)) return 0;
    find_languages();
    for (int i = 0; i < nlang; i++) if (!strcmp(lang_code[i], code)) set_language(i);
    return 1;
}
static void load_texts(void)
{
    char file[MAX_PATH] = "";
    OPENFILENAMEA o = { sizeof o };
    lui_stop_countdown();
    o.hwndOwner = lui_window();
    o.lpstrFilter = "*.txt\0*.txt\0";
    o.lpstrFile = file; o.nMaxFile = sizeof file;
    o.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameA(&o)) return;
    int ok = import_texts(file);
    lui_ask(ok ? "The translation was loaded." : "This is not a translation. The name of the file has to start with the code of the language (de-launcher.txt, de-game.txt).", ok ? MB_ICONINFORMATION : MB_ICONERROR);
}

/* ------------------------------------------------------------------ settings (the keys of profile.cpp) */
static int is_window(void) { return !lui_get("FULLSCREEN", 0); }
static int is_full(void) { return lui_get("FULLSCREEN", 0); }
static int has_music(void) { return lui_get("MUSIC", 1); }
static int enhanced(void) { return lui_get("ENERGYANIM", 0); }
static int cheats(void) { return lui_get("CHEATMENU", 0); }

/* WINDOWSIZE=WxH and FULLSCREENSIZE=WxH (0x0 = the desktop's) */
static int fsw[64], fsh[64], nfs = 1;
static char mode_text[64][40];
static const char *mode_names[64];
static const int win_w[] = { 960, 1280, 1366, 1600, 1920, 2560 }, win_h[] = { 540, 720, 768, 900, 1080, 1440 };
static const char *const win_names[] = { "960 x 540", "1280 x 720", "1366 x 768", "1600 x 900", "1920 x 1080", "2560 x 1440" };
static void get_wh(const char *key, int *w, int *h) { char v[40]; lui_get_str(key, "", v, sizeof v); *w = *h = 0; sscanf(v, "%dx%d", w, h); }
static void set_wh(const char *key, int w, int h) { char v[40]; snprintf(v, sizeof v, "%dx%d", w, h); lui_set_str(key, v); }
static int get_mode(void) { int w, h; get_wh("FULLSCREENSIZE", &w, &h); for (int i = 1; i < nfs; i++) if (fsw[i] == w && fsh[i] == h) return i; return 0; }
static void set_mode(int i) { set_wh("FULLSCREENSIZE", fsw[i], fsh[i]); }
static int get_win(void) { int w, h; get_wh("WINDOWSIZE", &w, &h); if (!w) w = 1280; for (int i = 0; i < COUNT(win_w); i++) if (win_w[i] == w) return i; return 1; }
static void set_win(int i) { set_wh("WINDOWSIZE", win_w[i], win_h[i]); }
static void fill_modes(void)
{
    DEVMODEA dm = { .dmSize = sizeof dm };
    for (int i = 0; EnumDisplaySettingsA(NULL, i, &dm) && nfs < 64; i++) {
        if (dm.dmPelsWidth < 640 || dm.dmPelsHeight < 480 || dm.dmBitsPerPel < 24) continue;
        int at = 1, dup = 0;
        for (; at < nfs; at++) {
            if (fsw[at] == (int)dm.dmPelsWidth && fsh[at] == (int)dm.dmPelsHeight) { dup = 1; break; }
            if (fsw[at] > (int)dm.dmPelsWidth || (fsw[at] == (int)dm.dmPelsWidth && fsh[at] > (int)dm.dmPelsHeight)) break;
        }
        if (dup) continue;
        memmove(&fsw[at + 1], &fsw[at], (nfs - at) * sizeof(int)); memmove(&fsh[at + 1], &fsh[at], (nfs - at) * sizeof(int));
        fsw[at] = (int)dm.dmPelsWidth; fsh[at] = (int)dm.dmPelsHeight; nfs++;
    }
    for (int i = 0; i < nfs; i++) {
        snprintf(mode_text[i], sizeof mode_text[i], i ? "%d x %d" : "Desktop resolution", fsw[i], fsh[i]);
        mode_names[i] = mode_text[i];
    }
}

/* every addition to the original switched off: HD textures, the Enhanced options, FPS, cheats (the view distance back to the original's) */
static void original(void)
{
    static const struct { const char *key; int v; } off[] = {
        { "HDTEXTURES", 0 }, { "ENERGYANIM", 0 }, { "ENH_BARRIER", 0 }, { "ENH_WATER", 0 }, { "ENH_HOSTAGES", 0 }, { "ENH_SKY", 0 }, { "ENH_SEAMS", 0 },
        { "ENH_SAVEALL", 0 }, { "ENH_NOEXTRALOCK", 0 }, { "FPS", 0 }, { "CHEATMENU", 0 }, { "INFHEALTH", 0 }, { "INFAMMO", 0 }, { "VIEWDISTANCE", 100 } };
    for (int i = 0; i < COUNT(off); i++) lui_set(off[i].key, off[i].v);
    lui_stop_countdown();
    snprintf(status_text, sizeof status_text, "%s", T("Original settings: every addition is switched off"));
    lui_redraw();
}
static void reset_all(void)
{
    lui_stop_countdown();
    if (lui_ask("Set everything back to its default, the keys and controller buttons too?", MB_YESNO | MB_ICONQUESTION) == IDYES) lui_reset();
}

static const char *const window_full[] = { "Window", "Fullscreen" };
static const char *const sights[] = { "Low", "Medium", "High" };
static const char *const briefings[] = { "Text", "Text and voice", "Voice" };
static const char *const rumbles[] = { "Off", "Low", "High" };
static const char *const autos[] = { "Off", "3", "5", "10", "15", "20", "30", "60" };
static const int auto_values[] = { 0, 3, 5, 10, 15, 20, 30, 60 };
static const char *const targets[] = { "30", "60", "75", "90", "120", "144", "165", "240" };
static const int target_values[] = { 30, 60, 75, 90, 120, 144, 165, 240 };

static const char *pad_note(void)
{
    static char t[200];
    if (!lui_pad_name()[0]) return "No controller found (it can be connected at any time)";
    snprintf(t, sizeof t, "%s: %s", T("Connected"), lui_pad_name());
    return t;
}

static lui_item display[] = {
    { LUI_SEG, "Mode", "F11 or Alt+Enter switches in the game.", "FULLSCREEN", 0, window_full, NULL, 2 },
    { LUI_DROP, "Window size", NULL, NULL, 1, win_names, NULL, COUNT(win_names), .enabled = is_window, .get = get_win, .set = set_win },
    { LUI_DROP, "Fullscreen resolution", "The desktop resolution is borderless and switches at once.", NULL, 0, mode_names, NULL, 1, .enabled = is_full, .get = get_mode, .set = set_mode },
    { LUI_TOGGLE, "HD textures", "Upscaled textures from the HDTEX folder, and your own edited ones. Off: the original 256 x 256 pages.", "HDTEXTURES", 1 },
    { LUI_SEG, "Detail", "The original's detail level (DETAILSIGHT).", "DETAILSIGHT", 2, sights, NULL, 3 },
    { LUI_SLIDER, "View distance", "100% is the original's. In the game: F7 / F8.", "VIEWDISTANCE", 100, .min = 50, .max = 500, .step = 10, .unit = "%" },
    { LUI_TOGGLE, "Show FPS", "Frames per second in the corner. In the game: Ctrl+F11.", "FPS", 0 },
};
static lui_item sound[] = {
    { LUI_TOGGLE, "Music", NULL, "MUSIC", 1 },
    { LUI_SLIDER, "Music volume", NULL, "MUSICVOLUME", 70, .max = 100, .step = 5, .unit = "%", .enabled = has_music },
    { LUI_SLIDER, "Effects volume", NULL, "SFXVOLUME", 100, .max = 100, .step = 5, .unit = "%" },
    { LUI_TOGGLE, "Speech", "The spoken messages in the missions.", "SPEAK", 1 },
    { LUI_SEG, "Briefing", "How the briefings are given.", "BRIEFING", 1, briefings, NULL, 3 },
};
#define KEY(label, k, d) { LUI_KEY, label, "Click, then press a key. Right click: no key. The second keys and the mouse buttons: Options > Controls in the game.", k, .sdef = d, .half = 1 }
static lui_item keyboard[] = {
    KEY("Forward", "KEYN0", "W"), KEY("Backward", "KEYN1", "S"), KEY("Turn left", "KEYN2", "Left"), KEY("Turn right", "KEYN3", "Right"),
    KEY("Up", "KEYN4", "Space"), KEY("Down", "KEYN5", "Left Ctrl"), KEY("Drift left", "KEYN6", "A"), KEY("Drift right", "KEYN7", "D"),
    KEY("Fire", "KEYN8", "Mouse Left"), KEY("Next weapon", "KEYN9", "Tab"), KEY("Rocket", "KEYN10", "Mouse Right"), KEY("Smart bomb", "KEYN11", "B"),
    KEY("Thunderbolt", "KEYN12", "T"), KEY("View", "KEYN13", "F2"), KEY("Lock target 1", "KEYN14", "G"), KEY("Lock target 2", "KEYN15", "H"),
    KEY("HUD on / off", "KEYN16", "F4"), { LUI_NOTE, "F6: view, F7 / F8: distance, F12: picture", .half = 1 },
};
#define PAD(label, k, d) { LUI_PAD, label, "Click (A), then press the button. The sticks: Options > Controls in the game.", k, .sdef = d, .half = 1 }
static lui_item controller[] = {
    { LUI_NOTE, .text = pad_note },
    PAD("Fire", "PADN8", "righttrigger"), PAD("Rocket", "PADN10", "lefttrigger"), PAD("Next weapon", "PADN9", "y"), PAD("Smart bomb", "PADN11", "b"),
    PAD("Thunderbolt", "PADN12", "x"), PAD("View", "PADN13", "back"), PAD("Lock target 1", "PADN14", "rightstick"), PAD("Lock target 2", "PADN15", "leftstick"),
    PAD("Up", "PADN4", "rightshoulder"), PAD("Down", "PADN5", "leftshoulder"), PAD("Forward", "PADN0", "dpup"), PAD("Backward", "PADN1", "dpdown"),
    PAD("HUD on / off", "PADN16", ""), { LUI_SEG, "Rumble", NULL, "RUMBLE", 2, rumbles, NULL, 3, .half = 1 },
};
static lui_item game[] = {
    { LUI_TOGGLE, "Cheats", "The CHEATS page in the main menu.", "CHEATMENU", 0 },
    { LUI_TOGGLE, "Infinite shield", "Cheat: the shield never drops (no score).", "INFHEALTH", 0, .enabled = cheats, .half = 1 },
    { LUI_TOGGLE, "Infinite weapons", "Cheat: every weapon full (no score).", "INFAMMO", 0, .enabled = cheats, .half = 1 },
    { LUI_SEG, "Start by itself after (s)", "Seconds without any input.", "AUTOSTART", 10, autos, auto_values, 8 },
    { LUI_SEG, "Target FPS", "What the button below aims at.", "TARGETFPS", 60, targets, target_values, 8 },
    { LUI_BUTTON, "Tune the settings to it", "Tries the detail, view distance, HD textures and effects and keeps the finest that holds the target.", .action = tune, .enabled = ready, .half = 1 },
    { LUI_BUTTON, "Original", "Switches every addition off: HD textures, Enhanced, cheats, FPS; view distance 100%.", .action = original, .half = 1 },
    { LUI_BUTTON, "Run benchmark", "The same flight at full speed, with the settings chosen here.", .action = benchmark, .enabled = ready, .half = 1 },
    { LUI_BUTTON, "Reset all settings", "Everything back to its default, the keys and buttons too.", .action = reset_all, .half = 1 },
    { LUI_BUTTON, "Open screenshots folder", "F12 in the game saves the picture there.", .action = open_shots, .half = 1 },
    { LUI_BUTTON, "Open the manual", "All the keys, the additions and how to switch them off (manual.html).", .action = open_manual, .half = 1 },
    { LUI_NOTE, .text = bench_note },
};
/* the additions that are not in the original, under their main switch (Options > Detail > Enhanced in the game) */
static lui_item enh[] = {
    { LUI_TOGGLE, "Enhanced gameplay and visuals", "The main switch of the additions below. Off: as the original.", "ENERGYANIM", 0 },
    { LUI_NOTE, "Visuals" },
    { LUI_TOGGLE, "Rippling water", "Enhanced: waves, sun glitter and foam on the rivers and seas.", "ENH_WATER", 0, .enabled = enhanced, .half = 1 },
    { LUI_TOGGLE, "Sky into the fog", "Enhanced: the lower sky blends into the fog colour.", "ENH_SKY", 0, .enabled = enhanced, .half = 1 },
    { LUI_TOGGLE, "Energy walls shimmer", "Enhanced: bright bands run up the energy barriers.", "ENH_BARRIER", 0, .enabled = enhanced, .half = 1 },
    { LUI_TOGGLE, "Soft texture seams", "Enhanced: blurs the edges where two landscape pages meet.", "ENH_SEAMS", 0, .enabled = enhanced, .half = 1 },
    { LUI_NOTE, "Gameplay" },
    { LUI_TOGGLE, "Hostages run to you", "Enhanced: the hostages run to the landed helicopter.", "ENH_HOSTAGES", 0, .enabled = enhanced, .half = 1 },
    { LUI_TOGGLE, "Save at every mission", "Enhanced: also where the original does not save.", "ENH_SAVEALL", 0, .enabled = enhanced, .half = 1 },
    { LUI_TOGGLE, "Extras are not targets", "Enhanced: the lock skips the extras.", "ENH_NOEXTRALOCK", 0, .enabled = enhanced, .half = 1 },
};
static lui_item language[] = {
    { LUI_DROP, "Language", "Language of the launcher and of the game.", NULL, 0, lang_names, NULL, 2, .get = get_language, .set = set_language },
    { LUI_DROP, "Add a language", "The Windows language is the first choice. Both text files are written to the lang folder, ready to translate.", NULL, 0, add_names, NULL, NKNOWN + 2, .get = add_get, .set = add_language },
    { LUI_BUTTON, "Save the launcher's texts", "All the texts of this window, for translating.", .action = save_launcher_texts, .half = 1 },
    { LUI_BUTTON, "Save the game's texts", "The port's own texts in the game, for translating.", .action = save_game_texts, .half = 1 },
    { LUI_BUTTON, "Load a translated file", "Its name tells the language: de-launcher.txt, de-game.txt.", .action = load_texts, .half = 1 },
    { LUI_NOTE, "The original's briefings and menus: lang\\README.TXT", .half = 1 },
};
static lui_item files[] = {
    { LUI_NOTE, .text = files_note },
    { LUI_BUTTON, "Import from a folder", "Your own Extreme Assault (DATA, DATA.SFX, MUSIC, HDTEX). The files are copied next to openassault.exe.", .action = import_folder, .enabled = idle, .half = 1 },
    { LUI_BUTTON, "Import from a ZIP", "A ZIP of the game's folder, at any depth.", .action = import_zip, .enabled = idle, .half = 1 },
    { LUI_BUTTON, "Export the textures (PNG)", "Every texture page of the six levels, into the textures folder, with INDEX.TXT.", .action = export_textures, .enabled = has_game_ready, .half = 1 },
    { LUI_BUTTON, "Open the textures folder", NULL, .action = open_textures, .half = 1 },
    { LUI_BUTTON, "Open the HD textures folder", "Put edited pages here under their name (<hash>.png); they are used when HD textures are on.", .action = open_hd, .half = 1 },
};
static lui_page pages[] = {
    { "Display", display, COUNT(display) }, { "Sound", sound, COUNT(sound) }, { "Keyboard and mouse", keyboard, COUNT(keyboard) },
    { "Controller", controller, COUNT(controller) }, { "Game", game, COUNT(game) }, { "Enhanced", enh, COUNT(enh) }, { "Language", language, COUNT(language) },
    { "Game files", files, COUNT(files) },
};

/* texts that are not in the tables above, for the translators' template (openassault.exe --launcher --template) */
static const char *const more_texts[NMORE] = {
    "Extreme Assault (1997) - native port", "Ready for take-off", "The game's files are missing: import them from your Extreme Assault",
    "Choose your own Extreme Assault folder (the one with DATA and DATA.SFX), or a ZIP of it.", "The game's files are here",
    "The game could not be started.", "Extreme Assault was not found there (a folder with DATA and DATA.SFX in it).", "Some files could not be copied",
    "The game's files were imported", "Your Extreme Assault folder (with DATA and DATA.SFX)", "Exporting the textures ...",
    "The benchmark has not been run yet", "Last benchmark", "Benchmark is running ...", "Measuring the settings ...", "Set",
    "The target cannot be reached; the fastest is set", "Original settings: every addition is switched off",
    "Set everything back to its default, the keys and controller buttons too?", "No controller found (it can be connected at any time)", "Connected",
    "System language", "English", "Desktop resolution", "Language added; its files are in the lang folder", "Choose ...", "Add this language and switch to it",
    "The texts were saved.", "The file could not be saved.", "The translation was loaded.",
    "This is not a translation. The name of the file has to start with the code of the language (de-launcher.txt, de-game.txt)." };
static const int nmore = COUNT(more_texts);

static const char version_text[] = "v" VERSION "  (" __DATE__ ")";

/* SAVEGAME\OPENASSAULT.CFG of the game (profile.cpp) without its section line: written by an older openassault.exe; the line is added */
static void add_section(void)
{
    static char b[200000];
    FILE *f = fopen(ini, "rb");
    size_t n = f ? fread(b, 1, sizeof b - 1, f) : 0;
    if (f) fclose(f);
    b[n] = 0;
    if (!f || strstr(b, "[openassault]")) return;
    if ((f = fopen(ini, "wb"))) { fputs("[openassault]\n", f); fwrite(b, 1, n, f); fclose(f); }
}

int launcher_main(int argc, char **argv)
{
    char code[16], *save = getenv("XA_SAVEDIR");
    GetModuleFileNameA(NULL, self, sizeof self);
    snprintf(dir, sizeof dir, "%s", self);
    char *sl = strrchr(dir, '\\');
    if (sl) sl[1] = 0;
    SetCurrentDirectoryA(dir);
    if (save && *save) snprintf(ini, sizeof ini, "%.240s\\OPENASSAULT.CFG", save);
    else { join(ini, dir, "SAVEGAME"); CreateDirectoryA(ini, NULL); join(ini, dir, "SAVEGAME\\OPENASSAULT.CFG"); }
    add_section();
    /* lang next to the exe, or above it (the repository's build folder) */
    join(langs, dir, "lang");
    if (!is_dir(langs)) { char d[MAX_PATH]; snprintf(d, sizeof d, "%s", dir); parent(d); join(langs, d, "lang"); if (!is_dir(langs)) join(langs, dir, "lang"); }
    join(scene, dir, "launcher\\scene.bmp"); join(logo, dir, "launcher\\logo.bmp");     /* tools/launcher_art.py (not DATA: that is the game's) */
    find_game();
    fill_modes();
    find_languages();
    fill_add_names();
    read_bench();
    display[2].n = nfs;

    lui_app app = { "OpenAssault", "Extreme Assault (1997) - native port", RGB(240, 140, 40), ini, "openassault", scene, { 0 }, logo, { 0 },
                    pages, COUNT(pages), game_ok ? 0 : COUNT(pages) - 1, ready, status, play, timer, version_text, "OA_LAUNCHER_TEST" };
    lui_use(&app);
    lui_get_str("LANGUAGE", "", code, sizeof code);
    _strlwr(code);
    ensure_game_texts(code);
    lang_load(langs, code);
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--template")) { char f[MAX_PATH]; join(f, langs, "\\template.txt"); return lui_template(f, more_texts, nmore); }
        if (!strcmp(argv[i], "--game-template") && i + 1 < argc) return game_template(argv[i + 1]);
        if (!strcmp(argv[i], "--import-texts") && i + 1 < argc) return !import_texts(argv[i + 1]);
        if (!strcmp(argv[i], "--import") && i + 1 < argc) return !import_path(argv[i + 1]);
    }
    return lui_run();
}
