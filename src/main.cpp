// OpenAssault - native reimplementation of Blue Byte's Extreme Assault (1997).
// Milestone 1: loads original level data and renders it with OpenGL 3.3.
#include <SDL.h>
#include "core/fs.h"
#include "core/lang.h"
#include "assets/textures.h"
#include "assets/model.h"
#include "assets/world.h"
#include "assets/typ.h"
#include "render/glapi.h"
#include "render/renderer.h"
#include "game/collision.h"
#include "game/heli.h"
#include "game/combat.h"
#include "game/enemies.h"
#include "game/mission.h"
#include "game/briefing.h"
#include "game/profile.h"
#include "game/pad.h"
#include "game/touch.h"
#include "core/appdir.h"
#include "game/netgame.h"
#include "net/udp.h"
#include "net/protocol.h"
#include "net/session.h"
#include "game/bot.h"
#include "assets/hdtex.h"
#include "assets/font.h"
#include "ui/text.h"
#include "ui/hud.h"
#include "ui/osd.h"
#include "assets/path.h"
#include <set>
#include <array>
#include <algorithm>
#include <map>
#include <tuple>
#include <unordered_map>
#include <filesystem>
#include <functional>
#include <cctype>
#include "assets/def.h"
#include "assets/sprites.h"
#include "audio/audio.h"
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace xa;

static net::Session gNet;                 // network game session (--host / --join); inactive in practice mode

struct Options {
    std::string game = ".";
    int level = 1;
    int carryScore = 0; float carryTicks = 0;
    int difficulty = 1;                          // 0..3 like the original (score: 100/100/150/200 %)   // carried from one operation area to the next
    std::string shot;            // render one frame to this BMP and quit
    bool haveCam = false;
    float cam[5] = {0, 0, 0, 0, 0};   // x y z (GL units) yaw pitch (degrees)
    std::string hide;
    std::string extract;         // dump textures as TGA into this folder and quit
    std::string exportLang;      // write a translation template lang/<code>/ (original English texts) and quit
    int width = 1280, height = 720;
    bool sizeGiven = false;      // --size on the command line wins over the saved window size
    std::string model;           // show a single model (orbit view)
    float time = -1;             // fixed animation time for --shot
    float flySeconds = 0;        // --fly fwd,strafe,lift,yaw,seconds: scripted flight (testing)
    float flyInput[4] = {0, 0, 0, 0};
    int fire = 0;                // --fire 1|2|3: hold gun / rockets during --fly (testing)
    bool mute = false;
    std::string mission = "MISS_01.SCR";
    std::string netMap;          // DATA\\NETWORK\\<name>: free flight on a network map (no missions, no network play)
    int netBots = 0;             // network game practice: computer opponents (0 = free flight); --netgame MAP --bots N
    int netObjective = 1;        // 0x2e17d2: 1..3 = 5/10/15 kills, 4..6 = 5/10/15 minutes, 7 = unlimited
    int netSkill = 1;            // bots: 0 easy, 1 normal, 2 hard
    std::string netJoin;         // --join IP[:port]: play on another machine's game
    bool netHost = false;        // --host MAP: open a game for other machines
    int netPort = 27515;         // --port N (host: listen port; client: the host's default port)
    int netPlayers = 2;          // --players N: the host waits for this many people (itself included) before the start
    int netExtrasArg = -1, netCollideArg = -1;   // --extras 0..2, --collision 0|1 (override the profile)
    int netBotVehArg = -1;                       // --botvehicle 0 helicopter, 1 tank, 2 mixed
    bool autoAim = false;
    bool cockpit = true;         // start in the cockpit view (like the original); --chase starts outside
    float crashShot = -1;        // testing: --crashshot s: screenshot s seconds after the first enemy starts falling
    float briefShot = -1;        // testing: --brief seconds: screenshot during the briefing        // testing: --autoaim turns towards the nearest enemy during --fly
    bool fullscreen = false;
    bool benchmark = false;      // --benchmark: the same flight at full speed, then benchmark.txt (the launcher's button)
    float benchSeconds = 20;     // --bench-secs N
    int preset = -1;             // --preset N: the display settings of tuning step N for this run (not saved)
    int tuneFps = 0;             // --tune FPS: find the finest preset that holds it, save it, write tune.txt
    bool menu = true;            // start with the main menu (off for --level/--mission/test options/--nomenu)
    // pilots and savegames (menu games only)
    bool saving = false;         // write savegames at mission changes
    const SaveGame* load = nullptr;              // continue from this savegame (world state)
    bool haveArms = false; SaveArms carryArms;  // weapons carried into the next operation area
    int lastScore = 0;
    bool played = false;         // a game ran since the menu was last shown (top ten entry)
    bool allMissions = false;    // --allmissions: Load Game lists every mission (testing)
    bool cheats = false, assault = false;   // main menu codes "oh dear" (0xa0458) and "emertxe" (ASSAULT MODE)
    bool level6 = false;                    // "level6 " (0xa0631): flag 0x253c12, never read by the original
    bool showFps = false;                   // port extra: frame rate in the HUD; F10 or the cheat code "fps" in the menu toggles it
    Settings settings;
};

static void usage() {
    std::puts("openassault [--game DIR] [--level N] [--fullscreen] [--size WxH]\n"
              "            [--cam x,y,z,yaw,pitch] [--hide set1,set2] [--shot out.bmp] [--extract DIR]\n"
              "            [--model NAME.3DI] [--time seconds] [--nomenu]\n"
              "Without options the main menu starts; --level/--mission start a mission directly.\n"
              "Helicopter: W/S forward/back, A/D strafe, mouse or arrows turn, Space/E up, Ctrl/Q down, Shift boost\n"
              "Fire: left mouse / F = weapon, 1/2/3 / Tab / wheel = select weapon, right mouse / R = guided rocket,\n"
              "B = smart bomb, T = thunderbolt (guns fire ahead, auto-aim on the locked target), F2 / V cockpit view\n"
              "G / middle mouse = lock the target nearest the screen centre, H = lock the next target further away\n"
              "F1 toggles free camera (WASD, Q/E, right mouse look), F12 screenshot, F11 records 120 frames (screenshots/rec_<n>), Esc quit");
}

static bool parseArgs(int argc, char** argv, Options& o) {
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
        if (a == "--game") o.game = next();
        else if (a == "--level") o.level = std::atoi(next().c_str());
        else if (a == "--net") o.netMap = next();
        else if (a == "--netgame") { o.netMap = next(); if (o.netBots <= 0) o.netBots = 3; }
        else if (a == "--bots") o.netBots = std::clamp(std::atoi(next().c_str()), 0, 3);
        else if (a == "--objective") o.netObjective = std::clamp(std::atoi(next().c_str()), 1, 7);
        else if (a == "--botskill") o.netSkill = std::clamp(std::atoi(next().c_str()), 0, 2);
        else if (a == "--host") { o.netMap = next(); o.netHost = true; }
        else if (a == "--join") o.netJoin = next();
        else if (a == "--port") o.netPort = std::clamp(std::atoi(next().c_str()), 1, 65535);
        else if (a == "--players") o.netPlayers = std::clamp(std::atoi(next().c_str()), 1, 4);
        else if (a == "--extras") o.netExtrasArg = std::clamp(std::atoi(next().c_str()), 0, 2);
        else if (a == "--botvehicle") o.netBotVehArg = std::clamp(std::atoi(next().c_str()), 0, 2);
        else if (a == "--collision") o.netCollideArg = std::atoi(next().c_str()) != 0;
        else if (a == "--shot") o.shot = next();
        else if (a == "--hide") o.hide = next();
        else if (a == "--extract") o.extract = next();
        else if (a == "--export-lang") o.exportLang = next();
        else if (a == "--model") o.model = next();
        else if (a == "--time") o.time = float(std::atof(next().c_str()));
        else if (a == "--fire") o.fire = std::atoi(next().c_str());
        else if (a == "--mute") o.mute = true;
        else if (a == "--autoaim") o.autoAim = true;
        else if (a == "--cockpit") o.cockpit = true;
        else if (a == "--chase") o.cockpit = false;
        else if (a == "--crashshot") o.crashShot = float(std::atof(next().c_str()));
        else if (a == "--allmissions") o.allMissions = true;
        else if (a == "--pilot") o.difficulty = std::clamp(std::atoi(next().c_str()), 0, 3);
        else if (a == "--brief") o.briefShot = float(std::atof(next().c_str()));
        else if (a == "--mission") { o.mission = next(); if (o.mission.find('.') == std::string::npos) o.mission = (o.mission.size() <= 2 ? "MISS_" + std::string(o.mission.size() == 1 ? "0" : "") + o.mission : o.mission) + ".SCR"; }
        else if (a == "--fly") {
            std::string s = next(); for (auto& c : s) if (c == ',') c = ' ';
            std::istringstream is(s); is >> o.flyInput[0] >> o.flyInput[1] >> o.flyInput[2] >> o.flyInput[3] >> o.flySeconds;
        }
        else if (a == "--fullscreen") o.fullscreen = true;
        else if (a == "--size") { std::string s = next(); std::sscanf(s.c_str(), "%dx%d", &o.width, &o.height); o.sizeGiven = true; }
        else if (a == "--cam") {
            std::string s = next(); for (auto& c : s) if (c == ',') c = ' ';
            std::istringstream is(s); for (float& f : o.cam) is >> f; o.haveCam = true;
        } else if (a == "--nomenu") o.menu = false;
        else if (a == "--play") {}                                   // the launcher's Play: the normal start with the menu
        else if (a == "--benchmark") o.benchmark = true;
        else if (a == "--bench-secs") o.benchSeconds = std::max(2.f, float(std::atof(next().c_str())));
        else if (a == "--preset") o.preset = std::atoi(next().c_str());
        else if (a == "--tune") o.tuneFps = std::max(10, std::atoi(next().c_str()));
        else { usage(); return false; }
        if (a != "--game" && a != "--fullscreen" && a != "--size" && a != "--mute" && a != "--chase" && a != "--cockpit" && a != "--play") o.menu = false;
    }
    return true;
}

static int fatal(const char* fmt, ...) {
    char buf[1024];
    va_list ap; va_start(ap, fmt); std::vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    std::fprintf(stderr, "%s\n", buf);
    if (FILE* f = std::fopen("openassault.log", "a")) { std::fprintf(f, "%s\n", buf); std::fclose(f); }
    if (!std::getenv("XA_NOBOX")) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "OpenAssault", buf, nullptr);
    return 1;
}

// DATA.SFX\MUSIC XMI name -> GOG CD track (INIT.CFG CDAUDIOTRACKS, alphabetical XMI order)
static std::string musicTrack(const GameFS& fs, std::string xmi) {
    static const char* kXmi[] = {"BOSS", "DEAD", "END", "GAMEOVER", "LEV1A", "LEV1B", "LEV1C", "LEV2A", "LEV2B", "LEV3A",
                                 "LEV3B", "LEV4A", "LEV5A", "LEV6A", "LEV6B", "LEVOK", "MISOK", "MISSION", "TITEL"};
    std::vector<int> cdTracks = {13, 17, 18, 19, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 15, 14, 16, 20};
    for (const char* cfg : {"INIT.CFG", "CDA\\INIT.CFG"}) {
        std::vector<uint8_t> raw;
        if (!fs.read(cfg, raw)) continue;
        std::string t(raw.begin(), raw.end());
        size_t k = t.find("CDAUDIOTRACKS=");
        if (k == std::string::npos) continue;
        std::vector<int> v; std::string num;
        for (size_t i = k + 14; i < t.size() && (std::isdigit((unsigned char)t[i]) || t[i] == '@'); i++) {
            if (t[i] == '@') { v.push_back(std::atoi(num.c_str())); num.clear(); } else num += t[i];
        }
        if (!num.empty()) v.push_back(std::atoi(num.c_str()));
        if (v.size() == 19) { cdTracks = v; break; }
    }
    for (auto& c : xmi) c = char(std::toupper((unsigned char)c));
    if (auto d = xmi.find('.'); d != std::string::npos) xmi.resize(d);
    for (int i = 0; i < 19; i++) if (xmi == kXmi[i]) {
        char p[64]; std::snprintf(p, sizeof p, "MUSIC\\track_%02d.ogg", cdTracks[size_t(i)]);
        return p;
    }
    return "";
}


// ---------------------------------------------------------------------------------------------
// Main menu (DATA\MENU): title picture, MENU.DAT background, HEADFONT heading, FONT/FONTDARK items
// (FONTUSEL = not selectable), texts from MENU\TEXT\GFX.CHR. Pages and texts follow the original
// (RE 0x9e..0xa2): MAIN MENU (1..8), CHOOSE PILOT (PLAYER.DAT, 0x9eaa1), Load Game = CHOOSE OPERATION
// AREA / LOAD MISSION with the pilot's savegames, OPTIONS MENU, SOUND SETUP, TOP TEN (HIGSCOR.DAT,
// 0xa1e58). Layout positions are an approximation of the original.
// Options > Graphic Detail: FULLSCREEN, Alt+Enter anywhere (desktop resolution, saved in OPENASSAULT.CFG)
// Resolutions (OpenAssault addition): the window has its own size (WINDOWSIZE, centred on the desktop) and the
// fullscreen mode its own (FULLSCREENSIZE; 0 = the desktop's resolution, a borderless window)
static std::vector<std::pair<int, int>> windowModes() {
    SDL_DisplayMode dm{};
    int dw = 99999, dh = 99999;
    if (SDL_GetDesktopDisplayMode(0, &dm) == 0) { dw = dm.w; dh = dm.h; }
    std::vector<std::pair<int, int>> v;
    for (auto p : {std::pair<int, int>{640, 480}, {800, 600}, {1024, 768}, {1280, 720}, {1280, 960}, {1366, 768}, {1600, 900},
                   {1920, 1080}, {2560, 1440}, {3840, 2160}})
        if (p.first <= dw && p.second <= dh) v.push_back(p);
    if (v.empty()) v.push_back({1280, 720});
    return v;
}
static std::vector<std::pair<int, int>> fullscreenModes() {     // the display's own modes, without the desktop entry
    std::vector<std::pair<int, int>> v;
    for (int i = 0, n = SDL_GetNumDisplayModes(0); i < n; i++) {
        SDL_DisplayMode m{};
        if (SDL_GetDisplayMode(0, i, &m) != 0 || m.w < 640 || m.h < 480) continue;
        std::pair<int, int> p{m.w, m.h};
        if (std::find(v.begin(), v.end(), p) == v.end()) v.push_back(p);
    }
    std::sort(v.begin(), v.end());
    return v;
}
static void applyVideo(SDL_Window* win, const Settings& s) {
    if (s.fullscreen) {
        if (s.fullW > 0) {
            SDL_DisplayMode want{}, got{};
            want.w = s.fullW; want.h = s.fullH;
            if (SDL_GetClosestDisplayMode(std::max(0, SDL_GetWindowDisplayIndex(win)), &want, &got) &&
                SDL_SetWindowDisplayMode(win, &got) == 0 && SDL_SetWindowFullscreen(win, SDL_WINDOW_FULLSCREEN) == 0) return;
        }
        SDL_SetWindowFullscreen(win, SDL_WINDOW_FULLSCREEN_DESKTOP);
    } else {
        SDL_SetWindowFullscreen(win, 0);
        SDL_SetWindowSize(win, s.windowW, s.windowH);
        SDL_SetWindowPosition(win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
}
static void setFullscreen(SDL_Window* win, Settings& s, bool on) {
    s.fullscreen = on; applyVideo(win, s); profile::saveSettings(s);
    osd::show(lang::trUtf8(on ? "Fullscreen on" : "Fullscreen off"));
}
static bool fullscreenKey(const SDL_Event& e) {     // Alt+Enter, or F11 alone (Ctrl+F11: FPS, Shift+F11: the frame recorder)
    if (e.type != SDL_KEYDOWN || e.key.repeat) return false;
    if (e.key.keysym.sym == SDLK_F11) return !(e.key.keysym.mod & (KMOD_CTRL | KMOD_SHIFT | KMOD_ALT));
    return (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_KP_ENTER) && (e.key.keysym.mod & KMOD_ALT);
}

static SDL_Event keyEvent(SDL_Keycode k) {      // controller -> keyboard for menus and prompts
    SDL_Event e{}; e.type = SDL_KEYDOWN; e.key.state = SDL_PRESSED;
    e.key.keysym.sym = k; e.key.keysym.scancode = SDL_GetScancodeFromKey(k);
    return e;
}

// menu slider: 50..300 % in 25 % steps as a bar of 11 cells
static std::string distanceBar(int pct) {
    int n = std::clamp((pct - 50) / 45, 0, 10);   // 50..500%: ten steps
    return std::string(size_t(n + 1), '#') + std::string(size_t(10 - n), '.') + " " + std::to_string(pct) + "%";
}

static bool runMenu(Options& opt, GameFS& fs, SDL_Window* win, Audio& audio, SaveGame& loaded) {
    static bool titleShown = false;
    Renderer r;
    std::string err;
    if (!r.init(err)) return fatal("Shader error: %s", err.c_str()), false;
    struct Img { Font f; int tex = -1; };
    auto load = [&](const char* path, Img& i) {
        if (!i.f.load(fs, path)) return false;
        i.tex = r.uploadFont(i.f.rgba.data(), i.f.texW, i.f.texH);
        return true;
    };
    Img title, back, credits, line, head, font, dark, usel, player, hiscore, pilotFont, portrait[4];
    load("DATA\\MENU\\GFX\\TITEL.DAT", title);
    load("DATA\\MENU\\GFX\\MENU.DAT", back);
    load("DATA\\MENU\\GFX\\CREDITS.DAT", credits);
    load("DATA\\MENU\\GFX\\LINIE.DAT", line);
    load("DATA\\MENU\\GFX\\HEADFONT.DAT", head);
    load("DATA\\MENU\\GFX\\FONT.DAT", font);
    load("DATA\\MENU\\GFX\\FONTDARK.DAT", dark);
    load("DATA\\MENU\\GFX\\FONTUSEL.DAT", usel);
    load("DATA\\MENU\\GFX\\PLAYER.DAT", player);
    load("DATA\\MENU\\GFX\\HIGSCOR.DAT", hiscore);
    load("DATA\\MENU\\GFX\\PILOTFNT.DAT", pilotFont);
    for (int p = 1; p < 4; p++) { char n[48]; std::snprintf(n, sizeof n, "DATA\\MENU\\GFX\\PILOT%d.DAT", p + 1); load(n, portrait[p]); }
    // start screens (0x9fe02): bluebyte.DAT, then MPATH.DAT (if present), then TITEL.DAT
    Img blueByte, mplayer;
    load("DATA\\MENU\\GFX\\bluebyte.DAT", blueByte);
    load("DATA\\MENU\\GFX\\MPATH.DAT", mplayer);
    // rotating logo beside the page headings (0x9b8d3: MENU\BACKGRND\EAL%04ld.DAT, 32 frames)
    Img logo[32];
    for (int k = 0; k < 32; k++) { char n[48]; std::snprintf(n, sizeof n, "DATA\\MENU\\BACKGRND\\EAL%04d.DAT", k); load(n, logo[k]); }
    TextDB gfx; gfx.load(fs, "DATA\\MENU\\TEXT\\GFX.CHR");
    TextPainter text;
    TextPainter::Face fHead{&head.f, head.tex}, fItem{&font.f, font.tex}, fDark{&dark.f, dark.tex}, fUsel{&usel.f, usel.tex}, fPilot{&pilotFont.f, pilotFont.tex};
    if (head.tex < 0) fHead = fItem;
    if (dark.tex < 0) fDark = fItem;
    if (usel.tex < 0) fUsel = fDark;
    if (pilotFont.tex < 0) fPilot = fDark;
    if (audio.ok() && opt.settings.music) audio.playMusic(musicTrack(fs, "TITEL"), true);

    enum Page { Title, Main, Areas, Missions, Credits, Pilot, Confirm, Options, Sound, TopTen, Detail, Keys, Pad, Cheats, Levels, Logo, MPlayer, Enhanced, NetMaps } page =
        titleShown ? Main : blueByte.tex >= 0 ? Logo : Title;
    float pageTime = 0;                              // seconds on the current start screen
    Page timedPage = page;
    int sel = 0, area = opt.level;
    int& pilot = opt.settings.pilot;
    std::vector<std::pair<int, int>> saves;          // (level, mission) of the current pilot
    std::vector<std::string> missions;               // --allmissions: every mission file of the area
    std::vector<int> missionNo;
    auto listMissions = [&](int lvl) {
        missions.clear(); missionNo.clear();
        if (opt.allMissions) {
            char d[48];
            for (int m = 1; m < 90; m++) {                               // 9x are test missions
                std::snprintf(d, sizeof d, "DATA\\LEVEL%02d\\MISSIONS\\MISS_%02d.SCR", lvl, m);
                if (fs.resolve(d)) { char n[16]; std::snprintf(n, sizeof n, "MISS_%02d.SCR", m); missions.push_back(n); missionNo.push_back(m); }
            }
        } else {
            // saves in mission order: the sub-missions (5x, reached through LOADSUBMISSION) come after their main mission
            std::vector<int> ms;
            for (auto [l, m] : saves) if (l == lvl) ms.push_back(m);
            std::sort(ms.begin(), ms.end()); ms.erase(std::unique(ms.begin(), ms.end()), ms.end());
            for (int m : ms) { char n[16]; std::snprintf(n, sizeof n, "MISS_%02d.SCR", m); missions.push_back(n); missionNo.push_back(m); }
        }
    };
    struct Item { std::string label; int action; bool enabled = true; };
    enum { ANone, ANew, ALoad, APilot, AOptions, ATop, ANet, ACredits, AQuit, ABack, AYes, ANo, ASound, AMusic, AMusicVol, ASfxVol, ADetail, AViewRange, AViewDist, AFullscreen, AWinSize, AFullSize, AHdTex, AEnergyAnim, ARumble, ALanguage, ABriefing, AKeys, AResetKeys, APad, AResetPad, AStickOn, ACheats, AInfHealth, AInfAmmo, AEnhanced, AEnhBarrier, AEnhWater, AEnhHostages, AEnhSky, AEnhSeams, AEnhSaveAll, AEnhNoExtraLock, ANetVehicle, ANetBots, ANetObjective, ANetSkill, ANetCeiling, ANetExtras, ANetCollide, ANetBotVeh, AStick0 = 280, AKey0 = 300,
           AArea0 = 100, AMission0 = 200, ALevels = 399, ALevel0 = 400, ANetMap0 = 420 };
    static const char* kNetMaps[4] = {"ARCTIC", "CITY", "DUEL", "HIGHLAND"};   // DATA\\NETWORK\\<name>
    std::function<void()> confirmYes; Page confirmBack = Main; int confirmText = 53;
    // top ten (0xa1e58): a finished game enters its score; the name is typed in place
    std::vector<HiScore> top = profile::loadTop();
    int entering = -1; std::string entryName;
    const bool hdPack = hdPackPresent(fs);
    int capturingStick = -1;                  // Keys page: the stick function waiting for a stick movement
    int capturing = -1;                       // Keys page: the function waiting for a key
    if (opt.played && titleShown) {
        opt.played = false;
        int rank = opt.lastScore > 0 ? profile::topRank(opt.lastScore) : -1;
        if (rank >= 0) {
            top.insert(top.begin() + rank, HiScore{"", opt.lastScore, pilot});
            top.resize(10);
            entering = rank; page = TopTen;
            SDL_StartTextInput();
        }
    }
    auto items = [&]() {
        std::vector<Item> v;
        if (page == Main) {
            v = {{gfx.get(1), ANew}, {gfx.get(2), ALoad}, {gfx.get(3), APilot}, {gfx.get(4), AOptions},
                 {gfx.get(5), ATop}, {lang::tr("Network maps and practice"), ANet}, {gfx.get(7), ACredits}, {gfx.get(8), AQuit}};
            if (opt.settings.cheatMenu) v.insert(v.end() - 1, {lang::tr("Cheats"), ACheats});   // launcher: cheat menu on
        } else if (page == Areas) {
            bool any = false;
            for (int a = 1; a <= 6; a++) {
                bool has = opt.allMissions || std::any_of(saves.begin(), saves.end(), [&](auto& s) { return s.first == a; });
                if (has) { v.push_back({gfx.get(143 + a), AArea0 + a}); any = true; }
            }
            if (!any) v.push_back({gfx.get(194), ANone, false});
            v.push_back({gfx.get(16), ABack});
        } else if (page == NetMaps) {                      // OpenAssault: network maps for free flight (no network play)
            static const char* names[4] = {"Arctic", "City", "Duel", "Highland"};
            v.push_back({lang::tr("Vehicle") + ": " + lang::tr(opt.settings.netTank ? "Tank" : "Helicopter"), ANetVehicle});
            // practice against computer opponents (the network game's rules); none = free flight
            const bool bots = opt.settings.netBots > 0;
            v.push_back({lang::tr("Opponents") + ": " + (bots ? std::to_string(opt.settings.netBots) : lang::tr("None (free flight)")), ANetBots});
            {
                const int ob = opt.settings.netObjective;
                char buf[64];
                if (ob <= 3) std::snprintf(buf, sizeof buf, lang::tr("%d kills").c_str(), ob * 5);
                else if (ob <= 6) std::snprintf(buf, sizeof buf, lang::tr("%d minutes").c_str(), (ob - 3) * 5);
                else std::snprintf(buf, sizeof buf, "%s", lang::tr("Unlimited").c_str());
                v.push_back({lang::tr("Objective") + ": " + buf, ANetObjective, bots});
            }
            v.push_back({lang::tr("Opponent skill") + ": " + gfx.get(188 + std::clamp(opt.settings.netSkill, 0, 2)), ANetSkill, bots});
            v.push_back({lang::tr("Opponents' vehicle") + ": " + lang::tr(opt.settings.netBotVehicle == 1 ? "Tank" : opt.settings.netBotVehicle == 2 ? "Mixed" : "Helicopter"), ANetBotVeh, bots});
            v.push_back({lang::tr("Height limit") + ": " + gfx.get(opt.settings.netCeiling ? 71 : 72), ANetCeiling});
            v.push_back({lang::tr("Extras") + ": " + gfx.get(opt.settings.netExtras == 0 ? 259 : opt.settings.netExtras == 1 ? 292 : 293), ANetExtras, bots});
            v.push_back({lang::tr("Collision") + ": " + gfx.get(opt.settings.netCollide ? 71 : 72), ANetCollide, bots});
            for (int k = 0; k < 4; k++) {
                std::string d = std::string("DATA\\NETWORK\\") + kNetMaps[k];
                v.push_back({lang::tr(names[k]), ANetMap0 + k, fs.resolve(d).has_value()});
            }
            v.push_back({gfx.get(16), ABack});
        } else if (page == Levels) {                       // TEMPORARY level chooser (Options > Level select): starts a level from its beginning
            for (int a = 1; a <= 6; a++) v.push_back({gfx.get(143 + a), ALevel0 + a});
            v.push_back({gfx.get(16), ABack});
        } else if (page == Missions) {
            for (size_t m = 0; m < missions.size(); m++) {
                int n = missionNo[m];
                // 1..16 are the named missions (GFX texts); 50..98 sub-missions; 99 the test mission
                std::string l = n <= 16 ? gfx.get(150 + n) : n == 99 ? lang::tr("Test mission") : n >= 50 ? lang::tr("Sub-mission") + " " + std::to_string(n / 10) + "." + std::to_string(n % 10) : lang::tr("Mission") + " " + std::to_string(n);
                v.push_back({l, AMission0 + int(m)});
            }
            v.push_back({gfx.get(16), ABack});
        } else if (page == Confirm) {
            v = {{gfx.get(99), AYes}, {gfx.get(100), ANo}};
        } else if (page == Options) {
            v = {{gfx.get(56), ASound}, {gfx.get(57), ANone, false}, {gfx.get(58), ADetail}, {gfx.get(59), AKeys}, {lang::tr("Controller setup"), APad},
                 {lang::tr("Rumble") + ": " + gfx.get(opt.settings.rumble == 0 ? 72 : opt.settings.rumble == 1 ? 127 : 129), ARumble},
                 {lang::tr("Language") + ": " + lang::displayName(lang::code()), ALanguage},
                 {lang::tr("Enhanced gameplay and visuals"), AEnhanced},
                 {gfx.get(16), ABack}};
        } else if (page == Keys) {
            auto keyName = [&](int v) -> std::string {
                if (v <= 0) return "-";
                if (v == kMouse + SDL_BUTTON_LEFT) return gfx.get(282);
                if (v == kMouse + SDL_BUTTON_RIGHT) return gfx.get(283);
                if (v >= kMouse) return lang::tr("Mouse") + " " + std::to_string(v - kMouse);
                std::string n = SDL_GetScancodeName(SDL_Scancode(v));
                for (auto& c : n) c = char(std::toupper((unsigned char)c));
                return n.empty() ? "?" : n;
            };
            for (int ci = 0; ci < CControlCount; ci++) {
                const int c = kControlOrder[ci];
                std::string l = gfx.get(kControlText[c]) + ":  ";
                if (capturing == c) l += "?";
                else {
                    l += keyName(opt.settings.keys[c][0]); if (opt.settings.keys[c][1] > 0) l += " / " + keyName(opt.settings.keys[c][1]);
                }
                v.push_back({l, AKey0 + c});
            }
            v.push_back({gfx.get(52), AResetKeys});
            v.push_back({gfx.get(16), ABack});
        } else if (page == Cheats) {                       // OpenAssault: cheat page (launcher CHEATMENU)
            v = {{lang::tr("Level select"), ALevels},
                 {lang::tr("Infinite health") + ": " + gfx.get(opt.settings.infHealth ? 71 : 72), AInfHealth},
                 {lang::tr("Infinite ammo (all weapons)") + ": " + gfx.get(opt.settings.infAmmo ? 71 : 72), AInfAmmo},
                 {gfx.get(16), ABack}};
        } else if (page == Pad) {                          // controller: buttons, sticks, height stick on / off
            for (int ci = 0; ci < CControlCount; ci++) {
                const int c = kControlOrder[ci];
                std::string l = gfx.get(kControlText[c]) + ":  ";
                if (capturing == c) l += "?";
                else l += opt.settings.pad[c] >= pad::kPad ? lang::tr(pad::name(opt.settings.pad[c] - pad::kPad)) : std::string("-");
                v.push_back({l, AKey0 + c});
            }
            static const char* stickText[SCount] = {"Stick forward/back", "Stick turn", "Stick drift", "Stick height"};
            for (int s = 0; s < SCount; s++)
                v.push_back({lang::tr(stickText[s]) + ":  " + (capturingStick == s ? std::string("?") : lang::tr(pad::stickName(opt.settings.stick[s]))), AStick0 + s});
            v.push_back({lang::tr("Stick height enabled") + ": " + gfx.get(opt.settings.stick[SHeight] >= 0 ? 71 : 72), AStickOn});
            v.push_back({gfx.get(52), AResetPad});
            v.push_back({gfx.get(16), ABack});
        } else if (page == Detail) {
            auto trim = [](std::string s) { size_t a = s.find_first_not_of(' '); return a == std::string::npos ? s : s.substr(a); };
            v = {{trim(gfx.get(124)) + " " + gfx.get(127 + opt.settings.viewRange), AViewRange},
                 {lang::tr("View distance") + ": " + distanceBar(opt.settings.viewDistance), AViewDist},
                 {lang::tr("HD textures") + ": " + (!hdPack ? lang::tr("Not installed") : gfx.get(opt.settings.hdTextures ? 71 : 72)), AHdTex, hdPack},
#if !defined(__ANDROID__)
                 {lang::tr("Fullscreen") + ": " + gfx.get(opt.settings.fullscreen ? 71 : 72), AFullscreen},
                 {lang::tr("Window size") + ": " + std::to_string(opt.settings.windowW) + "x" + std::to_string(opt.settings.windowH), AWinSize},
                 {lang::tr("Fullscreen size") + ": " + (opt.settings.fullW > 0 ? std::to_string(opt.settings.fullW) + "x" + std::to_string(opt.settings.fullH) : lang::tr("Desktop")), AFullSize},
#endif
                 {gfx.get(16), ABack}};
        } else if (page == Enhanced) {                     // OpenAssault: what the Enhanced switch includes
            auto on = [&](bool b) { return gfx.get(b ? 71 : 72); };
            // the note row is disabled: shown in the dim style, never selectable
            v = {{lang::tr("Experimental, not finished yet"), ABack, false},
                 {lang::tr("Enhanced gameplay and visuals") + ": " + on(opt.settings.energyAnim), AEnergyAnim},
                 {lang::tr("Energy barrier animation") + ": " + on(opt.settings.enhBarrier), AEnhBarrier, opt.settings.energyAnim},
                 {lang::tr("Rippling water, not finished yet") + ": " + on(opt.settings.enhWater), AEnhWater, opt.settings.energyAnim},
                 {lang::tr("Hostages run to the helicopter") + ": " + on(opt.settings.enhHostages), AEnhHostages, opt.settings.energyAnim},
                 {lang::tr("Sky fades into the fog") + ": " + on(opt.settings.enhSky), AEnhSky, opt.settings.energyAnim},
                 {lang::tr("Soften landscape texture seams") + ": " + on(opt.settings.enhSeams), AEnhSeams, opt.settings.energyAnim},
                 {lang::tr("Save at missions that do not save") + ": " + on(opt.settings.enhSaveAll), AEnhSaveAll, opt.settings.energyAnim},
                 {lang::tr("Extras cannot be locked onto") + ": " + on(opt.settings.enhNoExtraLock), AEnhNoExtraLock, opt.settings.energyAnim},
                 {gfx.get(16), ABack}};
        } else if (page == Sound) {
            auto trim = [](std::string s) { size_t a = s.find_first_not_of(' '); return a == std::string::npos ? s : s.substr(a); };
            v = {{trim(gfx.get(88)) + " " + gfx.get(opt.settings.music ? 94 : 96), AMusic},
                 {trim(gfx.get(89)) + " " + std::to_string(opt.settings.musicVolume) + "%", AMusicVol},
                 {trim(gfx.get(90)) + " " + std::to_string(opt.settings.sfxVolume) + "%", ASfxVol},
                 {trim(gfx.get(169)) + " " + gfx.get(170 + opt.settings.briefing), ABriefing},
                 {gfx.get(16), ABack}};
        }
        return v;
    };
    auto heading = [&]() {
        switch (page) {
        case Main: return gfx.get(0);
        case Areas: return gfx.get(143);
        case Missions: return gfx.get(150);
        case Confirm: return gfx.get(confirmText);
        case Options: return gfx.get(55);
        case Levels: return lang::tr("Level select");
        case Sound: return gfx.get(86);
        case Detail: return gfx.get(123);
        case Enhanced: return lang::tr("Enhanced gameplay and visuals");
        case Keys: return gfx.get(10);
        case Pad: return lang::tr("Controller setup");
        case Cheats: return lang::tr("Cheats");
        case NetMaps: return lang::tr("Network maps");
        default: return std::string();
        }
    };
    auto applyVolumes = [&]() {
        audio.masterVolume = 0.8f * float(opt.settings.sfxVolume) / 100.f;
        audio.musicVolume = 0.55f * float(opt.settings.musicVolume) / 100.f / std::max(0.01f, audio.masterVolume);
    };
    applyVolumes();
    auto newGameState = [&]() {
        opt.netMap.clear(); opt.netBots = 0; opt.level = 1; opt.mission = "MISS_01.SCR"; opt.carryScore = 0; opt.carryTicks = 0; opt.haveArms = false; opt.load = nullptr;
    };
    // layout in the 640x480 picture: content panel x 130..620, y 20..465
    const float panelX0 = 140, panelX1 = 610;
    auto rowH = [&]() { return page == Missions ? 21.f : page == Keys ? 16.f : page == Pad ? 15.f : 30.f; };   // Keys: 18 rows; Pad: 16 buttons, 4 sticks, on/off, reset, back
    auto firstY = [&]() { return page == Keys || page == Pad ? 100.f : 130.f; };
    // CHOOSE PILOT: the four portraits of PLAYER.DAT
    const float pq[4][2] = {{10, 8}, {330, 8}, {10, 248}, {330, 248}};
    const float pw = 300, ph = 225;
    int pilotHover = pilot;
    titleShown = true;
    bool quit = false, start = false;
    SDL_SetRelativeMouseMode(SDL_FALSE);
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);
    const Uint32 menuStart = SDL_GetTicks();
    float s = 1, ox = 0;
    int mx = -1, my = -1;
    auto goMain = [&](int item) { page = Main; sel = item; };
    Uint32 prevTicks = SDL_GetTicks();
    float menuTime = 0;                              // drives the rotating logo
    while (!quit && !start) {
        touch::show(touch::Menu);
        {
            Uint32 now = SDL_GetTicks();
            float dt = float(now - prevTicks) / 1000.f; prevTicks = now;
            menuTime += dt;
            if (page != timedPage) { timedPage = page; pageTime = 0; } else pageTime += dt;
        }
        int w, h; SDL_GL_GetDrawableSize(win, &w, &h);
        s = float(h) / 480.f; ox = (float(w) - 640.f * s) * 0.5f;
        if (ox < 0) { s = float(w) / 640.f; ox = 0; }
        auto list = items();
        auto toVirtual = [&](int px, int py, float& vx, float& vy) {
            int dw, dh, ww, wh; SDL_GL_GetDrawableSize(win, &dw, &dh); SDL_GetWindowSize(win, &ww, &wh);
            vx = (float(px * dw / std::max(1, ww)) - ox) / s; vy = float(py * dh / std::max(1, wh)) / s;
        };
        auto hit = [&](float vx, float vy) {
            if (vx < panelX0 || vx > panelX1) return -1;
            int i = int(std::floor((vy - firstY() + 4.f) / rowH()));
            return i >= 0 && i < int(list.size()) ? i : -1;
        };
        auto pilotAt = [&](float vx, float vy) {
            for (int p = 0; p < 4; p++) if (vx >= pq[p][0] && vx < pq[p][0] + pw && vy >= pq[p][1] && vy < pq[p][1] + ph) return p;
            return -1;
        };
        auto adjust = [&](int a, int dir) {
            if (a == ABriefing) { opt.settings.briefing = (opt.settings.briefing + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings); return; }
            if (a >= AStick0 && a < AStick0 + SCount) {          // left / right: cycle - , LEFT X, LEFT X INV, ... RIGHT Y INV
                int& b = opt.settings.stick[a - AStick0];
                b = (b + 1 + (dir > 0 ? 1 : 8)) % 9 - 1;
                profile::saveSettings(opt.settings); return;
            }
            if (a == ARumble) {
                opt.settings.rumble = (opt.settings.rumble + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings);
                pad::setRumbleScale(opt.settings.rumble * 0.5f); pad::rumble(0.6f, 250);       // test pulse
                return;
            }
            if (a == AHdTex) { opt.settings.hdTextures = !opt.settings.hdTextures; profile::saveSettings(opt.settings); return; }
            if (a == AEnergyAnim) { opt.settings.energyAnim = !opt.settings.energyAnim; profile::saveSettings(opt.settings); return; }
            if (a == ANetVehicle) { opt.settings.netTank = !opt.settings.netTank; profile::saveSettings(opt.settings); return; }
            if (a == ANetBots) { opt.settings.netBots = (opt.settings.netBots + (dir > 0 ? 1 : 3)) % 4; profile::saveSettings(opt.settings); return; }
            if (a == ANetObjective) { opt.settings.netObjective = (opt.settings.netObjective - 1 + (dir > 0 ? 1 : 6)) % 7 + 1; profile::saveSettings(opt.settings); return; }
            if (a == ANetSkill) { opt.settings.netSkill = (opt.settings.netSkill + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings); return; }
            if (a == ANetCeiling) { opt.settings.netCeiling = !opt.settings.netCeiling; profile::saveSettings(opt.settings); return; }
            if (a == ANetBotVeh) { opt.settings.netBotVehicle = (opt.settings.netBotVehicle + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings); return; }
            if (a == ANetExtras) { opt.settings.netExtras = (opt.settings.netExtras + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings); return; }
            if (a == ANetCollide) { opt.settings.netCollide = !opt.settings.netCollide; profile::saveSettings(opt.settings); return; }
            if (a >= AEnhBarrier && a <= AEnhNoExtraLock) {
                bool& b = a == AEnhBarrier ? opt.settings.enhBarrier : a == AEnhWater ? opt.settings.enhWater : a == AEnhHostages ? opt.settings.enhHostages : a == AEnhSky ? opt.settings.enhSky : a == AEnhSeams ? opt.settings.enhSeams : a == AEnhSaveAll ? opt.settings.enhSaveAll : opt.settings.enhNoExtraLock;
                b = !b; profile::saveSettings(opt.settings); return;
            }
            if (a == ALanguage) {                     // OpenAssault: text language, the menu texts reload at once
                auto v = lang::available();
                auto it = std::find(v.begin(), v.end(), lang::code());
                size_t k = it == v.end() ? 0 : size_t(it - v.begin());
                k = (k + (dir > 0 ? 1 : v.size() - 1)) % v.size();
                opt.settings.language = v[k]; lang::set(v[k]); profile::saveSettings(opt.settings);
                gfx = TextDB(); gfx.load(fs, "DATA\\MENU\\TEXT\\GFX.CHR");
                return;
            }
            if (a == AFullscreen) { setFullscreen(win, opt.settings, !opt.settings.fullscreen); return; }
            if (a == AWinSize) {
                auto v = windowModes();
                size_t k = 0;
                for (size_t q = 0; q < v.size(); q++)       // the current size, or the largest listed one below it
                    if (v[q].first <= opt.settings.windowW && v[q].second <= opt.settings.windowH) k = q;
                k = (k + (dir > 0 ? 1 : v.size() - 1)) % v.size();
                opt.settings.windowW = v[k].first; opt.settings.windowH = v[k].second;
                if (!opt.settings.fullscreen) applyVideo(win, opt.settings);
                profile::saveSettings(opt.settings); return;
            }
            if (a == AFullSize) {                       // Desktop, then the display's modes
                auto v = fullscreenModes();
                int cur = 0;                            // 0 = desktop, 1.. = v[cur - 1]
                for (size_t q = 0; q < v.size(); q++) if (v[q].first == opt.settings.fullW && v[q].second == opt.settings.fullH) cur = int(q) + 1;
                int n = int(v.size()) + 1;
                cur = (cur + (dir > 0 ? 1 : n - 1)) % n;
                opt.settings.fullW = cur ? v[size_t(cur - 1)].first : 0; opt.settings.fullH = cur ? v[size_t(cur - 1)].second : 0;
                if (opt.settings.fullscreen) applyVideo(win, opt.settings);
                profile::saveSettings(opt.settings); return;
            }
            if (a == AViewDist) { opt.settings.viewDistance = std::clamp(opt.settings.viewDistance + dir * 25, 50, 500); profile::saveSettings(opt.settings); return; }
            if (a == AViewRange) { opt.settings.viewRange = (opt.settings.viewRange + (dir > 0 ? 1 : 2)) % 3; profile::saveSettings(opt.settings); return; }
            if (a == AMusic) { opt.settings.music = !opt.settings.music; if (opt.settings.music) audio.playMusic(musicTrack(fs, "TITEL"), true); else audio.stopMusic(); }
            else if (a == AMusicVol) opt.settings.musicVolume = std::clamp(opt.settings.musicVolume + dir * 10, 0, 100);
            else if (a == ASfxVol) { opt.settings.sfxVolume = std::clamp(opt.settings.sfxVolume + dir * 10, 0, 100); }
            else return;
            applyVolumes();
            profile::saveSettings(opt.settings);
        };
        // start screens: Blue Byte 170 ticks, MPATH 100 ticks (timer 0x261044), a key or click leaves them earlier
        auto nextStart = [&]() { page = page == Logo && mplayer.tex >= 0 ? MPlayer : Title; };
        auto activate = [&](int i) {
            if (page == Logo || page == MPlayer) { nextStart(); return; }
            if (page == Title) {
                // a fresh start asks for the pilot first (the Pilot page is the original's first menu after the title)
                static bool pilotAsked = false;
                if (!pilotAsked) { pilotAsked = true; page = Pilot; pilotHover = pilot; return; }
                goMain(0); return;
            }
            if (page == Credits) { goMain(6); return; }
            if (page == TopTen) { if (entering < 0) goMain(4); return; }
            if (page == Pilot) {
                if (i >= 0 && i < 4) { pilot = i; profile::saveSettings(opt.settings); }
                goMain(2); return;
            }
            if (i < 0 || i >= int(list.size()) || !list[size_t(i)].enabled) return;
            int a = list[size_t(i)].action;
            if (a == ANew) {
                auto begin = [&]() { profile::erase(pilot); newGameState(); opt.difficulty = pilot; start = true; };
                SaveGame cur;
                // 0xa0dde: a pilot with progress is asked first; New Game deletes his savegames
                if (profile::latest(pilot, cur) && (cur.level != 1 || cur.mission != 1)) {
                    confirmYes = begin; confirmBack = Main; confirmText = 53; page = Confirm; sel = 1;
                } else begin();
            }
            else if (a == ALevels) { page = Levels; sel = 0; }
            else if (a == ANet) { page = NetMaps; sel = 0; }
            else if (a == ANetVehicle) { opt.settings.netTank = !opt.settings.netTank; profile::saveSettings(opt.settings); }
            else if (a == ANetBots) { opt.settings.netBots = (opt.settings.netBots + 1) % 4; profile::saveSettings(opt.settings); }
            else if (a == ANetObjective) { opt.settings.netObjective = opt.settings.netObjective % 7 + 1; profile::saveSettings(opt.settings); }
            else if (a == ANetSkill) { opt.settings.netSkill = (opt.settings.netSkill + 1) % 3; profile::saveSettings(opt.settings); }
            else if (a == ANetCeiling) { opt.settings.netCeiling = !opt.settings.netCeiling; profile::saveSettings(opt.settings); }
            else if (a == ANetBotVeh) { opt.settings.netBotVehicle = (opt.settings.netBotVehicle + 1) % 3; profile::saveSettings(opt.settings); }
            else if (a == ANetExtras) { opt.settings.netExtras = (opt.settings.netExtras + 1) % 3; profile::saveSettings(opt.settings); }
            else if (a == ANetCollide) { opt.settings.netCollide = !opt.settings.netCollide; profile::saveSettings(opt.settings); }
            else if (a >= ANetMap0 && a < ANetMap0 + 4) {          // free flight on a network map: no missions, no savegames
                newGameState();
                opt.difficulty = pilot; opt.netMap = kNetMaps[a - ANetMap0];
                opt.netBots = opt.settings.netBots; opt.netObjective = opt.settings.netObjective; opt.netSkill = opt.settings.netSkill;
                start = true;
            }
            else if (a > ALevel0 && a <= ALevel0 + 6) {            // start the chosen level at its first mission with fresh equipment
                newGameState();
                opt.difficulty = pilot; opt.level = a - ALevel0; opt.mission = "MISS_01.SCR";
                start = true;
            }
            else if (a == ALoad) { saves = profile::list(pilot); page = Areas; sel = 0; }
            else if (a == APilot) { page = Pilot; pilotHover = pilot; }
            else if (a == AOptions) { page = Options; sel = 0; }
            else if (a == ASound) { page = Sound; sel = 0; }
            else if (a == ADetail) { page = Detail; sel = 0; }
            else if (a == AEnhanced) { page = Enhanced; sel = 0; }
            else if (a == AKeys) { page = Keys; sel = 0; capturing = -1; }
            else if (a == ACheats) { page = Cheats; sel = 0; }
            else if (a == AInfHealth) { opt.settings.infHealth = !opt.settings.infHealth; profile::saveSettings(opt.settings); }
            else if (a == AInfAmmo) { opt.settings.infAmmo = !opt.settings.infAmmo; profile::saveSettings(opt.settings); }
            else if (a == APad) { page = Pad; sel = 0; capturing = -1; capturingStick = -1; }
            else if (a == AStickOn) {
                int& h = opt.settings.stick[SHeight];
                if (h >= 0) h = -1;
                else { h = SDL_CONTROLLER_AXIS_RIGHTY * 2; for (int q = 0; q < SCount; q++) if (q != SHeight && opt.settings.stick[q] >= 0 && opt.settings.stick[q] / 2 == h / 2) opt.settings.stick[q] = -1; }
                profile::saveSettings(opt.settings);
            }
            else if (a == AResetPad) { defaultPad(opt.settings.pad); defaultSticks(opt.settings.stick); profile::saveSettings(opt.settings); }
            else if (a == AResetKeys) { defaultControls(opt.settings.keys); profile::saveSettings(opt.settings); }
            else if (a >= AKey0 && a < AKey0 + CControlCount) capturing = a - AKey0;
            else if (a >= AStick0 && a < AStick0 + SCount) capturingStick = a - AStick0;
            else if (a == AMusic || a == AMusicVol || a == ASfxVol || a == AViewRange || a == ABriefing) adjust(a, 1);
            else if (a == AFullscreen || a == AHdTex || a == AEnergyAnim || (a >= AEnhBarrier && a <= AEnhNoExtraLock) || a == ARumble || a == ALanguage || a == AWinSize || a == AFullSize) adjust(a, 1);
            else if (a == AViewDist) adjust(a, opt.settings.viewDistance >= 500 ? -18 : 1);
            else if (a == ATop) { top = profile::loadTop(); page = TopTen; }
            else if (a == ACredits) page = Credits;
            else if (a == AQuit) quit = true;
            else if (a == AYes) { auto f = confirmYes; page = confirmBack; sel = 0; if (f) f(); }
            else if (a == ANo) { page = confirmBack; sel = 0; if (confirmBack == Pilot) pilotHover = pilot; }
            else if (a == ABack) {
                if (page == Missions) { page = Areas; sel = 0; }
                else if (page == Levels) { page = Cheats; sel = 0; }
                else if (page == Cheats) goMain(7);
                else if (page == NetMaps) goMain(5);
                else if (page == Enhanced) { page = Options; sel = 7; }
                else if (page == Sound || page == Detail || page == Keys || page == Pad) { sel = page == Detail ? 2 : page == Keys ? 3 : page == Pad ? 4 : 0; page = Options; }
                else goMain(page == Options ? 3 : 1);
            }
            else if (a >= AMission0) {
                int m = a - AMission0;
                newGameState();
                opt.difficulty = pilot; opt.level = area; opt.mission = missions[size_t(m)];
                if (!opt.allMissions && profile::read(pilot, area, missionNo[size_t(m)], loaded)) {
                    opt.carryScore = loaded.score; opt.carryTicks = loaded.playTicks; opt.carryArms = loaded.arms; opt.haveArms = true;
                    opt.mission = loaded.missionFile;
                    if (loaded.hasWorld) opt.load = &loaded;
                }
                start = true;
            }
            else if (a > AArea0) {
                area = a - AArea0; listMissions(area);
                char d[32]; std::snprintf(d, sizeof d, "DATA\\LEVEL%02d", area);
                if (!fs.resolve(d) || missions.empty()) return;
                page = Missions; sel = 0;
            }
        };
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (fullscreenKey(e)) { setFullscreen(win, opt.settings, !opt.settings.fullscreen); continue; }
            pad::event(e);
            if (capturingStick >= 0) {                              // move a stick to assign it, Esc / B / Start cancel
                int ax = pad::stickMoved(e);
                bool cancel = (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) || pad::lastPressed() == SDL_CONTROLLER_BUTTON_B || pad::lastPressed() == SDL_CONTROLLER_BUTTON_START;
                if (ax >= 0) {
                    for (int s = 0; s < SCount; s++) if (s != capturingStick && opt.settings.stick[s] >= 0 && opt.settings.stick[s] / 2 == ax) opt.settings.stick[s] = -1;
                    opt.settings.stick[capturingStick] = ax * 2;
                    profile::saveSettings(opt.settings);
                }
                if (ax >= 0 || cancel) { capturingStick = -1; continue; }
                if (e.type == SDL_KEYDOWN || e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERAXISMOTION) continue;
            }
            if (page == Pad && capturing >= 0 && e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) { capturing = -1; continue; }
            if (page == Pad && capturing >= 0 && pad::lastPressed() >= 0) {      // ADJUST CONTROLS with a controller button (Start cancels)
                int b = pad::lastPressed();
                if (b != SDL_CONTROLLER_BUTTON_START) {
                    int v = pad::kPad + b;
                    for (int c = 0; c < CControlCount; c++) if (opt.settings.pad[c] == v) opt.settings.pad[c] = 0;
                    opt.settings.pad[capturing] = v;
                    profile::saveSettings(opt.settings);
                }
                capturing = -1;
                continue;
            }
            if (capturing < 0 || page == Pad) if (SDL_Keycode pk = pad::menuKey(e, false)) e = keyEvent(pk);
            if (e.type == SDL_QUIT) quit = true;
            else if (e.type == SDL_TEXTINPUT && entering >= 0) {
                for (const char* c = e.text.text; *c; c++)
                    if (entryName.size() < 13 && *c >= 32 && *c < 127) entryName += char(std::toupper((unsigned char)*c));
                top[size_t(entering)].name = entryName;
            } else if (page == Keys && capturing >= 0 && (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN)) {
                // ADJUST CONTROLS: the pressed key / button becomes the first key of the function (the old one the second);
                // Esc cancels, Backspace clears the function
                int v = e.type == SDL_KEYDOWN ? int(e.key.keysym.scancode) : kMouse + e.button.button;
                if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) { capturing = -1; continue; }
                int* slot = opt.settings.keys[capturing];
                if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE) { slot[0] = slot[1] = 0; }
                else if (slot[0] != v) { slot[1] = slot[0]; slot[0] = v; }
                for (int c = 0; c < CControlCount; c++)          // a key does one thing only
                    if (c != capturing) for (int q = 0; q < 2; q++) if (opt.settings.keys[c][q] == v) opt.settings.keys[c][q] = 0;
                if (slot[1] == v) slot[1] = 0;
                capturing = -1;
                profile::saveSettings(opt.settings);
                continue;
            } else if (e.type == SDL_KEYDOWN) {
                SDL_Keycode k = e.key.keysym.sym;
                if (page == Main && entering < 0) {      // 0xa0458: typed codes in the main menu
                    static std::string typed;
                    if (k >= 32 && k < 127) { typed += char(k); if (typed.size() > 16) typed.erase(0, typed.size() - 16); }
                    auto ends = [&](const char* c) { std::string x = c; return typed.size() >= x.size() && typed.compare(typed.size() - x.size(), x.size(), x) == 0; };
                    // every code plays speech 0x64 (SPEAK_E\121.WAV, 0x58060); "level6 " only toggles 0x253c12,
                    // which nothing in the exe reads
                    auto cheatSound = [&]() { if (audio.ok()) audio.play(audio.sound("SPEAK_E\\121.WAV"), 1.f, 0.f, false); };
                    if (ends("oh dear")) { opt.cheats = true; typed.clear(); cheatSound(); }
                    if (ends("level6 ")) { opt.level6 = !opt.level6; typed.clear(); cheatSound(); }
                    if (ends("fps")) { opt.showFps = !opt.showFps; typed.clear(); cheatSound(); }
                    if (ends("emertxe")) { opt.assault = !opt.assault; typed.clear(); cheatSound(); }
                    // with the cheats on, Alt+1..6 starts that operation area (0xa0748)
                    if (opt.cheats && (e.key.keysym.mod & KMOD_ALT) && k >= SDLK_1 && k <= SDLK_6) {
                        newGameState(); opt.difficulty = pilot; opt.level = int(k - SDLK_0); start = true; continue;
                    }
                }
                if (entering >= 0) {
                    if (k == SDLK_BACKSPACE && !entryName.empty()) entryName.pop_back();
                    else if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_ESCAPE) {
                        if (entryName.empty()) entryName = "PILOT";
                        top[size_t(entering)].name = entryName;
                        profile::saveTop(top);
                        entering = -1; SDL_StopTextInput();
                        continue;
                    }
                    top[size_t(entering)].name = entryName;
                    continue;
                }
                if (page == Title || page == Credits || page == TopTen || page == Logo || page == MPlayer) { activate(0); continue; }
                if (page == Pilot) {
                    // arrows move between the four portraits; Enter picks; Delete clears the pilot's games
                    if (k == SDLK_LEFT || k == SDLK_RIGHT) pilotHover ^= 1;
                    else if (k == SDLK_UP || k == SDLK_DOWN) pilotHover ^= 2;
                    else if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_SPACE) activate(pilotHover);
                    else if (k == SDLK_ESCAPE) activate(-1);
                    else if (k == SDLK_DELETE) {
                        int victim = pilotHover;
                        confirmYes = [&, victim]() { profile::erase(victim); };
                        confirmBack = Pilot; confirmText = 130; page = Confirm; sel = 1;
                    }
                    continue;
                }
                auto step = [&](int d) {
                    int n = int(list.size());
                    for (int t = 0; t < n; t++) { sel = (sel + d + n) % n; if (list[size_t(sel)].enabled) break; }
                };
                if (k == SDLK_UP) step(-1);
                else if (k == SDLK_DOWN) step(1);
                else if (k == SDLK_LEFT || k == SDLK_RIGHT) { if (sel < int(list.size())) adjust(list[size_t(sel)].action, k == SDLK_LEFT ? -1 : 1); }
                else if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_SPACE) activate(sel);
                else if (k == SDLK_ESCAPE) {
                    if (page == Main) sel = int(list.size()) - 1;
                    else if (page == Confirm) activate(1);
                    else activate(int(list.size()) - 1);
                }
            } else if (e.type == SDL_MOUSEMOTION) {
                if (SDL_GetTicks() - menuStart < 400) continue;              // ignore the warp after leaving relative mode
                mx = e.motion.x; my = e.motion.y;
                float vx, vy; toVirtual(mx, my, vx, vy);
                if (page == Pilot) { int p = pilotAt(vx, vy); if (p >= 0) pilotHover = p; continue; }
                int i = hit(vx, vy);
                if (i >= 0 && list[size_t(i)].enabled) sel = i;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && (e.button.button == SDL_BUTTON_LEFT || e.button.button == SDL_BUTTON_RIGHT)) {
                if (entering >= 0) continue;
                if (page == Title || page == Credits || page == TopTen || page == Logo || page == MPlayer) { activate(0); continue; }
                float vx, vy; toVirtual(e.button.x, e.button.y, vx, vy);
                if (page == Pilot) { activate(pilotAt(vx, vy)); continue; }
                int i = hit(vx, vy);
                if (i < 0) continue;
                int a = list[size_t(i)].action;
                if (a == AMusicVol || a == ASfxVol || a == AViewDist)          // a finger has no right button: the row's left half is less
                    adjust(a, e.button.which == SDL_TOUCH_MOUSEID ? (vx < (panelX0 + panelX1) * 0.5f ? -1 : 1) : e.button.button == SDL_BUTTON_LEFT ? 1 : -1);
                else if (e.button.button == SDL_BUTTON_LEFT) activate(i);
            }
        }
        if (quit || start) break;
        if ((page == Logo && pageTime >= 170.f / 60.f) || (page == MPlayer && pageTime >= 100.f / 60.f)) nextStart();
        list = items();
        if (sel >= int(list.size()) || (sel >= 0 && !list[size_t(sel)].enabled)) {
            sel = 0;
            while (sel < int(list.size()) - 1 && !list[size_t(sel)].enabled) sel++;
        }
        // draw
        std::vector<Renderer::HudQuad> q;
        text.sx = text.sy = s;
        auto blit = [&](const Img& i, float x0, float y0, float x1, float y1) {
            if (i.tex < 0) return;
            Renderer::HudQuad b{x0 * s, y0 * s, x1 * s, y1 * s, {255, 255, 255, 255}};
            b.font = i.tex; b.u0 = 0; b.u1 = 1; b.v0 = 0; b.v1 = 1;
            q.push_back(b);
        };
        auto pic = [&](const Img& i) { blit(i, 0, 0, 640, 480); };
        auto pilotCorner = [&]() {        // the chosen pilot in the top left frame (MENU.DAT shows the first one)
            if (pilot > 0 && portrait[pilot].tex >= 0) blit(portrait[pilot], 0, 0, float(portrait[pilot].f.texW), float(portrait[pilot].f.texH));
        };
        const uint8_t white[4] = {255, 255, 255, 255};
        const float cx = (panelX0 + panelX1) * 0.5f;
        auto headLine = [&](const std::string& hd, float y) {
            float hw = text.width(fHead, hd);
            text.draw(q, fHead, hd, cx - hw / 2, y, white);
            if (line.tex >= 0) blit(line, cx - 210.f, y + 30.f, cx + 211.f, y + 33.f);
        };
        auto centred = [&](const TextPainter::Face& f, const std::string& t, float y) { text.draw(q, f, t, 320.f - text.width(f, t) / 2, y, white); };
        if (page == Logo) pic(blueByte);
        else if (page == MPlayer) { pic(mplayer); centred(fItem, gfx.get(182), 431); }     // 0xa0032: GFX 182 "Press any key..."
        else if (page == Title) {
            pic(title);
            centred(fItem, gfx.get(182), 460);                                                // 0xa0160
            text.draw(q, fPilot, "VERSION R 1.2.3 3DFX", 4, 470, white);                    // 0xa0194 (PILOTFNT)
        } else if (page == Credits) pic(credits.tex >= 0 ? credits : title);
        else if (page == Pilot) {
            pic(player);
            for (int p = 0; p < 4; p++) {
                float x0 = pq[p][0], y0 = pq[p][1];
                if (p != pilotHover) text.box(q, x0, y0, x0 + pw, y0 + ph, std::array<uint8_t, 4>{0, 0, 0, 110}.data());
                // 0x9eaa1: difficulty under the badge, then area / mission / points of the pilot's game
                std::string diff = gfx.get(188 + p);
                text.draw(q, fPilot, diff, x0 + 44 - text.width(fPilot, diff) / 2, y0 + 216, white);
                SaveGame g; int lvl = 1, mis = 1, pts = 0;
                if (profile::latest(p, g)) { lvl = g.level; mis = g.mission; pts = g.score; }
                std::string areaText = gfx.get(100 + lvl) + " " + gfx.get(296) + " " + std::to_string(profile::areaLimit(p));   // GFX 296 "of"
                text.draw(q, fPilot, areaText, x0 + 114, y0 + 199, white);
                text.draw(q, fPilot, gfx.get(150 + std::min(mis, 16)), x0 + 114, y0 + 208, white);
                text.draw(q, fPilot, gfx.get(181) + " " + std::to_string(pts), x0 + 114, y0 + 217, white);
                if (p == pilot) {
                    const uint8_t sel4[4] = {255, 210, 60, 255};
                    text.box(q, x0, y0, x0 + pw, y0 + 2, sel4); text.box(q, x0, y0 + ph - 2, x0 + pw, y0 + ph, sel4);
                    text.box(q, x0, y0, x0 + 2, y0 + ph, sel4); text.box(q, x0 + pw - 2, y0, x0 + pw, y0 + ph, sel4);
                }
            }
        } else if (page == TopTen) {
            pic(hiscore.tex >= 0 ? hiscore : back);
            pilotCorner();
            headLine(gfx.get(413), 50);
            const float cw = 9.f, x0 = panelX0 + 6;
            text.draw(q, fDark, gfx.get(414), x0 + cw * 4, 106, white);
            text.draw(q, fDark, gfx.get(415), x0 + cw * 19, 106, white);
            text.draw(q, fDark, gfx.get(416), x0 + cw * 31, 106, white);
            for (int i = 0; i < 10 && i < int(top.size()); i++) {
                const HiScore& hs = top[size_t(i)];
                std::string nm = hs.name;
                bool blink = i == entering && (SDL_GetTicks() / 300) % 2 == 0;
                if (i == entering) nm += blink ? "_" : " ";
                char buf[96];
                std::snprintf(buf, sizeof buf, "%2d.", i + 1);
                float y = 136.f + float(i) * 26.f;
                const auto& f = i == entering ? fItem : fDark;
                text.draw(q, f, buf, x0, y, white);
                std::string dots = nm; while (dots.size() < 13) dots += '.';
                text.draw(q, f, dots, x0 + cw * 4, y, white);
                std::snprintf(buf, sizeof buf, "%07d", hs.score);
                text.draw(q, f, buf, x0 + cw * 19, y, white);
                text.draw(q, f, gfx.get(188 + std::clamp(hs.diff, 0, 3)), x0 + cw * 31, y, white);
            }
        } else {
            pic(back);
            pilotCorner();
            headLine(heading(), 62);
            {   // 0xa17ef: two copies of the rotating logo beside the heading; the counter grows by 8 per menu frame up
                // to 0x200 and the frame is counter/16 (here 60 frames a second). They stand 100 pixels from the
                // centre (130 with the French texts); a translated heading wider than that pushes them out to 130.
                const Img& lg = logo[int(menuTime * 30.f) % 32];
                if (lg.tex >= 0) {
                    float lw = float(lg.f.texW), lh = float(lg.f.texH), ly = 62.f + 12.f - lh / 2;
                    const float half = text.width(fHead, heading()) / 2;
                    float d = std::max(half > 68.f ? 130.f : 100.f, half + 8.f + lw / 2);     // never over the heading
                    blit(lg, cx - d - lw / 2, ly, cx - d + lw / 2, ly + lh);
                    blit(lg, cx + d - lw / 2, ly, cx + d + lw / 2, ly + lh);
                }
            }
            if (page == Main && opt.cheats) text.draw(q, fDark, lang::tr("CHEAT CODES ACTIVATED"), 40, 460, white);
            if (page == Main && opt.assault) text.draw(q, fDark, lang::tr("ASSAULT MODE ACTIVATED"), 40, 446, white);
            for (size_t i = 0; i < list.size(); i++) {
                const auto& f = !list[i].enabled ? fUsel : int(i) == sel ? fItem : fDark;
                float iw = text.width(f, list[i].label);
                text.draw(q, f, list[i].label, cx - iw / 2, firstY() + float(i) * rowH(), white);
            }
        }
        for (auto& x : q) { x.x0 += ox; x.x1 += ox; }
        gl::Viewport(0, 0, w, h);
        gl::ClearColor(0, 0, 0, 1);
        gl::Clear(gl::COLOR_BUFFER_BIT | gl::DEPTH_BUFFER_BIT);
        r.drawHud(q, w, h);
        if (const char* shot = std::getenv("XA_MENUSHOT")) {           // testing: XA_MENUSHOT=file.bmp [XA_MENUPAGE=n]
            static int frames = 0;
            if (frames == 0) {
                if (const char* pg = std::getenv("XA_MENUPAGE")) {
                    page = Page(std::atoi(pg));
                    if (page == Areas || page == Missions) { saves = profile::list(pilot); area = 1; listMissions(1); }
                }
                if (const char* nm = std::getenv("XA_MENUNAME")) { entering = 2; top.insert(top.begin() + 2, HiScore{nm, 420000, pilot}); top.resize(10); page = TopTen; }
            }
            if (++frames == 3) {
                std::vector<uint8_t> px(size_t(w) * h * 4);
                gl::ReadPixels(0, 0, w, h, gl::RGBA, gl::UNSIGNED_BYTE, px.data());
                SDL_Surface* sf = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ABGR8888);
                for (int y = 0; y < h; y++) std::memcpy((uint8_t*)sf->pixels + y * sf->pitch, &px[size_t(h - 1 - y) * w * 4], size_t(w) * 4);
                SDL_SaveBMP(sf, shot); SDL_FreeSurface(sf);
                quit = true;
            }
        }
        SDL_GL_SwapWindow(win);
    }
    if (entering >= 0) { SDL_StopTextInput(); top[size_t(entering)].name = entryName.empty() ? "PILOT" : entryName; profile::saveTop(top); }
    if (audio.ok()) audio.stopMusic();
    opt.difficulty = pilot;
    return !quit;
}

enum { RunQuit = 0, RunMenu = 1, RunNextLevel = 2 };

// The pilot's nickname for the network game: GFX 184..187 (Kevin "Hotshot" Rodgers ...) -> Hotshot
static std::string pilotNick(GameFS& fs, int pilot) {
    static const char* const kNick[4] = {"Hotshot", "Vampire", "Piecemaker", "Viper"};
    TextDB gfxText;
    gfxText.load(fs, "DATA\\MENU\\TEXT\\GFX.CHR");
    std::string n = gfxText.get(184 + (pilot & 3));
    size_t a = n.find('"'), b = n.rfind('"');
    return a != std::string::npos && b > a + 1 ? n.substr(a + 1, b - a - 1) : std::string(kNick[pilot & 3]);
}

// The network game's lobby (docs/NETWORK_PLAN.md, milestone 3), before the game: the host waits for the players,
// a client asks for a slot and waits for the start. Returns false if the game cannot go on (message shown).
static bool netLobby(Options& opt, GameFS& fs) {
    auto now = [] { return double(SDL_GetTicks()) / 1000.0; };
    auto pump = [] { SDL_Event e; while (SDL_PollEvent(&e)) if (e.type == SDL_QUIT) return false; return true; };
    const int pilot = std::clamp(opt.difficulty, 0, 3);
    const std::string myName = pilotNick(fs, pilot);
    const bool tank = opt.settings.netTank || std::getenv("XA_NETTANK");
    std::string err;
    const double t0 = now();
    if (opt.netHost) {
        if (!gNet.host(uint16_t(opt.netPort), myName, tank, err)) { fatal("Could not open the network game on port %d: %s", opt.netPort, err.c_str()); return false; }
        gNet.info.map = opt.netMap; gNet.info.objective = opt.netObjective; gNet.info.ceiling = opt.settings.netCeiling;
        gNet.info.extras = opt.settings.netExtras; gNet.info.collision = opt.settings.netCollide;
        std::printf("Net host: %s on port %u, waiting for %d players\n", opt.netMap.c_str(), unsigned(gNet.localPort()), opt.netPlayers);
        const char* ws = std::getenv("XA_NETWAIT");                  // seconds to wait for the players (default 120)
        const double wait = ws ? std::atof(ws) : 120.0;
        int humans = 1;
        while (now() - t0 < wait) {
            gNet.poll(now());
            int n = 0;
            for (const auto& sl : gNet.info.slots) if (sl.used && !sl.bot) n++;
            if (n != humans) {
                humans = n;
                std::printf("Net lobby:");
                for (int k = 0; k < net::kSlots; k++) if (gNet.info.slots[k].used) std::printf(" %d=%s", k, gNet.info.slots[k].name.c_str());
                std::printf("\n");
            }
            if (n >= opt.netPlayers) break;
            if (!pump()) return false;
            SDL_Delay(10);
        }
        // bot names: the pilots' nicknames not used by a player who has joined (two players with one name are confusing)
        std::vector<std::string> botNames;
        for (int k = 1; k <= 3; k++) {
            const std::string nm = pilotNick(fs, (pilot + k) % 4);
            bool taken = false;
            for (const auto& sl : gNet.info.slots) if (sl.used && !sl.bot && sl.name == nm) taken = true;
            if (!taken) botNames.push_back(nm);
        }
        for (int k = 0; botNames.size() < 3 && k < 4; k++) {   // all taken: any others that no player uses
            const std::string nm = pilotNick(fs, k);
            bool taken = false;
            for (const auto& sl : gNet.info.slots) if (sl.used && sl.name == nm) taken = true;
            if (!taken) botNames.push_back(nm);
        }
        while (botNames.size() < 3) botNames.push_back("BOT" + std::to_string(botNames.size() + 1));
        gNet.reserveBots(opt.netBots, botNames);
        for (int k = 0; k < net::kSlots; k++)
            if (gNet.info.slots[k].bot) gNet.info.slots[k].tank = opt.settings.netBotVehicle == 1 || (opt.settings.netBotVehicle == 2 && k % 2 == 1);
        gNet.startGame();
        std::printf("Net start: %d players, %d bots\n", humans, opt.netBots);
    } else {
        net::Address ha;
        if (!net::parseAddress(opt.netJoin, uint16_t(opt.netPort), ha)) { fatal("Not a network address: %s", opt.netJoin.c_str()); return false; }
        if (!gNet.join(ha, myName, tank, err)) { fatal("Could not open a network socket: %s", err.c_str()); return false; }
        std::printf("Net join: asking %s for a slot\n", net::formatAddress(ha).c_str());
        bool said = false;
        while (!(gNet.welcomed() && gNet.info.started)) {
            gNet.poll(now());
            if (!gNet.rejected().empty()) { fatal("The network game refused to let us in: %s", gNet.rejected().c_str()); return false; }
            if (!gNet.welcomed() && now() - t0 > 15.0) { fatal("No network game answers at %s.", net::formatAddress(ha).c_str()); return false; }
            if (gNet.welcomed() && !said) { said = true; std::printf("Net join: slot %d on %s, waiting for the start\n", gNet.mySlot(), gNet.info.map.c_str()); }
            if (gNet.hostLost(now())) { fatal("The network game's host is gone."); return false; }
            if (!pump()) return false;
            SDL_Delay(10);
        }
        opt.netMap = gNet.info.map; opt.netObjective = gNet.info.objective; opt.settings.netCeiling = gNet.info.ceiling;
        opt.settings.netExtras = gNet.info.extras; opt.settings.netCollide = gNet.info.collision;
        opt.netBots = 0;                     // the host runs the bots; here they are remote players
        std::printf("Net joined: slot %d, map %s, objective %d\n", gNet.mySlot(), opt.netMap.c_str(), opt.netObjective);
    }
    opt.menu = false;
    return true;
}

static int runGame(Options& opt, GameFS& fs, SDL_Window* win, Audio& audio) {
    char lv[64]; std::snprintf(lv, sizeof lv, "DATA\\LEVEL%02d", opt.level);
    if (!opt.netMap.empty()) std::snprintf(lv, sizeof lv, "DATA\\NETWORK\\%s", opt.netMap.c_str());   // free flight on a network map
    if (!fs.resolve(lv)) return fatal("Game data not found: %s", lv), RunQuit;
    int exitCode = RunQuit;
    TextureLib tex; ModelLib models; World world; TypeDB types; DefDB defs; SpriteLib sprites;
    if (!tex.load(fs, lv)) return (fatal("%s", tex.error.c_str()), RunQuit);
    if (!models.load(fs, lv)) return (fatal("%s", models.error.c_str()), RunQuit);
    if (!world.load(fs, lv)) return (fatal("%s", world.error.c_str()), RunQuit);
    types.load(fs, lv);
    defs.load(fs, lv, opt.difficulty);
    sprites.load(fs);
    std::printf("Level %d: %zu textures, %zu models (%d failed), %zu placed objects\n",
                opt.level, tex.pages().size(), models.models().size(), models.failed, world.objects().size());

    Renderer r;
    std::string err;
    if (!r.init(err)) return (fatal("Shader error: %s", err.c_str()), RunQuit);
    r.uploadTextures(tex, &fs, opt.settings.hdTextures && hdPackPresent(fs));
    r.uploadModels(models);
    r.uploadSprites(sprites);
    Font fontSmall, fontBig;
    TextPainter text;
    Hud hud2d;
    hud2d.load(fs, r, !opt.netMap.empty() && (opt.netBots > 0 || gNet.role() != net::Session::Role::None) && opt.model.empty());   // network game: HI_NET cockpit
    if (fontSmall.load(fs, "DATA\\MENU\\FONT\\S_HIGH.DAT")) text.small = {&fontSmall, r.uploadFont(fontSmall.rgba.data(), fontSmall.texW, fontSmall.texH)};
    if (fontBig.load(fs, "DATA\\MENU\\FONT\\B_HIGH.DAT")) text.big = {&fontBig, r.uploadFont(fontBig.rgba.data(), fontBig.texW, fontBig.texH)};
    TextDB missionText, ingameText;
    missionText.load(fs, std::string(lv) + "\\MISSIONS\\MISSION.CHR");
    ingameText.load(fs, "DATA\\GLOBAL\\TEXT\\INGAME.CHR");
    r.setWorld(world, models, types);
    if (!opt.model.empty()) {
        int mi = models.find(opt.model);
        if (mi < 0) return (fatal("Model not found: %s", opt.model.c_str()), RunQuit);
        r.clearInstances();
        r.addInstance(mi, models.models()[size_t(mi)].objClass, {0, 0, 0}, 0);
        if (!opt.haveCam) {
            float rad = std::max(1.f, models.models()[size_t(mi)].radius * r.unitScale);
            opt.haveCam = true;
            float c[5] = {0, -rad * 2.2f, rad * 1.1f, 90, -25};
            std::copy(c, c + 5, opt.cam);
        }
    }
    // Collision-only meshes (*col.3dw) and the sky dome are not drawn by default.
    for (const auto& s : world.sets)
        if (s.find("col.3dw") != std::string::npos || s.rfind("sky", 0) == 0 || isTemplateSet(s)) r.hiddenSets.insert(s);
    { std::string h = opt.hide; for (auto& c : h) if (c == ',') c = ' '; std::istringstream is(h); std::string s; auto up = [](std::string x) { for (auto& c : x) c = char(std::toupper((unsigned char)c)); return x; };
      while (is >> s) { r.hiddenSets.insert(s); for (const auto& o : world.objects()) if (up(o.set) == up(s)) r.hiddenSets.insert(o.set); } }

    // Network maps (free flight): a map file holds several landscape variants on top of each other (LEV11 highland,
    // LEV12 arctic, LEV13 city...). Which sets belong to the map is the map's own SWITCH_START scape (applied like a
    // mission's start scape); here only the river meshes (WATER, collision only, drawn grey) and the start markers stay hidden.
    std::set<std::string> netHidden;             // network map sets kept hidden even when the scape lists them
    std::set<std::string> netStartSets;          // the SWITCH_START scape's sets (upper case): where player 1 starts
    if (!opt.netMap.empty()) {
        auto upS = [](std::string x) { for (auto& ch : x) ch = char(std::toupper((unsigned char)ch)); return x; };
        for (size_t ti = 0; const ObjectType* t = types.get(ti); ti++) if (t->name == "SWITCH_START") netStartSets.insert(t->scapeSets.begin(), t->scapeSets.end());
        std::map<std::string, std::pair<int, int>> onlyColl;   // set -> (river mesh objects, all objects)
        for (const auto& o : world.objects()) {
            const ObjectType* ot = types.get(o.objClass); auto& c = onlyColl[o.set]; c.second++;
            if (ot && ot->behavior == "WATER") c.first++;
        }
        for (const auto& [st, c] : onlyColl) if (c.first == c.second) {
            netHidden.insert(st); r.hiddenSets.insert(st);
            for (const auto& ws : world.sets) if (upS(ws) == upS(st)) { netHidden.insert(ws); r.hiddenSets.insert(ws); }   // the renderer keeps the WORLD.DIR spelling
        }
        // Sets of the other landscape variants that no scape of this map lists (e.g. ARCTIC carries the LEV11 highland
        // trees and houses) are not managed by applyScape and would stay drawn, floating over this variant's ground.
        if (!netStartSets.empty()) for (const auto& ws : world.sets)
            if (!isTemplateSet(ws) && !netStartSets.count(upS(ws))) {
                netHidden.insert(ws); r.hiddenSets.insert(ws);
                if (std::getenv("XA_NETDBG")) std::printf("net hide set %s\n", ws.c_str());
            }
        for (size_t i = 0; i < world.objects().size(); i++) {   // network start markers (their model is a train, GZUG.3DI) are not drawn
            const ObjectType* ot = types.get(world.objects()[i].objClass);
            if (ot && ot->behavior.rfind("NET_START_PLAYER_", 0) == 0)
                if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = true;
        }
        if (std::getenv("XA_NETDBG")) for (size_t ti = 0; const ObjectType* t = types.get(ti); ti++) if (!t->scapeSets.empty()) {
            std::printf("scape type %s (%s):", t->name.c_str(), t->behavior.c_str()); for (const auto& st : t->scapeSets) std::printf(" %s", st.c_str()); std::putchar(10); }
        if (std::getenv("XA_NETDBG")) { std::printf("net start scape:"); for (const auto& st : netStartSets) std::printf(" %s", st.c_str()); std::putchar(10); }
        std::printf("Network map %s: %zu start-scape sets\n", opt.netMap.c_str(), netStartSets.size());
    }
    // ---- network game practice (docs/NETWORK_PLAN.md, milestone 1): the rules, the start points and the bots'
    // vehicles. The bot instances are added here, before anything keeps a Renderer::Instance pointer.
    const bool netOnline = gNet.role() != net::Session::Role::None;      // --host / --join: other machines
    const bool netPlay = !opt.netMap.empty() && (opt.netBots > 0 || netOnline) && opt.model.empty();
    const int me = netOnline ? gNet.mySlot() : 0;                         // the local player's slot (= colour)
    NetGame netGame;
    struct BotRt { Bot brain; Heli heli; int inst = -1; bool crashing = false, wrecked = false, tank = false; float crashSpin = 0, smoke = 0, wreckT = 0; };
    auto botTank = [&](int s) { return opt.settings.netBotVehicle == 1 || (opt.settings.netBotVehicle == 2 && s % 2 == 1); };
    std::vector<BotRt> bots;
    int slotHeli[NetGame::kMaxPlayers] = {-1, -1, -1, -1}, slotTank[NetGame::kMaxPlayers] = {-1, -1, -1, -1};   // other players' vehicles
    if (netPlay) {
        netGame.settings.objective = opt.netObjective;
        netGame.settings.extras = opt.settings.netExtras;
        netGame.settings.collision = opt.settings.netCollide;
        const char* seed = std::getenv("XA_NETSEED");
        netGame.rng.seed(seed ? unsigned(std::atoi(seed)) + unsigned(me) : unsigned(SDL_GetTicks()));
        netGame.collectPlaces(world, types, netStartSets, r.unitScale);
        // every other slot gets its colour's vehicles (NOSCAPE templates NET_ADV_HELI_PLAYER_n / NET_ADV_TANK_PLAYER_n,
        // any template of the kind as a fallback), hidden until the slot plays
        auto tplOf = [&](const std::string& prefix, int s) {
            int tpl = -1;
            for (size_t i = 0; i < world.objects().size() && tpl < 0; i++) {
                const ObjectType* t = types.get(world.objects()[i].objClass);
                if (t && t->behavior == prefix + std::to_string(s + 1)) tpl = int(i);
            }
            for (size_t i = 0; i < world.objects().size() && tpl < 0; i++) {
                const ObjectType* t = types.get(world.objects()[i].objClass);
                if (t && t->behavior.rfind(prefix, 0) == 0) tpl = int(i);
            }
            return tpl;
        };
        auto addVehicle = [&](int tpl) {
            if (tpl < 0) return -1;
            const int in = r.addInstance(int(world.objects()[size_t(tpl)].proto), int(world.objects()[size_t(tpl)].objClass), {0, 0, 0}, 0);
            r.instances()[size_t(in)].hidden = true;
            r.instances()[size_t(in)].rotorTicks = 0;
            return in;
        };
        for (int s = 0; s < NetGame::kMaxPlayers; s++) {
            if (s == me) continue;
            slotHeli[s] = addVehicle(tplOf("NET_ADV_HELI_PLAYER_", s));
            slotTank[s] = addVehicle(tplOf("NET_ADV_TANK_PLAYER_", s));
        }
        const int pilot = std::clamp(opt.difficulty, 0, 3);
        if (netOnline) {                      // the players come from the session; the host runs the bots
            for (int s = 0; s < NetGame::kMaxPlayers; s++) {
                const net::SlotInfo& sl = gNet.info.slots[s];
                NetPlayer& p = netGame.players[s];
                p.active = sl.used; p.bot = sl.bot; p.tank = sl.tank; p.color = s; p.name = sl.name;
                if (sl.used && sl.bot && gNet.role() == net::Session::Role::Host && slotHeli[s] >= 0) {
                    BotRt b; b.brain.slot = s; b.brain.skill = opt.netSkill; b.tank = botTank(s) && slotTank[s] >= 0;
                    b.inst = b.tank ? slotTank[s] : slotHeli[s]; p.tank = b.tank;
                    bots.push_back(b);
                }
            }
            netGame.players[me].active = true;
        } else {
            NetPlayer& p0 = netGame.players[0];
            p0.active = true; p0.color = 0; p0.name = pilotNick(fs, pilot);
            for (int s = 1; s <= std::min(opt.netBots, NetGame::kMaxPlayers - 1); s++) {
                NetPlayer& p = netGame.players[s];
                p.active = true; p.bot = true; p.color = s; p.name = pilotNick(fs, (pilot + s) % 4);
                if (slotHeli[s] < 0) { p.active = false; continue; }
                BotRt b; b.brain.slot = s; b.brain.skill = opt.netSkill; b.tank = botTank(s) && slotTank[s] >= 0;
                b.inst = b.tank ? slotTank[s] : slotHeli[s]; p.tank = b.tank;
                bots.push_back(b);
            }
        }
        std::printf("Network %s on %s: slot %d, %zu bots, objective %d, start points %zu/%zu/%zu/%zu, pads %zu/%zu/%zu/%zu\n",
                    netOnline ? "game" : "practice", opt.netMap.c_str(), me, bots.size(), netGame.settings.objective,
                    netGame.starts[0].size(), netGame.starts[1].size(), netGame.starts[2].size(), netGame.starts[3].size(),
                    netGame.pads[0].size(), netGame.pads[1].size(), netGame.pads[2].size(), netGame.pads[3].size());
    }
    // Player helicopter = the placed object of type "ADV" (if the level has one).
    int playerWorld = -1;
    for (size_t i = 0; i < world.objects().size(); i++) {
        const ObjectType* t = types.get(world.objects()[i].objClass);
        if (t && (t->name == "ADV" || t->name == "ADV_PANZA")) { playerWorld = int(i); break; }
    }
    if (std::getenv("XA_VEH"))
        for (size_t i = 0; i < world.objects().size(); i++) {
            const ObjectType* t = types.get(world.objects()[i].objClass);
            if (!t) continue;
            std::string b = t->behavior;
            if (b.rfind("ADV", 0) == 0 || b == "TANK_BASE" || b == "HELI_BASE" || b == "GROUND_ONLY_TANK" || b == "GROUND_ONLY_HELI")
                std::printf("veh %zu %s beh %s set %s at %.0f %.0f %.0f\n", i, t->name.c_str(), b.c_str(), world.objects()[i].set.c_str(),
                            world.objects()[i].pos[0] * 0.001f, world.objects()[i].pos[1] * 0.001f, world.objects()[i].pos[2] * 0.001f);
        }
    Renderer::Instance* playerInst = opt.model.empty() ? r.instanceForWorldObject(playerWorld) : nullptr;
    CollisionWorld coll;
    Heli heli;
    // The player's vehicle: ADV (ADV_HELI helicopter) or, on tank levels, ADV_PANZA (ADV_TANK).
    bool playerTank = playerWorld >= 0 && types.get(world.objects()[size_t(playerWorld)].objClass) &&
                      types.get(world.objects()[size_t(playerWorld)].objClass)->behavior == "ADV_TANK";
    // Vehicle change (RE 0x37ec5): the level's ADV / ADV_PANZA objects are the vehicle templates;
    // TANK_BASE / HELI_BASE objects are the places where a vehicle is swapped.
    int heliTemplate = -1, tankTemplate = -1;
    std::vector<int> tankBases, heliBases;
    for (size_t i = 0; i < world.objects().size(); i++) {
        const ObjectType* t = types.get(world.objects()[i].objClass);
        if (!t) continue;
        if (t->behavior == "ADV_HELI" && heliTemplate < 0 && int(i) != playerWorld) heliTemplate = int(i);
        if (t->behavior == "ADV_TANK" && tankTemplate < 0 && int(i) != playerWorld) tankTemplate = int(i);
        if (!opt.netMap.empty() && t->behavior == "NET_ADV_TANK_PLAYER_1" && tankTemplate < 0) tankTemplate = int(i);   // network maps: player 1's tank
        if (t->behavior == "TANK_BASE") tankBases.push_back(int(i));
        if (t->behavior == "HELI_BASE") heliBases.push_back(int(i));
    }
    if (playerTank) tankTemplate = playerWorld; else heliTemplate = playerWorld;
    auto configureVehicle = [&](Heli& h) {
        h.tank = playerTank;
        int src = playerTank ? tankTemplate : -1;
        if (src >= 0) {
            const Model& pm = models.models()[world.objects()[size_t(src)].proto];
            h.clearance = std::max(0.5f, -float(pm.bboxMin[2]) * r.unitScale);
            h.radius = 3.f;
        }
    };
    bool flying = playerInst != nullptr && !opt.haveCam;
    if (playerInst) {
        Uint64 t0 = SDL_GetPerformanceCounter();
        coll.build(world, models, types, r.unitScale, playerWorld);
        if (!opt.netMap.empty() && !netStartSets.empty()) {   // network maps: objects shared by the landscape variants float or sink -> put them on the ground
            auto upS = [](std::string x) { for (auto& ch : x) ch = char(std::toupper((unsigned char)ch)); return x; };
            for (size_t i = 0; i < world.objects().size(); i++) if (!netStartSets.count(upS(world.objects()[i].set))) coll.setScapeHidden(int(i), true);
            int moved = 0;
            for (size_t i = 0; i < world.objects().size(); i++) {
                const WorldObject& o = world.objects()[i]; const ObjectType* t = types.get(o.objClass);
                if (!t || !netStartSets.count(upS(o.set))) continue;
                const std::string& b = t->behavior;
                if (b == "GROUND" || b == "SKY" || b == "WATER" || b == "GROUND_LAVA" || b == "GROUND_ONLY_TANK" || b == "GROUND_ONLY_HELI" || b == "NOTHING" ||
                    b.rfind("ADV", 0) == 0 || b.rfind("NET_START_PLAYER_", 0) == 0 || b.rfind("NET_ADV", 0) == 0 || b.rfind("SCAPESWITCH", 0) == 0) continue;
                Renderer::Instance* in = r.instanceForWorldObject(int(i));
                if (!in) continue;
                // first surface straight down (skipping the object itself): only the bare ground counts, a roof or bridge carries it
                Vec3 a0 = in->pos + Vec3{0, 0, 30.f}, hp; int ow = -1; float gz = -1e9f; bool onGround = false;
                for (int k = 0; k < 8 && coll.raycast(a0, in->pos + Vec3{0, 0, -400.f}, hp, ow); k++) {
                    if (ow == int(i)) { a0 = hp + Vec3{0, 0, -0.05f}; continue; }
                    if (hp.z > in->pos.z + 1.f && coll.isGround(ow)) { gz = hp.z; onGround = true; break; }   // sunk: ground above the base
                    if (hp.z > in->pos.z + 1.f) { a0 = hp + Vec3{0, 0, -0.05f}; continue; }                      // something above it (e.g. its own roof part)
                    gz = hp.z; onGround = coll.isGround(ow); break;
                }
                if (std::getenv("XA_NETDBG2")) { const ObjectType* ht = ow >= 0 ? types.get(world.objects()[size_t(ow)].objClass) : nullptr;
                    std::printf("net probe %zu %s set %s z %.1f foot %.1f gz %.1f ground %d hit %d %s\n", i, t->name.c_str(), o.set.c_str(), in->pos.z,
                                o.proto < models.models().size() ? float(models.models()[o.proto].bboxMin[2]) * r.unitScale : 0.f, gz, int(onGround), ow, ht ? ht->name.c_str() : "-"); }
                if (!onGround || gz < -1e8f) continue;
                const float bottom = o.proto < models.models().size() ? float(models.models()[o.proto].bboxMin[2]) * r.unitScale : 0.f;   // model foot below its origin
                float dz = gz - (in->pos.z + bottom);
                if (std::fabs(dz) < 2.f || std::fabs(dz) > 150.f) continue;
                in->pos.z += dz; coll.moveOwner(int(i), {0, 0, dz}); moved++;
                if (std::getenv("XA_NETDBG")) std::printf("net ground %zu %s dz %.1f\n", i, t->name.c_str(), dz);
            }
            std::printf("Network map: %d objects put on the ground\n", moved);
        }
        std::printf("Collision: %zu triangles (%.0f ms)\n", coll.triangleCount(),
                    double(SDL_GetPerformanceCounter() - t0) * 1000.0 / double(SDL_GetPerformanceFrequency()));
        if (const char* pd = std::getenv("XA_POLYDUMP")) {   // testing: XA_POLYDUMP=MODEL[,poly] prints polygons (vertices, uv, texture)
            std::string mn = pd; int only = -1; if (size_t c = mn.find(','); c != std::string::npos) { only = std::atoi(mn.c_str() + c + 1); mn.resize(c); }
            for (const auto& m : models.models()) if (m.name == mn) for (size_t pi = 0; pi < m.polys.size(); pi++) {
                if (only >= 0 && int(pi) != only) continue;
                const Polygon& pg = m.polys[pi]; std::printf("poly %zu kind %d tex %u n %zu:", pi, int(pg.kind), pg.texture, pg.idx.size());
                for (size_t k = 0; k < pg.idx.size(); k++) std::printf(" [%d %d %d uv %u %u]", m.verts[pg.idx[k] * 3], m.verts[pg.idx[k] * 3 + 1], m.verts[pg.idx[k] * 3 + 2], k < pg.u.size() ? pg.u[k] : 0, k < pg.v.size() ? pg.v[k] : 0);
                std::putchar(10);
            }
        }
        if (!std::getenv("XA_NOWATER")) {   // water surfaces: the landscape pieces drawn where the WATER collision meshes lie (Enhanced gameplay: rippling water).
            // A texture counts as water when most of its landscape polygons lie on such a mesh (same place, same height).
            std::vector<CollisionWorld::Tri> wt;
            coll.collectOwned([&](int o) { const ObjectType* ot = types.get(world.objects()[size_t(o)].objClass); return ot && ot->behavior == "WATER"; }, wt);
            std::unordered_map<long long, std::vector<int>> wg; const float cs = 40.f;
            auto cellOf = [&](float v) { return (long long)std::floor(v / cs); };
            for (size_t k = 0; k < wt.size(); k++) {
                const auto& q = wt[k];
                for (long long cx = cellOf(std::min({q.a.x, q.b.x, q.c.x})); cx <= cellOf(std::max({q.a.x, q.b.x, q.c.x})); cx++)
                    for (long long cy = cellOf(std::min({q.a.y, q.b.y, q.c.y})); cy <= cellOf(std::max({q.a.y, q.b.y, q.c.y})); cy++) wg[cx * 100003 + cy].push_back(int(k));
            }
            std::map<int, std::pair<int, int>> lay;   // texture layer -> (polygons on water, all polygons)
            const bool dbg2 = std::getenv("XA_WATERDBG2") != nullptr; std::map<int, std::tuple<int, float, float, std::string>> zl;
            std::map<int, int> tealPieces;             // texture layer -> landscape pieces with a water-coloured tile
            std::vector<int> strong;                   // layers of models that are water by name alone
            std::map<int, std::pair<int, int>> named; // texture layer -> (polygons of sea/river-named models, all polygons)
            auto waterName = [](const std::string& n) {
                static const char* pre[] = {"MEER", "ICESEE", "WASSER", "RIVER", "SEE0"};
                for (const char* p : pre) if (n.compare(0, std::strlen(p), p) == 0) return true;
                return false; };
            for (const auto& o : world.objects()) {
                const ObjectType* ot = types.get(o.objClass);
                if (!ot || ot->behavior != "GROUND" || o.proto >= models.models().size()) continue;
                int mi = int(o.proto); if (!models.models()[size_t(mi)].lods.empty()) mi = models.models()[size_t(mi)].lods[0];
                if (mi < 0 || size_t(mi) >= models.models().size()) continue;
                if (models.models()[size_t(mi)].aliasOf >= 0) mi = models.models()[size_t(mi)].aliasOf;
                if (mi < 0 || size_t(mi) >= models.models().size()) continue;
                const Model& gm = models.models()[size_t(mi)];
                const bool isBridge = models.models()[size_t(o.proto)].name.compare(0, 6, "BRUGGE") == 0;   // bridges lie on the water mesh but are not water
                const bool wn = waterName(models.models()[size_t(o.proto)].name) || waterName(gm.name);
                // L2 sea (M10): flat pieces of CANYON7.034 at the lowest level; their texture layers are shared with a few other pieces at the same level
                if (models.models()[size_t(o.proto)].name.compare(0, 11, "CANYON7.034") == 0)
                    for (const Polygon& pg : gm.polys) if (pg.kind == Polygon::Textured && std::find(strong.begin(), strong.end(), int(pg.texture)) == strong.end()) strong.push_back(int(pg.texture));
                const Mat4 xf = Mat4::translate({o.pos[0] * r.unitScale, o.pos[1] * r.unitScale, o.pos[2] * r.unitScale}) * worldObjectRotation(o.angle);
                for (const Polygon& pg : gm.polys) {
                    if (pg.idx.size() < 3) continue;
                    Vec3 c{0, 0, 0};
                    for (auto vi : pg.idx) c = c + xf.transformPoint({gm.verts[vi * 3] * r.unitScale, gm.verts[vi * 3 + 1] * r.unitScale, gm.verts[vi * 3 + 2] * r.unitScale});
                    c = c * (1.f / float(pg.idx.size()));
                    if (pg.kind != Polygon::Textured) {      // untextured pieces lying on a water mesh (debug tally)
                        if (wt.empty() || !std::getenv("XA_WATERDBG")) continue;
                        auto it = wg.find(cellOf(c.x) * 100003 + cellOf(c.y));
                        if (it == wg.end()) continue;
                        for (int k : it->second) {
                            const auto& q = wt[size_t(k)];
                            if (std::fabs(c.z - (q.a.z + q.b.z + q.c.z) / 3.f) > 6.f) continue;
                            auto side = [](Vec3 p0, Vec3 p1, Vec3 p2) { return (p0.x - p2.x) * (p1.y - p2.y) - (p1.x - p2.x) * (p0.y - p2.y); };
                            float d1 = side(c, q.a, q.b), d2 = side(c, q.b, q.c), d3 = side(c, q.c, q.a);
                            if (!((d1 < 0 || d2 < 0 || d3 < 0) && (d1 > 0 || d2 > 0 || d3 > 0))) {
                                static std::map<std::tuple<int, int, int>, int> tally; int& n = tally[{int(pg.kind), int(pg.drawType), int(pg.color)}];
                                if (n++ == 0) std::printf("untextured on water: kind %d drawType %d color %04x model %s\n", int(pg.kind), int(pg.drawType), int(pg.color), models.models()[size_t(o.proto)].name.c_str());
                                break; }
                        }
                        continue;
                    }
                    auto& nc = named[int(pg.texture)]; nc.second++; if (wn) nc.first++;
                    if (!wt.empty() && pg.u.size() == pg.idx.size()) {   // landscape pieces whose own texture tile is water-coloured
                        float tu = 0, tv = 0; for (size_t q = 0; q < pg.idx.size(); q++) { tu += pg.u[q] / 32768.f; tv += pg.v[q] / 32768.f; }
                        if (r.tealAt(int(pg.texture), tu / float(pg.idx.size()), tv / float(pg.idx.size())) >= 0.35f && !isBridge) tealPieces[int(pg.texture)]++;
                    }
                    if (dbg2) {   // debug: per layer polygon count, lowest and highest centroid z, model names
                        auto& e = zl[int(pg.texture)];
                        if (std::get<0>(e)++ == 0) { std::get<1>(e) = c.z; std::get<2>(e) = c.z; }
                        std::get<1>(e) = std::min(std::get<1>(e), c.z); std::get<2>(e) = std::max(std::get<2>(e), c.z);
                        if (std::get<3>(e).size() < 90 && std::get<3>(e).find(models.models()[size_t(o.proto)].name) == std::string::npos) std::get<3>(e) += models.models()[size_t(o.proto)].name + ",";
                    }
                    if (wt.empty() || isBridge) continue;
                    auto& cnt = lay[int(pg.texture)]; cnt.second++;
                    auto it = wg.find(cellOf(c.x) * 100003 + cellOf(c.y));
                    if (it == wg.end()) continue;
                    for (int k : it->second) {
                        const auto& q = wt[size_t(k)];
                        if (std::fabs(c.z - (q.a.z + q.b.z + q.c.z) / 3.f) > 6.f) continue;
                        auto side = [](Vec3 p0, Vec3 p1, Vec3 p2) { return (p0.x - p2.x) * (p1.y - p2.y) - (p1.x - p2.x) * (p0.y - p2.y); };
                        float d1 = side(c, q.a, q.b), d2 = side(c, q.b, q.c), d3 = side(c, q.c, q.a);
                        if (!((d1 < 0 || d2 < 0 || d3 < 0) && (d1 > 0 || d2 > 0 || d3 > 0))) { cnt.first++; break; }
                    }
                }
            }
            if (dbg2) for (const auto& m : models.models()) { int n2 = 0, np = 0; for (const Polygon& pg : m.polys) if (pg.kind == Polygon::Textured) { np++; if (pg.texture == 2 || pg.texture == 25) n2++; } if (n2) std::printf("tex2/25 in model %s: %d of %d polys\n", m.name.c_str(), n2, np); }
            for (auto& [l, v] : zl) std::printf("zl L%d n%d z%.0f..%.0f %s\n", l, std::get<0>(v), std::get<1>(v), std::get<2>(v), std::get<3>(v).c_str());
            if (opt.level == 1) for (int l : {64, 65, 75, 76}) if (std::find(r.waterLayers.begin(), r.waterLayers.end(), l) == r.waterLayers.end()) r.waterLayers.push_back(l);   // L1 river (NEWON2T.083 poly 7): the water meshes cover only parts of it
            for (int l : strong) if (named[l].second <= 30) r.waterLayers.push_back(l);   // only layers used by few pieces (the sea), not the shared rock textures
            for (const auto& [l, cnt] : lay) if (cnt.first >= 1 && r.waterLayers.size() < 32)   // any layer with a piece on the water: the shader only ripples its water-coloured texels
                r.waterLayers.push_back(l);
            for (const auto& [l, cnt] : named) if (cnt.first >= 1 && cnt.first * 2 >= cnt.second && r.waterLayers.size() < 32 &&
                std::find(r.waterLayers.begin(), r.waterLayers.end(), l) == r.waterLayers.end()) r.waterLayers.push_back(l);
            if (std::getenv("XA_WATERDBG")) { std::printf("teal pieces:"); for (const auto& [l, n] : tealPieces) std::printf(" %d x%d", l, n); std::putchar(10); }
            // (tealPieces is only a debug tally: a colour-only choice picked far too many pages)
            if (const char* wf = std::getenv("XA_WATERFORCE")) for (const char* q = wf; *q;) { r.waterLayers.push_back(std::atoi(q)); while (*q && *q != ',') q++; if (*q) q++; }   // testing
            if (std::getenv("XA_DEBUG") || std::getenv("XA_WATERDBG")) {
                if (const char* q = std::getenv("XA_WATERQ")) { int l = std::atoi(q); std::printf("layer %d: teal %.3f, ground polys %d\n", l, l >= 0 && size_t(l) < r.layerTeal.size() ? r.layerTeal[size_t(l)] : -1.f, named.count(l) ? named[l].second : -1); }
                std::printf("water: %zu surface triangles, texture layers:", wt.size());
                for (int l : r.waterLayers) std::printf(" %d (%d of %d; named %d of %d)", l, lay[l].first, lay[l].second, named[l].first, named[l].second);
                std::printf("\n  candidates:");
                for (const auto& [l, cnt] : lay) if (cnt.first >= 1) std::printf(" %d (%d of %d)", l, cnt.first, cnt.second);
                std::printf("\n");
            }
        }
        const WorldObject& po = world.objects()[size_t(playerWorld)];
        configureVehicle(heli);
        heli.pos = playerInst->pos;
        heli.yaw = -po.angle[4] * 6.2831853f / 4096.f;                    // placement angles turn clockwise
        float g = coll.groundBelow(heli.pos + Vec3{0, 0, 5});
        if (g > -1e8f) heli.pos.z = g + heli.clearance;
        NetPlace np;
        if (netPlay && netGame.pickStart(me, np)) {   // network practice: a random start point of the own colour
            heli.pos = np.pos; heli.yaw = np.yaw;
            heli.pos.z += heli.clearance + 6.f;
            std::printf("Network start at %.0f %.0f %.0f\n", heli.pos.x, heli.pos.y, heli.pos.z);
        } else if (!opt.netMap.empty()) {   // free flight: start where network player 1 starts
            for (size_t i = 0; i < world.objects().size(); i++) {
                const WorldObject& so = world.objects()[i]; const ObjectType* st = types.get(so.objClass);
                std::string su = so.set; for (auto& ch : su) ch = char(std::toupper((unsigned char)ch));
                if (!st || st->behavior != "NET_START_PLAYER_1" || (!netStartSets.empty() && !netStartSets.count(su))) continue;
                heli.pos = {so.pos[0] * r.unitScale, so.pos[1] * r.unitScale, so.pos[2] * r.unitScale};
                heli.yaw = -so.angle[4] * 6.2831853f / 4096.f;
                heli.pos.z += heli.clearance + 6.f;   // the start objects stand on the ground
                std::printf("Network start %zu at %.0f %.0f %.0f\n", i, heli.pos.x, heli.pos.y, heli.pos.z);
                break;
            }
        }
    }

    Combat combat;
    std::vector<Vec3> rocketPylons;              // heli-local launch points (parts start1..6)
    if (playerInst) {
        combat.init(world, models, types, defs, sprites, r, coll, &audio, playerWorld);
        int pm = playerInst->model;
        const auto& ms = models.models();
        if (!ms[size_t(pm)].lods.empty()) pm = ms[size_t(pm)].lods[0];
        const ObjectType* pt = types.get(size_t(playerInst->objClass));
        if (pm >= 0 && pt)
            for (const auto& part : ms[size_t(pm)].parts)
                for (const auto& tp : pt->parts)
                    if (tp.variableOffset == part.variableOffset && tp.name.rfind("start", 0) == 0) {
                        rocketPylons.push_back({part.pivot[0] * r.unitScale, part.pivot[1] * r.unitScale, part.pivot[2] * r.unitScale});
                        break;
                    }
        if (rocketPylons.empty()) rocketPylons = {{-3.4f, -1.9f, -1.6f}, {3.4f, -1.9f, -1.6f}};
    }
    // ---- enemies and missions
    PathDB paths; paths.setLevel(fs, lv);
    EnemySystem enemies;
    MissionFile mission;
    std::vector<uint8_t> shieldDown;                     // *_WHEN_DESTROYED events already done (1) or running (2)
    std::map<int, float> eventTimer;                     // TIME_EXPLODE / FLICKER countdown (ticks)
    std::vector<size_t> eventStage;                      // per object: index of its *_WHEN_DESTROYED event now waiting
    std::set<std::string> enemySets{"DUMMY.3DW"};      // sets switched by missions ([ENEMYSCAPE])
    auto upperS = [](std::string x) { for (auto& c : x) c = char(std::toupper((unsigned char)c)); return x; };
    for (int i = 0; i < 100; i++) {
        char n[32]; std::snprintf(n, sizeof n, "MISS_%02d.SCR", i);
        MissionFile m;
        if (m.load(fs, lv, n, opt.difficulty)) for (auto& sname : m.enemySets) enemySets.insert(sname);
    }
    // Alternative enemy layouts (enemy*/enemx* for other difficulty folders) are never always-on.
    for (const auto& sname : world.sets) { std::string u = upperS(sname); if (u.rfind("ENEM", 0) == 0) enemySets.insert(u); }
    combat.setDropSources(std::vector<std::string>(enemySets.begin(), enemySets.end()));   // extra drops copy these (0x733df)
    std::set<std::string> activeSets;
    bool crashing = false; float crashSpin = 0, crashSmoke = 0;
    bool hudOn = true;                                       // HUD key (0x31367: flips [0x1933f2], on at the start)
    bool cockpit = opt.cockpit;                             // inside view (HELICOCK.3DI, TYP ADV_COCKPIT)
    const int cockpitModel = models.find("HELICOCK.3DI");
    float deathTimer = 0, missionClock = 0, goalTimer = 0;
    bool chatOpen = false; std::string chatText;   // network game: the F9 chat line is being typed (keys do not fly)
    // Mission timer (RE 0x51737): [MISSIONTIME] m:s is added as (m*60+s)*60*133/100 ticks of 1/60 s,
    // so unused time carries over to the next mission; it counts down to 0 and nothing happens there.
    float missionTimer = 0, missionTimerStart = 0; bool timerShown = false; std::string lastMissionFile;
    int speedScale[3][4] = {{100, 100, 100, 100}, {100, 100, 100, 100}, {100, 100, 100, 100}};   // 0x2f0d4: reset per level
    if (opt.assault) { speedScale[1][0] = 175; speedScale[1][1] = speedScale[1][2] = speedScale[1][3] = 140; }   // 0x3075a: ASSAULT MODE
    combat.resetArms(2);
    auto toSaveArms = [&]() {
        SaveArms a; const auto& c = combat.arms;
        a.sel = c.sel; for (int k = 0; k < 3; k++) { a.ammo[k] = c.ammo[k]; a.level[k] = c.level[k]; }
        a.weapon3 = c.weapon3; a.rockets = c.rockets; a.smartbombs = c.smartbombs; a.thunderbolts = c.thunderbolts;
        a.shield = c.shield; a.magma = c.magma;
        return a;
    };
    if (opt.haveArms) {
        auto& c = combat.arms; const SaveArms& a = opt.carryArms;
        c.sel = a.sel; for (int k = 0; k < 3; k++) { c.ammo[k] = a.ammo[k]; c.level[k] = a.level[k]; }
        c.weapon3 = a.weapon3; c.rockets = a.rockets; c.smartbombs = a.smartbombs; c.thunderbolts = a.thunderbolts;
        c.shield = a.shield > 0 ? a.shield : Combat::kMaxShield; c.magma = a.magma;
    }
    combat.score = opt.carryScore;
    combat.scorePercent = profile::scorePercent(opt.difficulty);
    // launcher cheats (CHEATS page: infinite health / ammo): no points while they are on (kills and the time bonus)
    if (opt.settings.cheatMenu && (opt.settings.infHealth || opt.settings.infAmmo)) combat.scorePercent = 0;
    combat.pilot = opt.difficulty;
    int bonusBeepScore = 0; float bonusLeft = 0;                           // time bonus still counting (seconds of mission time)
    float playTicks = opt.carryTicks;              // game time for the level-end screen (ticks)
    bool endScreen = false, endToMenu = false; float endT = 0;
    std::string missionStatus;
    struct Banner { std::string text; float time = 0; bool big = false; };
    Banner banner, goalBanner, pickupMsg;
    std::string tickerText; float tickerStart = 0;   // mission text ticker (0x1a28a0, start 0x21be24)
    std::string speakQueued;                      // speech requested by callbacks (played in the frame loop)
    std::vector<char> startAlive;                // per world object: alive when the current mission began
    // Mission area ([BORDER] *.BRD). RE 0x3dd3f: outside the area a "RETURN TO MISSION AREA!" warning
    // with a countdown appears after 180 ticks; after 780 ticks (13 s) the mission is failed.
    Vec3 lastGatePos{1e9f, 0, 0};                // previous helicopter position (scape switch gates)
    std::vector<Vec3> borderPoly; float outsideTicks = 0; bool wasInside = false;
    Vec3 missionStartPos; float missionStartYaw = 0;   // where a restarted mission puts the helicopter
    auto insideBorder = [&](Vec3 p) {
        if (borderPoly.size() < 3) return true;
        bool in = false;
        for (size_t i = 0, j = borderPoly.size() - 1; i < borderPoly.size(); j = i++) {
            const Vec3& a = borderPoly[i]; const Vec3& b = borderPoly[j];
            if ((a.y > p.y) != (b.y > p.y) && p.x < (b.x - a.x) * (p.y - a.y) / (b.y - a.y) + a.x) in = !in;
        }
        return in;
    };
    // Respawn on the landing pad; in the second half of a level (after the tunnel flight) at the
    // point where the mission began.
    auto respawnHeli = [&]() {
        const WorldObject& po = world.objects()[size_t(playerWorld)];
        Vec3 pad{po.pos[0] * r.unitScale, po.pos[1] * r.unitScale, po.pos[2] * r.unitScale};
        Vec3 d = missionStartPos - pad;
        heli = Heli{};
        configureVehicle(heli);
        if (dot(d, d) < 2500.f * 2500.f) { heli.pos = pad; heli.yaw = -po.angle[4] * 6.2831853f / 4096.f; }
        else { heli.pos = missionStartPos; heli.yaw = missionStartYaw; }
        lastGatePos = {1e9f, 0, 0};
        float g0 = coll.groundBelow(heli.pos + Vec3{0, 0, 5});
        if (g0 > -1e8f) heli.pos.z = heli.pos.z == pad.z ? g0 + heli.clearance : std::max(heli.pos.z, g0 + heli.clearance);
    };
    // ---- Scape switches (OBJECT.TYP SCAPESWITCH_START / SCAPESWITCH_TO): every area of a level lists
    // the landscape sets that are visible (and solid), its fog and the flight ceiling. Placed switch
    // objects (SCHALT1/SCHALT2 quads) fire when the helicopter flies through them; mission files
    // name one with [SCAPE]; ACTIVATION_WHEN_DESTROYED fires when the named object is destroyed.
    std::set<std::string> managedSets;
    for (size_t t = 0; t < types.size(); t++) for (const auto& sn : types.get(t)->scapeSets) managedSets.insert(sn);
    if (std::getenv("XA_SETS")) { std::set<std::string> seen; for (const auto& o : world.objects()) if (!managedSets.count(upperS(o.set)) && seen.insert(o.set).second) std::printf("unmanaged set %s\n", o.set.c_str()); }
    {   // Landscape sets that no scape list names (L2 L2SEG2/3/4/5: older copies of what L2SEG2_3 now holds) are never
        // loaded by the original; drawing them covers the real cave with a second, wrongly textured one.
        std::map<std::string, bool> onlyLand;
        for (const auto& o : world.objects()) {
            const std::string u = upperS(o.set);
            if (managedSets.count(u) || isTemplateSet(o.set)) continue;
            const ObjectType* t = types.get(o.objClass);
            bool land = t && t->name == "LAND_GRND";
            auto it = onlyLand.find(o.set);
            if (it == onlyLand.end()) onlyLand[o.set] = land; else it->second = it->second && land;
        }
        for (const auto& [sn, land] : onlyLand) if (land) r.hiddenSets.insert(sn);
        for (size_t i = 0; i < world.objects().size(); i++) { auto it = onlyLand.find(world.objects()[i].set); if (it != onlyLand.end() && it->second) coll.setScapeHidden(int(i), true); }
    }
    struct SwitchGate { int wi, type; std::vector<Vec3> tri; bool fired = false, armed = false; };
    std::vector<SwitchGate> gates;
    std::vector<char> noCollide(world.objects().size(), 0);
    for (size_t i = 0; i < world.objects().size(); i++) {
        const WorldObject& o = world.objects()[i];
        const ObjectType* t = types.get(o.objClass);
        if (!t || (t->behavior != "SCAPESWITCH_TO" && t->behavior != "SCAPESWITCH_START")) continue;
        SwitchGate g{int(i), int(o.objClass), {}};
        const Model& m0 = models.models()[o.proto];
        int li = m0.lods.empty() ? int(o.proto) : m0.lods[0];
        const Model& gm = models.models()[size_t(li)].aliasOf >= 0 ? models.models()[size_t(models.models()[size_t(li)].aliasOf)] : models.models()[size_t(li)];
        Mat4 xf = Mat4::translate({o.pos[0] * r.unitScale, o.pos[1] * r.unitScale, o.pos[2] * r.unitScale}) * worldObjectRotation(o.angle);
        std::vector<Vec3> v;
        for (size_t k = 0; k + 2 < gm.verts.size(); k += 3)
            v.push_back(xf.transformPoint({gm.verts[k] * r.unitScale, gm.verts[k + 1] * r.unitScale, gm.verts[k + 2] * r.unitScale}));
        for (size_t k = 2; k < v.size(); k++) { g.tri.push_back(v[0]); g.tri.push_back(v[k - 1]); g.tri.push_back(v[k]); }
        if (std::getenv("XA_GATEDBG") && g.tri.size() >= 3) { Vec3 n = normalize(cross(g.tri[1] - g.tri[0], g.tri[2] - g.tri[0])); Vec3 lo = g.tri[0], hi = g.tri[0];
            for (const Vec3& q : g.tri) { lo = {std::min(lo.x, q.x), std::min(lo.y, q.y), std::min(lo.z, q.z)}; hi = {std::max(hi.x, q.x), std::max(hi.y, q.y), std::max(hi.z, q.z)}; }
            std::printf("gate %d %s normal %.2f %.2f %.2f box %.0f..%.0f %.0f..%.0f %.0f..%.0f\n", g.wi, t->name.c_str(), n.x, n.y, n.z, lo.x, hi.x, lo.y, hi.y, lo.z, hi.z); }
        gates.push_back(g);
        noCollide[i] = 1;
        coll.setOwnerEnabled(int(i), false);
        if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = true;
    }
    float ceilingZ = 1e9f;
    std::string currentScape;
    bool settlePending = true;                   // once per mission start / load: barriers whose trigger is already destroyed are gone at once
    int viewRange = opt.settings.viewRange;            // 0 low, 1 medium, 2 high (INIT.CFG DETAILSIGHT)
    auto applyScape = [&](int typeIndex) {
        const ObjectType* t = types.get(size_t(typeIndex));
        if (!t || t->scapeSets.empty()) return;
        if (t->name == currentScape) return;
        currentScape = t->name;
        std::set<std::string> on(t->scapeSets.begin(), t->scapeSets.end());
        std::set<std::string> done;
        if (std::getenv("XA_DEBUG")) { std::printf("  scape sets:"); for (const auto& s : on) std::printf(" %s", s.c_str()); std::printf("\n"); }
        for (size_t i = 0; i < world.objects().size(); i++) {
            const std::string& sn = world.objects()[i].set;
            std::string u = upperS(sn);
            if (!managedSets.count(u) || isTemplateSet(sn)) continue;
            bool vis = on.count(u) > 0;
            // collision-only meshes (*COL.3DW, e.g. RIVERCOL) are listed too: solid, but never drawn
            const bool colOnly = u.find("COL.3DW") != std::string::npos;
            if (!done.count(sn)) { done.insert(sn); if (vis && !colOnly && !netHidden.count(sn)) r.hiddenSets.erase(sn); else r.hiddenSets.insert(sn); }
            if (noCollide[i] || combat.isPickupObject(int(i))) continue;
            const Combat::Target* tg = combat.target(int(i));
            coll.setOwnerEnabled(int(i), !(tg && tg->isTarget && !tg->alive));
            coll.setScapeHidden(int(i), !vis);   // enemies still walk on it (see CollisionWorld::includeHiddenScape)
        }
        if (t->hasFog) {
            for (int k = 0; k < 3; k++) r.fogColor[k] = float(t->fogColor[k]) / 255.f;
            float fn = t->fogNear, ff = t->fogFar;
            if (t->fogDetails > 0) {      // viewing range (Options / F6, INIT.CFG DETAILSIGHT): the area's low / medium / high pair
                int d = std::clamp(viewRange, 0, t->fogDetails - 1);
                fn = t->fogDetail[d][0]; ff = t->fogDetail[d][1];
            }
            const float mul = float(opt.settings.viewDistance) / 100.f;   // Options > Detail: VIEW DISTANCE, F7 / F8
            fn *= mul; ff *= mul;
            if (ff > 0) { r.fogNear = fn * r.unitScale; r.fogFar = ff * r.unitScale; r.viewDistance = r.fogFar * 1.05f; }
        }
        ceilingZ = t->hasMaxHeight ? t->maxHeight * r.unitScale : 1e9f;
        std::printf("Scape %s (%zu sets, ceiling %.0f, fog %s %.0f..%.0f rgb %d,%d,%d)\n", t->name.c_str(), on.size(), ceilingZ, t->hasFog ? "on" : "off",
                    r.fogNear, r.fogFar, t->fogColor[0], t->fogColor[1], t->fogColor[2]);
        enemies.measureGround();   // units of the area that just became solid
    };
    auto applyScapeByName = [&](const std::string& n) {
        std::string un = upperS(n);
        for (size_t t = 0; t < types.size(); t++) if (upperS(types.get(t)->name) == un) { applyScape(int(t)); return; }
    };
    for (size_t t = 0; t < types.size(); t++)
        if (types.get(t)->behavior == "SCAPESWITCH_START" && upperS(types.get(t)->name) == "SWITCH_START") { applyScape(int(t)); break; }
    auto checkGates = [&](Vec3 from, Vec3 to) {
        if (from.x > 1e8f) return;
        Vec3 d = to - from;
        if (dot(d, d) < 1e-8f) return;
        for (auto& g : gates)
            for (size_t k = 0; k + 2 < g.tri.size(); k += 3) {
                // segment / triangle (Moller-Trumbore)
                Vec3 e1 = g.tri[k + 1] - g.tri[k], e2 = g.tri[k + 2] - g.tri[k];
                Vec3 p = cross(d, e2); float det = dot(e1, p);
                if (std::fabs(det) < 1e-9f) continue;
                float inv = 1.f / det; Vec3 s0 = from - g.tri[k];
                float u = dot(s0, p) * inv; if (u < 0 || u > 1) continue;
                Vec3 q = cross(s0, e1); float v = dot(d, q) * inv; if (v < 0 || u + v > 1) continue;
                float tt = dot(e2, q) * inv; if (tt < 0 || tt > 1) continue;
                if (std::getenv("XA_DEBUG")) std::printf("gate %d fired: %.1f,%.1f,%.1f -> %.1f,%.1f,%.1f\n", g.wi, from.x, from.y, from.z, to.x, to.y, to.z);
                applyScape(g.type);
                break;
            }
    };
    // objects waiting for APPEAR_WHEN_DESTROYED are not there yet; removed barriers stay away
    auto eventVisibility = [&](size_t i) {
        const ObjectType* st = types.get(world.objects()[i].objClass);
        if (!st || st->whenDestroyed.empty()) return;
        int kind = st->whenDestroyed.front().kind, last = st->whenDestroyed.back().kind;
        bool done = i < shieldDown.size() && shieldDown[i] == 1;
        bool gone = (kind == 4 && !done) || ((last == 0 || last == 3 || (last == 2 && st->whenDestroyed.size() > 1)) && done);
        if (!gone) return;
        coll.setOwnerEnabled(int(i), false);
        combat.setActive(int(i), false);
        enemies.setActive(int(i), false);
        if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = true;
    };
    auto applyMission = [&](std::string name, bool restart) {
        if (!mission.load(fs, lv, name, opt.difficulty)) { std::printf("Mission %s not found\n", name.c_str()); return false; }
        for (auto& g : gates) g.armed = false;                // the destroyed-TYP gates re-arm per mission
        settlePending = true;
        for (int v = 0; v < 3; v++) for (int k = 0; k < 4; k++) if (mission.scaleSpeed[v][k] > 0) speedScale[v][k] = mission.scaleSpeed[v][k];
        std::set<std::string> want(mission.enemySets.begin(), mission.enemySets.end());
        const auto& objs = world.objects();
        for (size_t i = 0; i < objs.size(); i++) {
            std::string set = upperS(objs[i].set);
            if (!enemySets.count(set)) continue;
            bool on = want.count(set) > 0;
            bool wasOn = activeSets.count(set) > 0;
            // Restarting a mission restores it as it was at its start: units destroyed in an earlier
            // mission of the same set (e.g. the convoy of mission 2 in mission 3) stay destroyed.
            if (restart && on && wasOn && i < startAlive.size() && !startAlive[i]) continue;
            if (on && (!wasOn || restart)) { combat.resetTarget(int(i)); if (i < shieldDown.size()) shieldDown[i] = 0; if (i < eventStage.size()) eventStage[i] = 0; }
            combat.setActive(int(i), on);
            const Combat::Target* tg = combat.target(int(i));
            coll.setOwnerEnabled(int(i), on && !(tg && tg->isTarget && !tg->alive));
            if (on != wasOn || restart) enemies.setActive(int(i), on);
            if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) if (!on) in->hidden = true;
            if (on) eventVisibility(i);
        }
        activeSets = want;
        if (restart) combat.missionRestarted(); else combat.missionStarted();
        if (!restart || startAlive.empty()) {
            startAlive.assign(objs.size(), 1);
            for (size_t i = 0; i < objs.size(); i++) if (const Combat::Target* tg = combat.target(int(i))) startAlive[i] = tg->alive ? 1 : 0;
        }
        combat.scaleAdvShots = mission.scaleAdv; combat.scaleEnemyShots = mission.scaleEnemy;
        missionClock = 0;
        missionStatus.clear();                      // the window title showed the previous mission's result
        if (!mission.scape.empty()) { currentScape.clear(); applyScapeByName(mission.scape); }
        borderPoly.clear(); outsideTicks = 0; wasInside = false;
        if (!restart || missionStartPos.x == 0.f) { missionStartPos = heli.pos; missionStartYaw = heli.yaw; }
        if (!mission.border.empty() && !mission.noBorder) {
            std::vector<uint8_t> raw;
            if (MissionFile::readFile(fs, lv, opt.difficulty, mission.border, raw)) {
                std::istringstream in(decodeText(raw)); std::string line;
                while (std::getline(in, line)) {
                    size_t k = line.find("DSTPOS");
                    if (k == std::string::npos) continue;
                    std::istringstream ls(line.substr(k + 6)); float x, y;
                    if (ls >> x >> y) borderPoly.push_back({x * r.unitScale, y * r.unitScale, 0});
                }
            }
            if (borderPoly.size() < 3) borderPoly.clear();
        }
        combat.rescued.clear();
        if (upperS(mission.file) == lastMissionFile) missionTimer = missionTimerStart;
        else { missionTimer += float(mission.timeLimit) * 1.33f; missionTimerStart = missionTimer; lastMissionFile = upperS(mission.file); }
        if (mission.timeLimit > 0) timerShown = true;
        std::printf("Mission %s: enemy sets", mission.file.c_str());
        for (auto& x : mission.enemySets) std::printf(" %s", x.c_str());
        std::printf(", %zu goal rules\n", mission.rules.size());
        return true;
    };
    if (playerInst) {
        enemies.init(world, types, defs, paths, r, combat, coll);
        // lifts, gates and trains outside the mission enemy sets run all the time (dispatcher: always active)
        for (size_t i = 0; i < world.objects().size(); i++)
            if (!enemySets.count(upperS(world.objects()[i].set)) && enemies.isMover(int(i))) enemies.setActive(int(i), true);
        if (std::getenv("XA_SETS")) {
            std::map<std::string, std::vector<int>> bySet;
            for (size_t q = 0; q < world.objects().size(); q++) bySet[world.objects()[q].set].push_back(int(q));
            for (auto& [sn, v] : bySet) {
                float mn[3] = {1e9f, 1e9f, 1e9f}, mx[3] = {-1e9f, -1e9f, -1e9f};
                std::map<std::string, int> tc;
                for (int q : v) { const auto& o = world.objects()[size_t(q)]; for (int k = 0; k < 3; k++) { mn[k] = std::min(mn[k], o.pos[k] * r.unitScale); mx[k] = std::max(mx[k], o.pos[k] * r.unitScale); }
                    const ObjectType* tq = types.get(o.objClass); tc[tq ? tq->name : "?"]++; }
                std::printf("set %-14s %4zu objs  x %.0f..%.0f y %.0f..%.0f z %.0f..%.0f  hidden %d :", sn.c_str(), v.size(), mn[0], mx[0], mn[1], mx[1], mn[2], mx[2], int(r.hiddenSets.count(sn)));
                int k = 0; for (auto& [tn, n] : tc) { if (k++ < 40) std::printf(" %s*%d", tn.c_str(), n); }
                std::printf("\n");
            }
        }
        if (const char* pn = std::getenv("XA_PARTS")) {   // testing: list the parts of the models of matching object classes
            for (size_t m = 0; m < models.models().size(); m++) {
                const Model& md = models.models()[m];
                const ObjectType* tq = md.objClass >= 0 ? types.get(size_t(md.objClass)) : nullptr;
                std::string nm = md.name + " " + (tq ? tq->name : "");
                if (nm.find(pn) == std::string::npos) continue;
                std::printf("model %zu %s class %s alias %d parts %zu verts %zu polys %zu\n", m, md.name.c_str(), tq ? tq->name.c_str() : "?", md.aliasOf, md.parts.size(), md.verts.size() / 3, md.polys.size());
                for (size_t k = 0; k < md.parts.size(); k++) std::printf("   part %zu parent %d pivot %d %d %d var %d bb %d\n", k, md.parts[k].parent, md.parts[k].pivot[0], md.parts[k].pivot[1], md.parts[k].pivot[2], md.parts[k].variableOffset, int(md.parts[k].billboard));
                if (std::getenv("XA_POLYS"))   // drawType, kind, blend and z range of every polygon
                    for (size_t k = 0; k < md.polys.size(); k++) {
                        const Polygon& pq = md.polys[k];
                        int z0 = 1 << 30, z1 = -(1 << 30);
                        for (auto vi : pq.idx) { int z = md.verts[size_t(vi) * 3 + 2]; z0 = std::min(z0, z); z1 = std::max(z1, z); }
                        std::printf("   poly %zu kind %d drawType %d blend %d n %zu z %d..%d color %04x tex %d\n", k, int(pq.kind), int(pq.drawType), int(polygonBlend(pq)), pq.idx.size(), z0, z1,
                                    unsigned(pq.color), int(pq.texture));
                    }
            }
        }
        if (std::getenv("XA_DEBUG_Z"))
            for (size_t q = 0; q < world.objects().size(); q++) {
                int wi = int(q);
                const ObjectType* tq = types.get(world.objects()[q].objClass);
                if (!tq || tq->name.find(std::getenv("XA_DEBUG_Z")) == std::string::npos) continue;
                { const Model& sm = models.models()[world.objects()[q].proto]; int li = sm.lods.empty() ? int(world.objects()[q].proto) : sm.lods[0]; const Model& g = models.models()[size_t(li)]; const Model& ga = g.aliasOf >= 0 ? models.models()[size_t(g.aliasOf)] : g;
                  std::printf("  verts:"); for (size_t k = 0; k + 2 < ga.verts.size(); k += 3) std::printf(" (%d %d %d)", ga.verts[k], ga.verts[k + 1], ga.verts[k + 2]); std::printf("  polys %zu angles %d %d %d\n", ga.polys.size(), world.objects()[q].angle[2], world.objects()[q].angle[3], world.objects()[q].angle[4]); }
                std::printf("obj %d %s set %s pos %.0f %.0f %.0f radius %.1f proto %s\n", wi, tq->name.c_str(), world.objects()[q].set.c_str(), world.objects()[q].pos[0] * r.unitScale, world.objects()[q].pos[1] * r.unitScale, world.objects()[q].pos[2] * r.unitScale, float(world.objects()[q].radius) * r.unitScale, models.models()[world.objects()[q].proto].name.c_str());
                continue;
                const auto& o = world.objects()[size_t(wi)];
                const Model& m = models.models()[o.proto];
                int li = m.lods.empty() ? int(o.proto) : m.lods[0];
                const Model& g = models.models()[size_t(li)];
                const Model& gg = g.aliasOf >= 0 ? models.models()[size_t(g.aliasOf)] : g;
                int32_t mn = 1 << 30, mx = -(1 << 30);
                for (size_t k = 2; k < gg.verts.size(); k += 3) { mn = std::min(mn, gg.verts[k]); mx = std::max(mx, gg.verts[k]); }
                for (int l : m.lods) { const Model& lm = models.models()[size_t(l)]; const Model& la = lm.aliasOf >= 0 ? models.models()[size_t(lm.aliasOf)] : lm;
                    std::printf("   lod %s alias %d polys %zu verts %zu\n", lm.name.c_str(), lm.aliasOf, la.polys.size(), la.verts.size() / 3); }
                std::printf("obj %d set %s %s z %.2f model %s bbox z %d..%d verts z %d..%d angles %d %d %d\n", wi, o.set.c_str(), types.get(o.objClass) ? types.get(o.objClass)->name.c_str() : "?", o.pos[2] * r.unitScale,
                            gg.name.c_str(), m.bboxMin[2], m.bboxMax[2], mn, mx, o.angle[2], o.angle[3], o.angle[4]);
            }
        combat.onDestroyed = [&](int wi) { return enemies.startCrash(wi); };
        combat.onExplosion = [&](Vec3 at, float size, bool big) {   // controller: explosions close to the player shake
            Vec3 d = at - heli.pos; float dist = std::sqrt(dot(d, d)), range = 40.f + size * 12.f;
            if (dist < range) pad::rumble((1.f - dist / range) * std::min(1.f, 0.3f + size * 0.12f) * (big ? 1.f : 0.7f), big ? 350 : 200);
        };
        // pickup messages (RE 0x79390 handlers, texts from INGAME.CHR, shown 120 ticks at y 354)
        combat.onPickup = [&](int x) {
            static const char* weapons[3] = {"RAZOR GUN", "LASER CANNON", "FIRE FLASH"};
            std::string m;
            auto fmt1 = [&](int id, const std::string& a) { std::string f = ingameText.get(id); auto p = f.find("%s"); if (p != std::string::npos) f.replace(p, 2, a); return f; };
            switch (x) {
            case 0: m = ingameText.get(21); break;                         // SMART BOMB
            case 1: m = ingameText.get(22); break;                         // THUNDERBOLT
            case 3: m = ingameText.get(23); break;                         // SCREENING DEVICE
            case 4: case 5: case 6: m = fmt1(16, lang::tr(weapons[x - 4])); break;   // AMMUNITION FOR %s
            case 7: case 8: {                                              // %s %ld
                std::string f = fmt1(17, lang::tr(weapons[x - 7])); auto p = f.find("%ld");
                if (p != std::string::npos) f.replace(p, 3, std::to_string(combat.arms.level[x - 7] + 1));
                m = f; break; }
            case 9: m = ingameText.get(18); break;                         // FIRE FLASH
            case 10: m = ingameText.get(19); break;                        // GUIDED MISSILE
            case 11: m = ingameText.get(20); break;                        // INDESTRUCTIBLE
            case 12: m = ingameText.get(14); break;                        // SHIELD ENERGY
            case 13: m = ingameText.get(15); break;                        // EXTRA SHIELD
            case 17: m = ingameText.get(24); break;                        // MAGMA
            case 2: case 14: case 15: m = Combat::extraName(x); break;      // RADAR / MEGASHIELD / NAVCOM: name only (0x79c84)
            case 18: m = ingameText.get(25); break;                        // PERSON ON BOARD
            default: break;
            }
            {   // pickup speech (0x79390 handlers -> 0x58110)
                const char* sp = nullptr;
                switch (x) {
                case 0: sp = "016.WAV"; break; case 1: sp = "036.WAV"; break;
                case 4: sp = "042.WAV"; break; case 5: sp = "048.WAV"; break; case 6: sp = "051.WAV"; break;
                case 7: sp = combat.arms.level[0] >= 2 ? "026.WAV" : "025.WAV"; break;
                case 8: sp = combat.arms.level[1] >= 2 ? "032.WAV" : "031.WAV"; break;
                case 9: sp = "035.WAV"; break; case 10: sp = "021.WAV"; break;
                case 12: sp = "013.WAV"; break; case 13: sp = "014.WAV"; break; case 18: sp = "094.WAV"; break;
                default: break;
                }
                if (sp) speakQueued = sp;
            }
            std::printf("Extra: %s (%s)\n", Combat::extraName(x), m.c_str());
            if (!m.empty()) pickupMsg = {m, 2.f, false};
        };
        if (opt.load && opt.load->hasWorld) {        // savegame: the world as it was when the mission began
            const SaveGame& sv = *opt.load;
            for (const auto& x : sv.activeSets) activeSets.insert(x);
            const auto& objs = world.objects();
            for (size_t i = 0; i < objs.size(); i++) {
                std::string set = upperS(objs[i].set);
                if (!enemySets.count(set) || !activeSets.count(set)) continue;
                combat.setActive(int(i), true);
                enemies.setActive(int(i), true);
            }
            combat.loadState(sv.alive, sv.taken);
            startAlive.assign(objs.size(), 1);
            for (size_t i = 0; i < objs.size() && i < sv.alive.size(); i++) startAlive[i] = char(sv.alive[i]);
            for (size_t i = 0; i < shieldDown.size() && i < sv.shieldDown.size(); i++) shieldDown[i] = char(sv.shieldDown[i]);
            missionTimer = sv.missionTimer; missionTimerStart = sv.missionTimerStart; timerShown = sv.timerShown; lastMissionFile = sv.lastMissionFile;
            if (sv.tank != playerTank && (sv.tank ? tankTemplate : heliTemplate) >= 0) {   // saved in the other vehicle
                playerTank = sv.tank;
                heli = Heli{}; configureVehicle(heli);
                int tpl = playerTank ? tankTemplate : heliTemplate;
                if (Renderer::Instance* ti = r.instanceForWorldObject(tpl)) { playerInst->model = ti->model; playerInst->objClass = ti->objClass; }
            }
            heli.pos = sv.heliPos; heli.yaw = sv.heliYaw; heli.vel = {};
            missionStartPos = heli.pos; missionStartYaw = heli.yaw;
            if (!sv.scape.empty()) applyScapeByName(sv.scape);
            settlePending = true;   // the saved barrier states are checked against their triggers again
        }
        if (shieldDown.size() != world.objects().size()) shieldDown.resize(world.objects().size(), 0);
        for (size_t i = 0; i < world.objects().size(); i++)
            if (!enemySets.count(upperS(world.objects()[i].set)) && !isTemplateSet(world.objects()[i].set)) eventVisibility(i);
        applyMission(opt.mission, !(opt.load && opt.load->hasWorld));
    }
    auto saveGame = [&](int level, const std::string& next, bool withWorld) {
        if (!opt.saving) return;
        SaveGame sv;
        sv.pilot = opt.difficulty; sv.level = level; sv.missionFile = upperS(next);
        sv.mission = std::max(1, std::atoi(sv.missionFile.c_str() + std::min<size_t>(5, sv.missionFile.size())));
        sv.score = combat.score + int(bonusLeft * float(combat.scorePercent)); sv.playTicks = playTicks;
        sv.arms = toSaveArms();
        if (withWorld) {
            sv.hasWorld = true; sv.heliPos = heli.pos; sv.heliYaw = heli.yaw;
            sv.activeSets.assign(activeSets.begin(), activeSets.end());
            combat.saveState(sv.alive, sv.taken);
            sv.shieldDown.assign(shieldDown.begin(), shieldDown.end());
            sv.missionTimer = missionTimer; sv.missionTimerStart = missionTimerStart; sv.timerShown = timerShown; sv.lastMissionFile = lastMissionFile;
            sv.scape = currentScape; sv.tank = playerTank;
        }
        if (!profile::write(sv)) std::printf("%s\n", ingameText.get(243).c_str());
        else std::printf("Saved P%dL%02dM%02d\n", sv.pilot, sv.level, sv.mission);
    };
    if (const char* nr = std::getenv("XA_NEAR")) {   // testing: XA_NEAR=x,y,r lists the world objects around a point
        float nx = 0, ny = 0, rad = 30; std::sscanf(nr, "%f,%f,%f", &nx, &ny, &rad);
        for (size_t i = 0; i < world.objects().size(); i++) {
            const WorldObject& o = world.objects()[i]; float x = o.pos[0] * r.unitScale, y = o.pos[1] * r.unitScale;
            if ((x - nx) * (x - nx) + (y - ny) * (y - ny) > rad * rad) continue;
            const ObjectType* t = types.get(o.objClass);
            std::printf("near %zu %s (%s) set %s at %.0f %.0f %.0f angle %d %d %d%s%s\n", i, t ? t->name.c_str() : "?", t ? t->behavior.c_str() : "?", o.set.c_str(), x, y, o.pos[2] * r.unitScale,
                        o.angle[2], o.angle[3], o.angle[4], t && !t->releaseExtra.empty() ? (" release " + t->releaseExtra).c_str() : "", t && !t->whenDestroyed.empty() ? " (events)" : "");
        }
    }
    auto typeIndexByName = [&](const std::string& n) {
        std::string un = upperS(n);
        for (size_t i = 0; i < types.size(); i++) if (upperS(types.get(i)->name) == un) return int(i);
        return -1;
    };
    // 0x57704: the TYP counts as destroyed when no object of it is left in the active lists (alive, or still
    // waiting to appear); objects of enemy sets that are not loaded don't count
    // A trigger TYP without any placed object (L2: SHIELD / SHIELDGEF wait for "GENERATOR", but the generators are
    // placed as t-gener-04-1, t-gener-04-2, ...) stands for the TYPs of the same behaviour (BUILDING_ENEMY.gen): the
    // cell-block energy walls then stand until the generators are shot (original longplay: blue walls at the start).
    std::map<int, std::set<int>> triggerClasses;
    auto classesOf = [&](int cls) -> const std::set<int>& {
        auto it = triggerClasses.find(cls);
        if (it != triggerClasses.end()) return it->second;
        std::set<int>& cs = triggerClasses[cls];
        cs.insert(cls);
        bool placed = false;
        for (const WorldObject& o : world.objects()) if (int(o.objClass) == cls && !isTemplateSet(o.set)) { placed = true; break; }
        const ObjectType* tt = types.get(size_t(cls));
        if (!placed && tt && !tt->behavior.empty())
            for (size_t k = 0; k < types.size(); k++) if (int(k) != cls && types.get(k)->behavior == tt->behavior) cs.insert(int(k));
        return cs;
    };
    auto typeGone = [&](const std::string& typ) {
        int cls = typeIndexByName(typ);
        if (cls < 0) return true;
        const std::set<int>& cset = classesOf(cls);
        bool inInactive = false, inActive = false;   // objects of the TYP in sets of other missions / of this mission
        for (size_t i = 0; i < world.objects().size(); i++) {
            const WorldObject& o = world.objects()[i];
            if (!cset.count(int(o.objClass)) || isTemplateSet(o.set)) continue;
            std::string set = upperS(o.set);
            if (enemySets.count(set) && !activeSets.count(set)) { inInactive = true; continue; }
            inActive = true;
            const ObjectType* et = types.get(o.objClass);
            int kind = et && !et->whenDestroyed.empty() ? et->whenDestroyed.back().kind : -1;
            if (i < shieldDown.size() && shieldDown[i] == 1 && kind != 4) continue;      // removed
            const Combat::Target* t = combat.target(int(i));
            if (t && t->isTarget && !t->alive) continue;
            if (combat.pickupTaken(int(i))) continue;                                        // collected extras / hostages
            return false;
        }
        // a TYP that only another mission places (L1 MISS_55: SHIELD of the end cave waits for t-gener-56-1 of MISS_56) has not
        // been destroyed, it is not there yet: the barrier must not drop (the save then kept it gone in MISS_56)
        return inActive || !inInactive;
    };
    enemies.typePresent = [&](const std::string& typ) { return !typeGone(typ); };   // ACTIVATION_WHEN_DESTROYED (0x59d1c)
    Briefing briefing;
    std::set<std::string> autoCollide;                   // testing (XA_AUTOGOAL): objects of these TYPs count as being in their sphere
    std::function<bool(const MissionFile::Cond&)> evalCond;
    evalCond = [&](const MissionFile::Cond& c) -> bool {
        switch (c.kind) {
        case MissionFile::Cond::Destroyed: {
            // 0x38bf0: "TYP a,b" sums the objects of all listed types: without NR none of them may be left,
            // with NR the destroyed ones of all types together count.
            // "DESTROYED TYP ADV" (L2 / L4 MISS_11, the ending flights): the loader never puts the player's
            // types (ADV_HELI, ADV_TANK, cockpits, 0x608b4) into the object lists, so they count 0 and the goal
            // is met as soon as goals are checked again, i.e. when the briefing flight is over.
            std::vector<int> classes;
            {
                std::string rest = c.typ;
                while (true) {
                    size_t p = rest.find(',');
                    std::string one = rest.substr(0, p);
                    if (!one.empty()) {
                        int cls = typeIndexByName(one); if (cls < 0) return false;
                        const ObjectType* ct = types.get(size_t(cls));
                        const std::string bh = ct ? ct->behavior : std::string();
                        if (!(bh == "CAMERA" || bh.rfind("ADV_", 0) == 0 || bh.rfind("NET_", 0) == 0)) classes.push_back(cls);   // 0x608b4: never listed
                    }
                    if (p == std::string::npos) break;
                    rest = rest.substr(p + 1);
                }
            }
            int dead = 0, total = 0;
            for (size_t i = 0; i < world.objects().size(); i++) {
                if (std::find(classes.begin(), classes.end(), int(world.objects()[i].objClass)) == classes.end() || isTemplateSet(world.objects()[i].set)) continue;
                std::string set = upperS(world.objects()[i].set);
                if (enemySets.count(set) && !activeSets.count(set)) continue;
                const Combat::Target* t = combat.target(int(i));
                total++;
                bool removed = false;
                if (i < shieldDown.size() && shieldDown[i] == 1)
                    if (const ObjectType* et = types.get(world.objects()[i].objClass); et && !et->whenDestroyed.empty())
                        removed = et->whenDestroyed.back().kind != 4;
                // 0x38bf0 counts the objects still in the lists: a unit leaves them at the end of its death
                // sequence (0x7295c), so the mothership counts until its explosions are over
                if (enemies.dying(int(i))) continue;
                if (t && t->alive && !removed) {
                    if (std::getenv("XA_DEBUG")) {
                        const Renderer::Instance* gi = r.instanceForWorldObject(int(i));
                        std::printf("goal %s: obj %zu set %s still alive (target %d active %d hidden %d at %.0f %.0f %.0f)\n", c.typ.c_str(), i, set.c_str(), int(t->isTarget), int(t->active),
                                    gi ? int(gi->hidden) : -1, gi ? gi->pos.x : 0.f, gi ? gi->pos.y : 0.f, gi ? gi->pos.z : 0.f);
                    }
                    continue;
                }
                dead++;
            }
            // 0x57704: met when no object of the TYP is left in the active lists, also when the
            // current difficulty's enemy file has none (e.g. L1 MISS_04 e-PANTHER-04-4 only in enemx004)
            return c.nr > 0 ? dead >= c.nr : dead == total;
        }
        case MissionFile::Cond::Rescued: {
            int need = c.nr > 0 ? c.nr : 1, got = 0;
            std::string rest = c.typ;
            while (!rest.empty()) {
                size_t p = rest.find(',');
                int cls = typeIndexByName(rest.substr(0, p));
                if (cls >= 0) { auto it = combat.rescued.find(cls); if (it != combat.rescued.end()) got += it->second; }
                if (p == std::string::npos) break;
                rest = rest.substr(p + 1);
            }
            return got >= need;
        }
        case MissionFile::Cond::Collided: {
            Vec3 c3{c.sphere[0] * r.unitScale, c.sphere[1] * r.unitScale, c.sphere[2] * r.unitScale};
            const float rad = c.sphere[3] * r.unitScale;
            // 0x38ee3: the TYP is the player's own vehicle type -> the sphere is tested against the player (0x38f7e otherwise)
            const int mineCls = typeIndexByName(playerTank ? "ADV_PANZA" : "ADV");
            const int wantCls = typeIndexByName(c.typ);
            if (c.typ.empty() || (wantCls >= 0 && wantCls == mineCls) || (wantCls < 0 && upperS(c.typ) == (playerTank ? "ADV_PANZA" : "ADV"))) {
                Vec3 d = heli.pos - c3;
                return deathTimer <= 0 && dot(d, d) < rad * rad;
            }
            // another type: its listed objects (never the player's types, 0x608b4) inside the sphere against all of them
            if (autoCollide.count(upperS(c.typ))) return true;            // testing (XA_AUTOGOAL)
            int total = 0, inside = 0;
            std::string rest = c.typ;
            while (true) {
                size_t pc = rest.find(',');
                const std::string one = rest.substr(0, pc);
                if (!one.empty()) {
                    const int cls = typeIndexByName(one); if (cls < 0) return false;
                    const ObjectType* ct = types.get(size_t(cls));
                    const std::string bh = ct ? ct->behavior : std::string();
                    if (!(bh == "CAMERA" || bh.rfind("ADV_", 0) == 0 || bh.rfind("NET_", 0) == 0))
                        for (size_t i = 0; i < world.objects().size(); i++) {
                            if (int(world.objects()[i].objClass) != cls || isTemplateSet(world.objects()[i].set)) continue;
                            const std::string set = upperS(world.objects()[i].set);
                            if (enemySets.count(set) && !activeSets.count(set)) continue;
                            total++;
                            const Combat::Target* t = combat.target(int(i));
                            const Renderer::Instance* in = r.instanceForWorldObject(int(i));
                            if (!in || (t && !t->alive) || enemies.dying(int(i))) continue;
                            Vec3 d = in->pos - c3;
                            const float rr = rad + in->radius;
                            if (dot(d, d) < rr * rr) inside++;
                        }
                }
                if (pc == std::string::npos) break;
                rest = rest.substr(pc + 1);
            }
            return c.nr > 0 ? inside >= c.nr : inside == total;
        }
        case MissionFile::Cond::PathEnd: {
            int cls = typeIndexByName(c.typ);
            for (size_t i = 0; i < world.objects().size(); i++)
                if (int(world.objects()[i].objClass) == cls && enemies.pathEndReached(int(i))) return true;
            return false;
        }
        default: return false;
        }
    };

    briefing.textLength = [&](int id) { return int(missionText.get(id).size()); };
    briefing.sound = [&](const char* wav) { if (audio.ok()) audio.play(audio.sound(wav), 0.8f, 0.f, false); };
    // briefing voices: MISSIONS\SPEAK.CHR lists the SPEAK_E\LEVELnn files of a text (played one after the other)
    TextDB speakText; speakText.load(fs, std::string(lv) + "\\MISSIONS\\SPEAK.CHR");
    std::vector<std::string> voiceQueue; int briefVoice = 0;
    const int briefMode = opt.settings.briefing;
    briefing.showText = briefMode != 2;
    briefing.speakText = [&](int id) {
        if (briefMode == 0 || !audio.ok() || !opt.settings.speech) return false;
        std::string list = speakText.get(id);
        if (list.empty()) return false;
        if (briefVoice) { audio.stop(briefVoice); briefVoice = 0; }
        voiceQueue.clear();
        std::string cur;
        for (char c : list + ",") { if (c == ',') { if (!cur.empty()) voiceQueue.push_back(cur); cur.clear(); } else if (c != ' ') cur += c; }
        for (const auto& v : voiceQueue) {           // the voice files must exist (else the text is shown)
            char path[64]; std::snprintf(path, sizeof path, "SPEAK_E\\LEVEL%02d\\%s", opt.level, v.c_str());
            if (audio.sound(path) >= 0) return true;
        }
        voiceQueue.clear();
        return false;
    };
    briefing.voiceBusy = [&]() { return !voiceQueue.empty() || (briefVoice && audio.playing(briefVoice)); };
    briefing.findObject = [&](const std::string& n, Vec3& p, float& rad) {
        int cls = typeIndexByName(n);
        for (size_t i = 0; i < world.objects().size(); i++) {
            if (int(world.objects()[i].objClass) != cls || isTemplateSet(world.objects()[i].set)) continue;
            std::string set = upperS(world.objects()[i].set);
            if (enemySets.count(set) && !activeSets.count(set)) continue;
            if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) { p = in->pos; rad = in->radius; return true; }
        }
        return false;
    };
    auto startMissionIntro = [&]() {
        bool scriptedRun = (opt.flySeconds > 0 || opt.haveCam) && opt.briefShot < 0;
        if (!scriptedRun) briefing.start(mission, fs, lv, r.unitScale);
        // 0x35be3: [SCROLLTEXT] n puts MISSION.CHR text n (if shorter than 128 characters) into the ticker at the
        // bottom of the screen and restarts it; without it the previous text keeps running
        if (mission.scrollText >= 0) {
            std::string st = missionText.get(mission.scrollText);
            for (auto& ch : st) if (ch == '\n' || ch == '\r' || ch == '\t') ch = ' ';
            if (st.size() < 128) { tickerText = st; tickerStart = -1; }   // started on the next frame
        }
    };
    if (playerInst) startMissionIntro();

    // ---- music: the GOG release has the CD audio as MUSIC\track_NN.ogg. INIT.CFG maps the
    // XMI names (alphabetical) to CD tracks: CDAUDIOTRACKS=13@17@18@19@2@...
    std::string currentMusic;
    auto playMusic = [&](std::string xmi, bool loop) {
        xmi = upperS(xmi);
        if (auto d = xmi.find('.'); d != std::string::npos) xmi.resize(d);
        if (loop && xmi == currentMusic) return;
        if (!opt.settings.music) return;
        std::string p = musicTrack(fs, xmi);
        if (p.empty()) return;
        if (audio.playMusic(p, loop)) currentMusic = loop ? xmi : "";
        else std::printf("Music %s (%s) not found\n", xmi.c_str(), p.c_str());
    };
    bool wasBriefing = false;

    // speech (DATA.SFX\SPEAK_E, played by 0x58060: a new phrase replaces the one running)
    int speechVoice = 0, distortVoice = 0;
    auto speak = [&](const char* file) {
        if (!audio.ok()) return;
        if (speechVoice) audio.stop(speechVoice);
        speechVoice = audio.play(audio.sound(std::string("SPEAK_E\\") + file), 1.f, 0.f, false);
    };
    int rotorVoice = audio.ok() && !playerTank ? audio.play(audio.sound("ROTOR04.WAV"), 0.f, 0.f, true) : 0;
    float aimPitch = -0.05f;
    size_t pylon = 0;
    Vec3 leadSmooth{1e9f, 0, 0};                 // lead point on the screen (smoothed)
    int lockedTarget = -1;                       // world index of the locked enemy (0x253800; guided rockets)
    bool lockReq1 = false, lockReq2 = false;     // Lock Target No. 1 / No. 2 pressed (0x253cc0 / 0x253cc2)
    bool lockCycling = false; float lockCycleTick = -1;   // 0x1930fc / 0x253844: stepping outwards with No. 2
    std::vector<int> visibleTargets;             // on-screen enemies (smart bomb)

    // Free camera state
    Vec3 eye{0, 0, 0}; float yaw = 90, pitch = -35;
    if (opt.haveCam) { eye = {opt.cam[0], opt.cam[1], opt.cam[2]}; yaw = opt.cam[3]; pitch = opt.cam[4]; }
    else if (playerInst) { eye = heli.pos + Vec3{0, -67, 37}; pitch = -8; }
    else {
        float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
        for (const auto& o : world.objects()) for (int a = 0; a < 3; a++) {
            mn[a] = std::min(mn[a], o.pos[a] * r.unitScale); mx[a] = std::max(mx[a], o.pos[a] * r.unitScale);
        }
        eye = {(mn[0] + mx[0]) / 2, mn[1] - 300.f, mx[2] + 400.f};
    }
    // Chase camera state
    float camYaw = heli.yaw;
    // external view look-around (OpenAssault addition): fixed side (F3 cycles, or Alt / pad A + arrows) and a free offset
    // (Alt + mouse, or pad A + right stick) that returns to the fixed side when released
    float fixedTarget = 0, fixedYaw = 0, orbYaw = 0, orbPitch = 0;
    bool lookHeld = false;
    if (std::getenv("XA_HUDOFF")) hudOn = false;                                                    // testing: start with the HUD off
    if (const char* fv = std::getenv("XA_FIXEDVIEW")) fixedTarget = fixedYaw = float(std::atoi(fv)) * 1.5707963f;   // testing: 0 behind, 1 right, 2 front, 3 left
    Vec3 chaseEye = heli.pos + Vec3{0, -45, 14};

    if (flying && opt.shot.empty()) SDL_SetRelativeMouseMode(SDL_TRUE);
    bool running = true; Uint64 last = SDL_GetPerformanceCounter();
    int shotIndex = 0;
    int recLeft = 0, recIndex = 0; std::string recDir;      // F11 frame recorder
    bool quitAfterShot = false, crashShotNow = false;
    float simTime = 0, accumulator = 0;
    const float step = 1.f / 60.f;
    float mouseYawLeft = 0;
    // 0x6458e: idle hover. Without forward / sideways / turn input the helicopter drifts every tick by
    // x += sin(((T + phase) * 27) & 0xfff) / rand(1500..3000) and z += sin((T * 33) & 0xfff) / rand(1000..8000)
    // game units (integer division, TRIG.IMG sine, 16383 = 1). Input picks a new phase rand(0x400..0x1000);
    // after 50 ticks on the ground it stops. Also runs during the briefing.
    float cutTick = -1; Vec3 cutCam;                 // HELIMOTION cutscene camera (ticks since its start, position)
    int bobTick = 0, bobPhase = 0x400, bobLanded = -1;
    float bobAcc = 0;
    auto bobRand = [](int lo, int hi) { return lo + std::rand() % (hi - lo + 1); };
    auto bobSin = [](int a) { return int(std::lround(16383.0 * std::sin(double(a & 0xfff) * 6.283185307179586 / 4096.0))); };
    auto hoverBob = [&](bool input) {
        bobTick++;
        if (heli.landed) { if (bobLanded < 0) bobLanded = bobTick; } else bobLanded = -1;
        if (bobLanded >= 0 && bobTick - bobLanded >= 50) return;
        if (input) { bobPhase = bobRand(0x400, 0x1000); return; }
        heli.pos.x += float(bobSin((bobTick + bobPhase) * 27) / bobRand(1500, 3000)) * r.unitScale;
        heli.pos.z += float(bobSin(bobTick * 33) / bobRand(1000, 8000)) * r.unitScale;
    };
    // remappable controls (Options > Controls Setup)
    auto held = [&](Control c) {
        const Uint8* ks = SDL_GetKeyboardState(nullptr);
        Uint32 mb = SDL_GetMouseState(nullptr, nullptr);
        for (int slot = 0; slot < 2; slot++) {
            int v = opt.settings.keys[c][slot];
            if (v >= kMouse) { if (mb & SDL_BUTTON(v - kMouse)) return true; }
            else if (v > 0 && v < SDL_NUM_SCANCODES && ks[v] && !chatOpen) return true;
        }
        return touch::held(c) || (opt.settings.pad[c] >= pad::kPad && pad::held(opt.settings.pad[c] - pad::kPad));
    };
    auto pressed = [&](Control c, const SDL_Event& ev) {
        if (touch::pressed(c, ev)) return true;
        if (opt.settings.pad[c] >= pad::kPad && pad::lastPressed() == opt.settings.pad[c] - pad::kPad) return true;
        for (int slot = 0; slot < 2; slot++) {
            int v = opt.settings.keys[c][slot];
            if (v >= kMouse && ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == v - kMouse) return true;
            if (v > 0 && v < kMouse && ev.type == SDL_KEYDOWN && !ev.key.repeat && int(ev.key.keysym.scancode) == v) return true;
        }
        return false;
    };
    int forceVehicle = (!opt.netMap.empty() && (opt.settings.netTank || std::getenv("XA_NETTANK"))) ? 2 : 0;   // cheat: 1 helicopter, 2 tank (network free flight: the chosen vehicle)
    float scripted = opt.flySeconds;           // --fly: run the simulation with fixed input first
    float titleTimer = 0;
    bool askQuit = false;                        // Esc in a menu-started game: TERMINATE MISSION? (Y/N)
    float levelDone = -1;                        // seconds until the next operation area loads
    // ---- network game: bots, hits between the participants, respawns, home pads, end of the game, and with
    // --host / --join the other machines (docs/NETWORK_PLAN.md, milestone 3). Each machine owns its player (the
    // host also the bots): the shooter's machine decides about hits, the victim's machine about the shot-down.
    struct NetMsg { std::string text; float time = 0; };
    std::vector<NetMsg> netMsgs;                 // shot-down messages (newest last)
    struct RemoteRt {                            // a player on another machine (or a bot of the host)
        bool has = false, alive = false, crashing = false, tank = false;
        int life = -1;                           // its respawn counter (newer = respawned)
        Heli view;                               // the drawn vehicle, smoothed towards the latest state
        Vec3 tgtPos, tgtVel; float tgtYaw = 0, tgtPitch = 0, tgtRoll = 0;
    };
    RemoteRt remote[NetGame::kMaxPlayers];
    int myLife = 0;                              // the local player's respawn counter (in every State)
    float netStateClock = 0;                     // State packets: 20 per second
    double netWall0 = -1, netSimT = 0;           // scripted test runs keep real time while other machines play
    bool netHostGone = false;
    Vec3 otherPos[NetGame::kMaxPlayers], otherVel[NetGame::kMaxPlayers];   // radar, marks, lock and lead point
    int otherInst[NetGame::kMaxPlayers] = {-1, -1, -1, -1};
    auto partLocked = [&](int t) { return t <= -100 && t > -100 - NetGame::kMaxPlayers; };   // lockedTarget = -100 - slot
    auto isBotSlot = [&](int s) { for (const auto& b : bots) if (b.brain.slot == s) return true; return false; };
    auto ownsSlot = [&](int s) { return s == me || isBotSlot(s); };
    auto netNow = [] { return double(SDL_GetTicks()) / 1000.0; };
    auto netAddMsg = [&](const std::string& t, float secs = 4.f) {
        netMsgs.push_back({t, secs});
        if (netMsgs.size() > 4) netMsgs.erase(netMsgs.begin());
    };
    auto netSpawnBot = [&](BotRt& b) {
        NetPlayer& p = netGame.players[b.brain.slot];
        NetPlace pl;
        if (!netGame.pickStart(p.color, pl)) { pl.pos = heli.pos + Vec3{25.f * float(b.brain.slot), 0, 10}; pl.yaw = 0; }
        b.heli = Heli{};
        b.heli.unitScale = r.unitScale;
        if (b.tank) {                        // the tank's height above its tracks from the model (like configureVehicle)
            b.heli.tank = true; b.heli.radius = 3.f;
            const Renderer::Instance& ti = r.instances()[size_t(b.inst)];
            if (ti.model >= 0 && size_t(ti.model) < models.models().size()) b.heli.clearance = std::max(0.5f, -float(models.models()[size_t(ti.model)].bboxMin[2]) * r.unitScale);
        }
        b.heli.pos = pl.pos; b.heli.pos.z += b.heli.clearance + (b.tank ? 1.f : 6.f); b.heli.yaw = pl.yaw;
        b.heli.rotorSpeed = 1.f; b.heli.landed = false;
        b.crashing = false; b.wrecked = false; b.wreckT = 0; b.brain.reset();
        netGame.respawned(b.brain.slot);
        remote[b.brain.slot].life++;             // the bot's respawn counter (the host sends it in the bot's State)
        p.pos = b.heli.pos;
        Renderer::Instance& in = r.instances()[size_t(b.inst)];
        in.hidden = false; in.pos = b.heli.pos; in.rot = b.heli.rotation();
    };
    auto netName = [&](int slot) { return slot >= 0 && slot < NetGame::kMaxPlayers ? netGame.players[slot].name : std::string("?"); };
    std::map<int, std::string> voiceText[6];     // SPEAK_E\NETWORK\SETn\SPEECH.TXT: [n]{text}
    auto voiceLine = [&](int set, int n) {
        std::map<int, std::string>& m = voiceText[std::clamp(set, 1, 5)];
        if (m.empty()) {
            std::vector<uint8_t> raw;
            char path[64]; std::snprintf(path, sizeof path, "DATA.SFX\\SPEAK_E\\NETWORK\\SET%d\\SPEECH.TXT", std::clamp(set, 1, 5));
            if (fs.read(path, raw)) {
                const std::string t(raw.begin(), raw.end());
                for (size_t a = t.find('['); a != std::string::npos; a = t.find('[', a + 1)) {
                    const size_t b = t.find("]{", a), c = b == std::string::npos ? b : t.find('}', b);
                    if (c == std::string::npos) break;
                    m[std::atoi(t.c_str() + a + 1)] = t.substr(b + 2, c - b - 2);
                }
            }
            m[-1] = "";                          // loaded
        }
        auto it = m.find(n);
        return it == m.end() ? std::string() : it->second;
    };
    auto netVoicePlay = [&](int slot, int set, int n) {
        char f[64]; std::snprintf(f, sizeof f, "NETWORK\\SET%d\\NW%02d.DAT", std::clamp(set, 1, 5), n);
        speak(f);
        const std::string t = voiceLine(set, n);
        if (!t.empty()) { netAddMsg(netName(slot) + ": " + t); std::printf("Net voice %s: %s\n", netName(slot).c_str(), t.c_str()); }
    };
    // voice message of a category (0x99384): 1 SOS, 2 lay low, 3 after a kill, 4 threat, 5 taunt, 6 going down. The sets
    // 3-5 have fewer phrases ([0x25c51d] > 2). The player's set is the slot's (the original's menu choice is not known).
    auto netVoice = [&](int cat) {
        static const int lo[7] = {0, 10, 20, 30, 50, 70, 80}, hiFull[7] = {0, 15, 22, 49, 67, 79, 95}, hiSmall[7] = {0, 11, 20, 31, 59, 71, 82};
        if (cat < 1 || cat > 6) return;
        const int set = me % 5 + 1;
        const int n = std::uniform_int_distribution<int>(lo[cat], set > 2 ? hiSmall[cat] : hiFull[cat])(netGame.rng);
        netVoicePlay(me, set, n);
        if (netOnline) { net::Writer w; w.u8(uint8_t(me)); w.u8(uint8_t(set)); w.u8(uint8_t(n)); gNet.send(net::MsgType::Voice, w.bytes(), true); }
    };
    auto netChat = [&](const std::string& utf8) {   // F9: a line for everybody (0x46, "%s: %s")
        netAddMsg(netName(me) + ": " + lang::toFont(utf8), 8.f);
        std::printf("Net chat %s: %s\n", netName(me).c_str(), utf8.c_str());
        if (netOnline) { net::Writer w; w.u8(uint8_t(me)); w.str(utf8); gNet.send(net::MsgType::Chat, w.bytes(), true); }
    };
    // damage to a participant this machine owns (the local player or a bot)
    auto netApplyHit = [&](int victim, int shooter, float dmg) {
        if (victim == me) {                  // the player: through the normal damage path (shield, rumble, crash)
            if (deathTimer > 0) return;
            combat.damagePlayer(dmg * (playerTank ? 0.25f : 0.5f));
            if (shooter >= 0 && shooter != me) { netGame.players[me].lastAttacker = shooter; netGame.players[me].lastHitAge = 0; }
            return;
        }
        if (!netGame.hit(victim, shooter, dmg)) return;
        for (auto& b : bots) if (b.brain.slot == victim) {   // shot down: out of control, it falls
            if (b.tank) { std::printf("Net tank down: %s (slot %d)\n", netName(victim).c_str(), victim); b.wrecked = true; b.wreckT = 0; combat.explodeAt(b.heli.pos, 25.f, true); continue; }
            b.crashing = true; b.crashSpin = 2.5f + 1.5f * float(victim % 2); b.heli.vel.z = std::max(b.heli.vel.z, 3.f);
            combat.explodeAt(b.heli.pos, 6.f, false);
        }
    };
    if (netPlay) {
        for (auto& b : bots) { remote[b.brain.slot].life = 0; netSpawnBot(b); }
        combat.localSlot = me;
        combat.logShots = netOnline;
        combat.applyExtrasMode(netGame.settings.extras);
        combat.participants.assign(NetGame::kMaxPlayers, Combat::Participant{});
        combat.onParticipantPickup = [&](int slot, int extra) {
            NetPlayer& p = netGame.players[slot];
            std::printf("Net pickup: %s takes extra %d\n", p.name.c_str(), extra);
            if (!ownsSlot(slot)) return;         // a remote player's shield comes with its State
            if (extra == Combat::kExtraMaxShield) p.shield = NetGame::kMaxShield;
            else if (extra == Combat::kExtraShield) p.shield = std::min(NetGame::kMaxShield, p.shield + 2000.f);
        };
        combat.onParticipantHit = [&](int victim, int shooter, float dmg, Vec3) {
            if (!ownsSlot(shooter)) return;      // another machine's shot: only a picture here, its machine decides
            if (ownsSlot(victim)) { netApplyHit(victim, shooter, dmg); return; }
            if (!netOnline) return;
            net::Writer w; w.u8(uint8_t(victim)); w.u8(uint8_t(shooter)); w.f32(dmg);
            gNet.send(net::MsgType::Hit, w.bytes(), true);   // the victim's machine applies it
        };
    }
    auto netSendState = [&](int slot, const Heli& v, bool alive, bool crash, bool tank, int life, float shield) {
        net::Writer w;
        w.u8(uint8_t(slot)); w.u8(uint8_t((alive ? 1 : 0) | (crash ? 2 : 0) | (tank ? 4 : 0))); w.u16(uint16_t(life));
        w.f32(v.pos.x); w.f32(v.pos.y); w.f32(v.pos.z); w.f32(v.vel.x); w.f32(v.vel.y); w.f32(v.vel.z);
        w.f32(v.yaw); w.f32(v.tiltPitch); w.f32(v.tiltRoll); w.f32(shield); w.f32(netGame.elapsed);
        gNet.send(net::MsgType::State, w.bytes());
    };
    auto netReceive = [&]() {                // the other machines' packets (once per step)
        const double now = netNow();
        for (const net::Packet& pk : gNet.poll(now)) {
            net::Reader rd(pk.payload.data(), pk.payload.size());
            switch (pk.h.type) {
            case net::MsgType::State: {
                const int s = rd.u8(); const uint8_t f = rd.u8(); const int life = rd.u16();
                const float px = rd.f32(), py = rd.f32(), pz = rd.f32(), vx = rd.f32(), vy = rd.f32(), vz = rd.f32();
                const float yaw = rd.f32(), pitch = rd.f32(), roll = rd.f32(), shield = rd.f32(), elapsed = rd.f32();
                if (!rd.ok() || s < 0 || s >= NetGame::kMaxPlayers || ownsSlot(s)) break;
                const Vec3 pos{px, py, pz}, vel{vx, vy, vz};
                RemoteRt& R = remote[s];
                NetPlayer& p = netGame.players[s];
                if (!R.has) { R.view = Heli{}; R.view.unitScale = r.unitScale; R.view.pos = pos; R.view.yaw = yaw; R.view.rotorSpeed = 1.f; }
                R.has = true; R.tgtPos = pos; R.tgtVel = vel; R.tgtYaw = yaw; R.tgtPitch = pitch; R.tgtRoll = roll;
                R.alive = f & 1; R.crashing = f & 2; R.tank = f & 4;
                if (R.alive && life != R.life && !p.alive) netGame.respawned(s);   // a newer life: it is back
                if (R.alive) R.life = life;
                if (p.alive) p.shield = shield;
                p.tank = R.tank; p.active = true;
                if (pk.h.slot == 0 && gNet.role() == net::Session::Role::Client) netGame.elapsed = elapsed;   // the host's clock
                break;
            }
            case net::MsgType::Shot: {
                const int sh = rd.u8(); const uint8_t f = rd.u8(); const int tgt = int(int8_t(rd.u8()));
                const float ox = rd.f32(), oy = rd.f32(), oz = rd.f32(), vx = rd.f32(), vy = rd.f32(), vz = rd.f32();
                if (rd.ok() && sh < NetGame::kMaxPlayers && !ownsSlot(sh)) combat.addRemoteShot(sh, {ox, oy, oz}, {vx, vy, vz}, f & 1, tgt);
                break;
            }
            case net::MsgType::Hit: {
                const int v = rd.u8(), sh = rd.u8(); const float dmg = rd.f32();
                if (rd.ok() && v < NetGame::kMaxPlayers && ownsSlot(v)) netApplyHit(v, sh < NetGame::kMaxPlayers ? sh : -1, dmg);
                break;
            }
            case net::MsgType::Extra: {      // another machine's player took an extra (0x4f)
                const int kind = rd.u8(); const float ex = rd.f32(), ey = rd.f32(), ez = rd.f32();
                if (rd.ok()) combat.removeExtraAt(kind, {ex, ey, ez});
                break;
            }
            case net::MsgType::Voice: {
                const int vs = rd.u8(), set = rd.u8(), n = rd.u8();
                if (rd.ok() && vs < NetGame::kMaxPlayers && vs != me) netVoicePlay(vs, set, n);
                break;
            }
            case net::MsgType::Chat: {
                const int cs = rd.u8(); const std::string t = rd.str();
                if (rd.ok() && cs < NetGame::kMaxPlayers && cs != me) {
                    netAddMsg(netName(cs) + ": " + lang::toFont(t), 8.f);
                    std::printf("Net chat %s: %s\n", netName(cs).c_str(), t.c_str());
                }
                break;
            }
            case net::MsgType::Results: {    // the host's final table (0x4e)
                if (pk.h.slot != 0) break;
                for (int k = 0; k < NetGame::kMaxPlayers; k++) {
                    const uint8_t act = rd.u8(), kl = rd.u8(), df = rd.u8();
                    if (!rd.ok()) break;
                    NetPlayer& q = netGame.players[k];
                    if (act) { q.active = true; q.kills = kl; q.defeats = df; }
                }
                if (rd.ok()) { netGame.over = true; std::printf("Net results from the host\n"); }
                break;
            }
            case net::MsgType::Kill: {
                const int v = rd.u8(), k = int(int8_t(rd.u8()));
                if (!rd.ok() || v >= NetGame::kMaxPlayers || ownsSlot(v)) break;
                netGame.players[v].lastAttacker = -1;          // the victim's machine already chose the killer
                netGame.shotDown(v, k < NetGame::kMaxPlayers ? k : -1);
                break;
            }
            default: break;
            }
        }
        for (int s : gNet.takeLeft()) {
            if (s < 0 || s >= NetGame::kMaxPlayers) continue;
            if (s == 0 && gNet.role() == net::Session::Role::Client) { netHostGone = true; continue; }
            if (netGame.players[s].active) {
                char buf[160]; std::snprintf(buf, sizeof buf, lang::tr("%s left the game.").c_str(), netName(s).c_str());
                netAddMsg(buf); std::printf("Net: %s\n", buf);
            }
            netGame.players[s].active = false; remote[s] = RemoteRt{};
        }
        if (gNet.hostLost(now)) netHostGone = true;
        for (int s = 0; s < NetGame::kMaxPlayers; s++) {   // late joiners and names from the host's list
            const net::SlotInfo& sl = gNet.info.slots[s];
            if (ownsSlot(s) || !sl.used) continue;
            NetPlayer& p = netGame.players[s];
            if (!p.active) { p = NetPlayer{}; p.active = true; p.color = s; p.bot = sl.bot; p.tank = sl.tank; }
            p.name = sl.name;
        }
    };
    auto netStep = [&](float dt) {   // one simulation step
        if (netOnline) {
            if (scripted > 0) {          // scripted test runs: no faster than real time, the other machine plays live
                const double nowW = netNow();
                if (netWall0 < 0) netWall0 = nowW - netSimT;
                netSimT += dt;
                const double ahead = netSimT - (nowW - netWall0);
                if (ahead > 0.001) SDL_Delay(Uint32(ahead * 1000.0));
            }
            netReceive();
        }
        NetPlayer& my = netGame.players[me];
        my.pos = heli.pos; my.tank = playerTank;
        my.alive = deathTimer <= 0;
        my.shield = combat.arms.shield;
        if (my.alive && netGame.onPad(me, heli.pos) && combat.arms.shield < NetGame::kMaxShield)   // own home pad (0x36c2e)
            combat.arms.shield = std::min(NetGame::kMaxShield, combat.arms.shield + NetGame::kPadCharge * dt);
        for (auto& b : bots) {
            NetPlayer& p = netGame.players[b.brain.slot];
            Renderer::Instance& in = r.instances()[size_t(b.inst)];
            if (p.alive) {
                BotOrders o = b.brain.think(b.heli, netGame, coll, dt, netGame.rng);
                b.heli.update(o.in, dt, &coll);
                if (opt.settings.netCeiling && b.heli.pos.z > ceilingZ) { b.heli.pos.z = ceilingZ; b.heli.vel.z = std::min(b.heli.vel.z, 0.f); }   // same height limit as the player
                b.heli.rotorTicks += dt * 25.f * b.heli.rotorSpeed * 1.6f;
                if (netGame.onPad(b.brain.slot, b.heli.pos) && p.shield < NetGame::kMaxShield)
                    p.shield = std::min(NetGame::kMaxShield, p.shield + NetGame::kPadCharge * dt);
                const Vec3 muzzle = b.heli.pos + b.heli.rotation().transformPoint(b.tank ? Vec3{0, 5.f, 1.2f} : Vec3{0, 8.5f, -1.6f});
                if (o.gun) combat.fireAsParticipant(b.brain.slot, muzzle, o.aim, b.heli.vel, false);
                if (o.rocket) combat.fireAsParticipant(b.brain.slot, muzzle, o.aim, b.heli.vel, true, b.brain.target());
            } else if (b.crashing) {        // falls spinning until it hits something (like the player)
                b.heli.vel.z -= 30.f * dt;
                b.heli.yaw += b.crashSpin * dt;
                b.heli.tiltRoll = std::min(b.heli.tiltRoll + dt * 0.7f, 0.9f);
                b.heli.rotorSpeed = std::max(0.f, b.heli.rotorSpeed - dt * 0.3f);
                b.heli.rotorTicks += dt * 25.f * b.heli.rotorSpeed * 1.6f;
                b.smoke -= dt;
                if (b.smoke <= 0) { combat.smokePuff(b.heli.pos, 4.f); combat.firePuff(b.heli.pos, 2.5f); b.smoke = 0.05f; }
                Vec3 next = b.heli.pos + b.heli.vel * dt, hit; int owner;
                float g = coll.groundBelow(b.heli.pos + Vec3{0, 0, 1});
                if (coll.raycast(b.heli.pos, next, hit, owner) || (g > -1e8f && next.z - b.heli.clearance <= g) || p.deadTime > 8.f) {
                    b.crashing = false; b.wrecked = true; b.wreckT = 0;
                    combat.explodeAt(b.heli.pos, 25.f, true);
                } else b.heli.pos = next;
            } else {
                b.wreckT += dt;            // respawn: 200 ticks after being shot down (0x25391c), at least 1 s after the wreck
                if (p.deadTime >= NetGame::kRespawnDelay && b.wreckT >= 1.f) netSpawnBot(b);
            }
            p.pos = b.heli.pos;
            in.pos = b.heli.pos; in.rot = b.heli.rotation(); in.rotorTicks = b.heli.rotorTicks; in.hidden = b.wrecked;
            otherPos[b.brain.slot] = b.heli.pos; otherVel[b.brain.slot] = b.heli.vel; otherInst[b.brain.slot] = b.inst;
        }
        for (int s = 0; s < NetGame::kMaxPlayers; s++) {   // the other machines' vehicles: dead reckoning + smoothing
            if (ownsSlot(s)) continue;
            RemoteRt& R = remote[s];
            NetPlayer& p = netGame.players[s];
            const int want = R.tank && slotTank[s] >= 0 ? slotTank[s] : slotHeli[s];
            for (int vi : {slotHeli[s], slotTank[s]}) if (vi >= 0 && vi != want) r.instances()[size_t(vi)].hidden = true;
            otherInst[s] = -1;
            if (want < 0) continue;
            Renderer::Instance& in = r.instances()[size_t(want)];
            if (!R.has || !p.active) { in.hidden = true; continue; }
            R.tgtPos = R.tgtPos + R.tgtVel * dt;
            const float k = std::min(1.f, 10.f * dt);
            const Vec3 d = R.tgtPos - R.view.pos;
            if (dot(d, d) > 60.f * 60.f) R.view.pos = R.tgtPos;           // too far off (respawn): jump
            else R.view.pos = R.view.pos + d * k;
            auto turn = [&](float& ang, float t) { ang += std::remainder(t - ang, 6.2831853f) * k; };
            turn(R.view.yaw, R.tgtYaw); turn(R.view.tiltPitch, R.tgtPitch); turn(R.view.tiltRoll, R.tgtRoll);
            R.view.vel = R.tgtVel;
            if (R.alive || R.crashing) R.view.rotorTicks += dt * 25.f * 1.6f;
            p.pos = R.view.pos;
            in.pos = R.view.pos; in.rot = R.view.rotation(); in.rotorTicks = R.view.rotorTicks;
            in.hidden = !(R.alive || R.crashing);
            otherPos[s] = R.view.pos; otherVel[s] = R.view.vel; otherInst[s] = want;
        }
        {   // taken extras come back after (6 - players) * 600 ticks (0x79e13)
            int n = 0;
            for (const auto& q : netGame.players) if (q.active) n++;
            combat.extraRespawn = float(std::max(1, 6 - n) * 600) / 70.f;
        }
        if (netGame.settings.collision) {   // the vehicles push each other apart (0x2e17d5; the exact original effect is not known)
            auto push = [&](Vec3& pos, Vec3& vel, int self) {
                for (int k = 0; k < NetGame::kMaxPlayers; k++) {
                    if (k == self || !netGame.players[k].active || !netGame.players[k].alive) continue;
                    const Vec3 op = k == me ? heli.pos : otherPos[k];
                    if (k != me && otherInst[k] < 0) continue;
                    Vec3 d = pos - op;
                    const float l2 = dot(d, d), rr = 8.f;
                    if (l2 >= rr * rr || l2 < 1e-6f) continue;
                    const float l = std::sqrt(l2);
                    const Vec3 n = d * (1.f / l);
                    pos = pos + n * (rr - l);
                    const float vn = dot(vel, n);
                    if (vn < 0) vel = vel - n * (vn * 1.5f);
                }
            };
            if (my.alive) push(heli.pos, heli.vel, me);
            for (auto& b : bots) if (netGame.players[b.brain.slot].alive) push(b.heli.pos, b.heli.vel, b.brain.slot);
        }
        netGame.shieldPickups.clear();
        combat.shieldPickups(netGame.shieldPickups);
        for (int k = 0; k < NetGame::kMaxPlayers; k++) {
            Combat::Participant& cp = combat.participants[size_t(k)];
            if (k == me) cp = {heli.pos, 4.f, my.alive};
            else if (isBotSlot(k)) cp = {otherPos[k], 4.f, netGame.players[k].alive};
            else cp = {remote[k].view.pos, 4.f, netGame.players[k].active && netGame.players[k].alive && remote[k].has && remote[k].alive};
        }
        netGame.update(dt);
        for (const auto& e : netGame.takeEvents()) {
            if (e.victim == me) netVoice(6);       // "I'm going down" (0x37085 -> 0x99384, 6)
            if (netOnline && ownsSlot(e.victim)) {   // our participant is down: everybody counts it (reliable)
                net::Writer w; w.u8(uint8_t(e.victim)); w.u8(uint8_t(int8_t(e.killer)));
                gNet.send(net::MsgType::Kill, w.bytes(), true);
            }
            char buf[160];
            if (e.victim == me && e.killer >= 0) std::snprintf(buf, sizeof buf, "%s%s", netName(e.killer).c_str(), ingameText.get(221).c_str());
            else if (e.killer == me) std::snprintf(buf, sizeof buf, "%s%s%s", ingameText.get(222).c_str(), netName(e.victim).c_str(), ingameText.get(223).c_str());
            else if (e.killer >= 0) std::snprintf(buf, sizeof buf, lang::tr("%s shot down %s.").c_str(), netName(e.killer).c_str(), netName(e.victim).c_str());
            else if (e.victim == me) std::snprintf(buf, sizeof buf, "%s", lang::tr("You crashed.").c_str());
            else std::snprintf(buf, sizeof buf, lang::tr("%s crashed.").c_str(), netName(e.victim).c_str());
            netAddMsg(buf);
            std::printf("Net %.1f s: %s (kills", netGame.elapsed, buf);
            for (const auto& q : netGame.players) if (q.active) std::printf(" %d", q.kills);
            std::printf(")\n");
        }
        if (netOnline) {
            for (const auto& f : combat.fired) {   // shots fired here (the player's and the bots') for the other machines
                net::Writer w;
                w.u8(uint8_t(f.shooter)); w.u8(f.rocket ? 1 : 0); w.u8(uint8_t(int8_t(f.targetSlot)));
                w.f32(f.origin.x); w.f32(f.origin.y); w.f32(f.origin.z); w.f32(f.vel.x); w.f32(f.vel.y); w.f32(f.vel.z);
                gNet.send(net::MsgType::Shot, w.bytes());
            }
            combat.fired.clear();
            for (const auto& t : combat.taken) {   // extras the player took: gone on every machine (0x4f, reliable)
                net::Writer w; w.u8(uint8_t(t.kind)); w.f32(t.pos.x); w.f32(t.pos.y); w.f32(t.pos.z);
                gNet.send(net::MsgType::Extra, w.bytes(), true);
            }
            combat.taken.clear();
            netStateClock -= dt;
            if (netStateClock <= 0) {        // 20 State packets a second (the original: at most every 6 ticks)
                netStateClock += 0.05f;
                netSendState(me, heli, my.alive, crashing, playerTank, myLife, combat.arms.shield);
                for (const auto& b : bots)
                    netSendState(b.brain.slot, b.heli, netGame.players[b.brain.slot].alive, b.crashing, b.tank, remote[b.brain.slot].life,
                                 netGame.players[b.brain.slot].shield);
            }
            if (netHostGone && !endScreen && !netGame.over) {
                std::printf("Net: the host is gone\n");
                netAddMsg(lang::tr("The connection to the host is lost."));
                netGame.over = true;
            }
        }
        if (netGame.over && !endScreen) {   // objective reached or time up (0x964e0): results
            endScreen = true; endT = 0; endToMenu = true;
            if (netOnline && gNet.role() == net::Session::Role::Host) {   // the final table for everyone (0x4e)
                net::Writer w;
                for (const auto& q : netGame.players) { w.u8(q.active ? 1 : 0); w.u8(uint8_t(q.kills)); w.u8(uint8_t(q.defeats)); }
                gNet.send(net::MsgType::Results, w.bytes(), true);
            }
            std::printf("Net game over after %.1f s:", netGame.elapsed);
            for (const auto& q : netGame.players) if (q.active) std::printf(" %s %d/%d", q.name.c_str(), q.kills, q.defeats);
            std::printf("\n");
            scripted = std::min(scripted, 0.f);
        }
    };
    while (running) {
        SDL_Event e;
        bool takeShot = false;
        bool startRec = std::getenv("XA_AUTOREC") && recLeft <= 0 && recIndex == 0 && !opt.menu;   // testing: record at once
        float mouseDX = 0, mouseDY = 0;
        lookHeld = false;
        touch::show(askQuit ? touch::Ask : (endScreen || briefing.active()) ? touch::Tap
                            : touch::Game | (playerTank ? touch::Tank : 0) | (combat.arms.weapon3 ? touch::Weapon3 : 0));
        while (SDL_PollEvent(&e)) {
            if (fullscreenKey(e)) { setFullscreen(win, opt.settings, !opt.settings.fullscreen); continue; }
            pad::event(e);
            if (SDL_Keycode pk = pad::menuKey(e, true)) {   // Start = Esc; A skips the briefing / continues / answers Y
                if (pk == SDLK_ESCAPE) e = keyEvent(pk);
                else if (askQuit) e = keyEvent(SDLK_y);
                else if (briefing.active() || endScreen) e = keyEvent(SDLK_RETURN);
            } else if (askQuit && e.type == SDL_CONTROLLERBUTTONDOWN && e.cbutton.button == SDL_CONTROLLER_BUTTON_B) e = keyEvent(SDLK_n);
            if (e.type == SDL_QUIT) running = false;
            if (endScreen) {                                              // level-end screen: a key continues
                if (e.type == SDL_KEYDOWN && endT > 1.f) { if (bonusLeft > 0) { combat.score += int(bonusLeft * float(combat.scorePercent)); bonusLeft = 0; } opt.carryScore = combat.score; opt.carryTicks = playTicks; opt.carryArms = toSaveArms(); opt.haveArms = true; exitCode = endToMenu ? RunMenu : RunNextLevel; running = false; }
                continue;
            }
            if (chatOpen) {                  // the F9 chat line: Enter sends, Esc cancels, the other keys type
                if (e.type == SDL_TEXTINPUT) { if (chatText.size() < 37) chatText += e.text.text; }
                else if (e.type == SDL_KEYDOWN) {
                    const SDL_Keycode ck = e.key.keysym.sym;
                    if (ck == SDLK_BACKSPACE && !chatText.empty()) { do chatText.pop_back(); while (!chatText.empty() && (uint8_t(chatText.back()) & 0xC0) == 0x80); }
                    else if (ck == SDLK_RETURN || ck == SDLK_KP_ENTER) { if (!chatText.empty()) netChat(chatText); chatOpen = false; SDL_StopTextInput(); }
                    else if (ck == SDLK_ESCAPE) { chatOpen = false; SDL_StopTextInput(); }
                }
                if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP || e.type == SDL_TEXTINPUT) continue;
            }
            if (netOnline && e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F9 && !e.key.repeat) { chatOpen = true; chatText.clear(); SDL_StartTextInput(); continue; }
            if (netPlay && e.type == SDL_KEYDOWN && (e.key.keysym.mod & KMOD_ALT) && e.key.keysym.sym >= SDLK_1 && e.key.keysym.sym <= SDLK_5) {
                if (!e.key.repeat) netVoice(int(e.key.keysym.sym - SDLK_1) + 1);   // Alt+1..5: voice messages
                continue;
            }
            if (e.type == SDL_KEYDOWN && briefing.active() && (e.key.keysym.sym == SDLK_ESCAPE || e.key.keysym.sym == SDLK_SPACE || e.key.keysym.sym == SDLK_RETURN)) { briefing.skip(); continue; }
            if (e.type == SDL_MOUSEBUTTONDOWN && briefing.active()) { briefing.skip(); continue; }
            if (e.type == SDL_KEYDOWN && askQuit) {                       // TERMINATE MISSION? (Y/N)
                if (e.key.keysym.sym == SDLK_y || e.key.keysym.sym == SDLK_z || e.key.keysym.sym == SDLK_i) { exitCode = RunMenu; running = false; }   // I: "igen" (Hungarian texts)
                else if (e.key.keysym.sym == SDLK_n || e.key.keysym.sym == SDLK_ESCAPE) askQuit = false;
                continue;
            }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) { if (opt.menu) askQuit = true; else running = false; }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F12) takeShot = true;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F11 && (e.key.keysym.mod & KMOD_SHIFT) && !e.key.repeat) startRec = true;   // port: short frame recorder
            if (e.type == SDL_KEYDOWN && !e.key.repeat && (e.key.keysym.sym == SDLK_F10 || (e.key.keysym.sym == SDLK_F11 && (e.key.keysym.mod & KMOD_CTRL)))) {   // port: FPS on/off
                opt.showFps = !opt.showFps; opt.settings.fps = opt.showFps; profile::saveSettings(opt.settings);
                osd::show(lang::trUtf8(opt.showFps ? "FPS on" : "FPS off"));
            }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym >= SDLK_1 && e.key.keysym.sym <= SDLK_3) combat.selectWeapon(int(e.key.keysym.sym - SDLK_1));
            if (pressed(CChangeWeapon, e)) { for (int q = 1; q <= 3; q++) { int nw = (combat.arms.sel + q) % 3; if (nw < 2 || combat.arms.weapon3) { combat.selectWeapon(nw); break; } } }
            if (e.type == SDL_MOUSEWHEEL && flying) { int d = e.wheel.y > 0 ? 2 : 1; for (int q = 0; q < 3; q++) { int nw = (combat.arms.sel + d * (q + 1)) % 3; if (nw < 2 || combat.arms.weapon3) { combat.selectWeapon(nw); break; } } }
            if (e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_F7 || e.key.keysym.sym == SDLK_F8) && playerInst) {   // viewing distance -/+
                opt.settings.viewDistance = std::clamp(opt.settings.viewDistance + (e.key.keysym.sym == SDLK_F8 ? 25 : -25), 50, 500); profile::saveSettings(opt.settings);
                std::string sc = currentScape; currentScape.clear(); if (!sc.empty()) applyScapeByName(sc);
                pickupMsg = {"VIEW DISTANCE " + std::to_string(opt.settings.viewDistance) + "%", 2.f, false};
            }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F6 && playerInst) {   // F6: viewing range (INGAME 72..74)
                viewRange = (viewRange + 1) % 3; opt.settings.viewRange = viewRange; profile::saveSettings(opt.settings);
                std::string sc = currentScape; currentScape.clear(); if (!sc.empty()) applyScapeByName(sc);
                pickupMsg = {ingameText.get(72 + viewRange), 2.f, false};
            }
            if (e.type == SDL_KEYDOWN && opt.cheats && (e.key.keysym.mod & KMOD_ALT) && (e.key.keysym.sym == SDLK_8 || e.key.keysym.sym == SDLK_9))
                forceVehicle = e.key.keysym.sym == SDLK_8 ? 1 : 2;
            if (pressed(CCockpit, e) && playerInst && cockpitModel >= 0 && !playerTank) cockpit = !cockpit;
            if (pressed(CLock1, e) && playerInst) lockReq1 = true;
            if (pressed(CLock2, e) && playerInst) lockReq2 = true;
            if (pressed(CHud, e) && playerInst && deathTimer <= 0) hudOn = !hudOn;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_F1 && playerInst) {
                flying = !flying;
                SDL_SetRelativeMouseMode(flying ? SDL_TRUE : SDL_FALSE);
                if (!flying) { eye = chaseEye; yaw = camYaw * 57.29578f + 90.f; pitch = -15; }
            }
            if (e.type == SDL_MOUSEMOTION) {
                if (flying) { mouseDX += float(e.motion.xrel); mouseDY += float(e.motion.yrel); }   // the guns are fixed (no free aiming), see the auto-aim below
                else if (e.motion.state & SDL_BUTTON_RMASK) {
                    yaw -= e.motion.xrel * 0.2f; pitch = std::clamp(pitch - e.motion.yrel * 0.2f, -89.f, 89.f);
                }
            }
        }
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = std::min(0.1f, float(now - last) / float(SDL_GetPerformanceFrequency())); last = now;
        if (askQuit) dt = 0;
        {   // Android: the drop-down menu (PlayMenu.java) holds the game and every change shows at once
            std::string sk; int sv;
            while (touch::nextSetting(sk, sv)) {
                std::printf("menu setting %s=%d\n", sk.c_str(), sv);
                bool* flag = sk == "ENERGYANIM" ? &opt.settings.energyAnim : sk == "ENH_WATER" ? &opt.settings.enhWater : sk == "ENH_SKY" ? &opt.settings.enhSky
                           : sk == "ENH_BARRIER" ? &opt.settings.enhBarrier : sk == "ENH_SEAMS" ? &opt.settings.enhSeams : sk == "ENH_HOSTAGES" ? &opt.settings.enhHostages : nullptr;
                if (flag) *flag = sv != 0;
                else if (sk == "FPS") opt.showFps = opt.settings.fps = sv != 0;
                else if (sk == "MUSICVOLUME" || sk == "SFXVOLUME") {
                    (sk == "MUSICVOLUME" ? opt.settings.musicVolume : opt.settings.sfxVolume) = std::clamp(sv, 0, 100);
                    audio.masterVolume = 0.8f * float(opt.settings.sfxVolume) / 100.f;
                    audio.musicVolume = 0.55f * float(opt.settings.musicVolume) / 100.f / std::max(0.01f, audio.masterVolume);
                } else if (sk == "VIEWDISTANCE") {
                    opt.settings.viewDistance = std::clamp(sv, 50, 500);
                    std::string sc = currentScape; currentScape.clear(); if (!sc.empty()) applyScapeByName(sc);
                }
                if (sk != "menu") profile::saveSettings(opt.settings);
            }
            if (touch::menuOpen()) dt = 0;
        }
        if (!speakQueued.empty()) { speak(speakQueued.c_str()); speakQueued.clear(); }
        if (!voiceQueue.empty() && !(briefVoice && audio.playing(briefVoice))) {     // next part of a briefing voice
            char path[64]; std::snprintf(path, sizeof path, "SPEAK_E\\LEVEL%02d\\%s", opt.level, voiceQueue.front().c_str());
            voiceQueue.erase(voiceQueue.begin());
            briefVoice = audio.play(audio.sound(path), 1.f, 0.f, false);
            if (std::getenv("XA_SNDDEBUG")) std::printf("briefing voice %s -> %d\n", path, briefVoice);
        }
        if (!briefing.active() && (briefVoice || !voiceQueue.empty())) { if (briefVoice) audio.stop(briefVoice); briefVoice = 0; voiceQueue.clear(); }
        {   // INCOMING MISSILE! (0x3e6c9 + speech 008)
            static bool wasIncoming = false;
            bool inc = flying && combat.incomingMissile();
            if (inc && !wasIncoming) speak("008.WAV");
            wasIncoming = inc;
        }
        if (bonusLeft > 0) {
            // 0x3da64: the remaining mission time counts down 60x fast, 100 points per second (x difficulty %)
            float dec = std::min(bonusLeft, 60.f * (endScreen ? std::max(dt, 0.f) + 0.f : dt));
            if (endScreen) { static Uint64 lastB = SDL_GetPerformanceCounter(); Uint64 nb = SDL_GetPerformanceCounter(); dec = std::min(bonusLeft, 60.f * std::min(0.1f, float(nb - lastB) / float(SDL_GetPerformanceFrequency()))); lastB = nb; }
            bonusLeft -= dec;
            combat.scoreFrac += dec * 100.f * float(combat.scorePercent) / 100.f;
            int whole = int(combat.scoreFrac); combat.score += whole; combat.scoreFrac -= float(whole);
            if (combat.score - bonusBeepScore > 50) { bonusBeepScore = combat.score; if (audio.ok()) audio.play(audio.sound("TEXTBEEP.WAV"), 1.f, 0.f, false); }   // 0x3dae0
        }
        if (endScreen) {
            endT += dt;
            // the world stays frozen, but explosions and wrecks run on (original footage: the boss wreck falls and blows up under
            // "MISSION SUCCESSFUL")
            if (dt > 0) combat.update(dt);
            dt = 0;
            if (!opt.shot.empty() && endT > 3.f) { opt.carryScore = combat.score; opt.carryTicks = playTicks; opt.carryArms = toSaveArms(); opt.haveArms = true; exitCode = endToMenu ? RunMenu : RunNextLevel; running = false; }
        }
        if (levelDone > 0) { levelDone -= dt; if (levelDone <= 0) { exitCode = RunNextLevel; running = false; } }
        const Uint8* k = SDL_GetKeyboardState(nullptr);
        const float d2r = 3.14159265f / 180.f;

        if (playerInst && audio.ok()) {
            bool b = briefing.active();
            if (b && !wasBriefing) playMusic("MISSION", true);
            if (!b && (wasBriefing || currentMusic.empty()) && !mission.music.empty() && deathTimer <= 0) playMusic(mission.music, true);
            wasBriefing = b;
        }
        if ((std::getenv("XA_SKIPBRIEF") || opt.benchmark) && briefing.active()) briefing.skip();   // testing: skip the briefing like the Space key
        if (briefing.heliArrived) {                 // HELIMOTION finished (or skipped): continue from its end point
            briefing.heliArrived = false;
            heli.pos = briefing.heliPos; heli.yaw = briefing.heliYaw; heli.vel = {}; heli.landed = false;
            missionStartPos = heli.pos; missionStartYaw = heli.yaw;
            // a skipped briefing still flew its helicopter path: the scape gates on it fire in order (L1 MISS_56: the cave
            // landscape switches on at the gates; skipping left the level undrawn, white void)
            if (!std::getenv("XA_NOSKIPGATES"))   // testing: the old behaviour
                for (size_t k = 0; k + 1 < briefing.skippedPath.size(); k++) checkGates(briefing.skippedPath[k], briefing.skippedPath[k + 1]);
            briefing.skippedPath.clear();
            lastGatePos = {1e9f, 0, 0};             // a placement is not a flight: it must not fire the switch gates it jumps over
        }
        combat.hostagesRun = opt.settings.energyAnim && opt.settings.enhHostages;   // OpenAssault extra: hostages run to the landed helicopter
        if (settlePending && playerInst) {          // a barrier whose trigger TYP is already destroyed (shot in the previous mission,
            settlePending = false;                  // or a save) is gone from the start, not flickering out after the briefing
            if (shieldDown.size() != world.objects().size()) shieldDown.assign(world.objects().size(), 0);
            if (eventStage.size() != world.objects().size()) eventStage.assign(world.objects().size(), 0);
            for (size_t i = 0; i < world.objects().size(); i++) {
                const ObjectType* st = types.get(world.objects()[i].objClass);
                if (std::getenv("XA_SETTLEDBG") && st && !st->whenDestroyed.empty()) std::printf("settle? %zu %s sd %d n %zu gone %d\n", i, st->name.c_str(), int(shieldDown[i]), st->whenDestroyed.size(), int(typeGone(st->whenDestroyed[0].trigger)));
                if (!st || st->whenDestroyed.size() != 1 || shieldDown[i] > 1 || isTemplateSet(world.objects()[i].set)) continue;
                const std::string set = upperS(world.objects()[i].set);
                if (enemySets.count(set) && !activeSets.count(set)) continue;
                const auto& ev = st->whenDestroyed[0];
                if (ev.kind != 0 && ev.kind != 3) continue;
                if (shieldDown[i] == 1) {           // dropped in an earlier run although its trigger TYP is still alive (old saves): back up
                    if (typeGone(ev.trigger)) continue;
                    shieldDown[i] = 0; eventStage[i] = 0;
                    coll.setOwnerEnabled(int(i), true); combat.setActive(int(i), true); enemies.setActive(int(i), true);
                    if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = false;
                    if (std::getenv("XA_DEBUG")) std::printf("settle: %zu (%s) restored (%s still alive)\n", i, st->name.c_str(), ev.trigger.c_str());
                    continue;
                }
                if (!typeGone(ev.trigger)) continue;
                shieldDown[i] = 1; eventStage[i] = 1;
                coll.setOwnerEnabled(int(i), false); combat.setActive(int(i), false); enemies.setActive(int(i), false);
                if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = true;
                if (std::getenv("XA_DEBUG")) std::printf("settle: %zu (%s) already gone (%s destroyed)\n", i, st->name.c_str(), ev.trigger.c_str());
            }
        }
        if (playerInst) { checkGates(lastGatePos, heli.pos); lastGatePos = heli.pos; }
        bool fastForward = false;
        if (distortVoice && briefing.distort <= 0) { audio.stop(distortVoice); distortVoice = 0; }   // 0x914d4
        if (briefing.active() && playerInst) {
            if (opt.briefShot > 0.05f) { dt = 1.f / 30.f; fastForward = true; }   // testing: skip rendering until the shot
            briefing.zoomOutTicks = cockpit ? 45.f : 80.f; briefing.update(dt);
            if (briefing.distort > 0 && std::getenv("XA_DISTSHOT") && opt.briefShot > 0.05f) opt.briefShot = 0.04f;   // testing
            if (briefing.distort > 0 && !distortVoice && audio.ok()) distortVoice = audio.play(audio.sound("DISTORT.WAV"), 0.8f, 0.f, true);
            if (briefing.heliMoving) {
                Vec3 prev = heli.pos;
                heli.pos = briefing.heliPos; heli.yaw = briefing.heliYaw; heli.tiltPitch = briefing.heliPitch; heli.tiltRoll = briefing.heliRoll;
                heli.vel = dt > 0 ? (heli.pos - prev) * (1.f / dt) : Vec3{}; heli.rotorSpeed = 1; heli.landed = false;
                heli.rotorTicks += dt * 25.f * 1.6f;          // rotor turns during the flight
                camYaw = heli.yaw;                            // chase camera follows the flight
                Vec3 back{std::sin(camYaw), -std::cos(camYaw), 0};
                Vec3 want = heli.pos + back * 42.f + Vec3{0, 0, 13.f};
                Vec3 hit; int owner;
                if (coll.raycast(heli.pos + Vec3{0, 0, 3}, want, hit, owner)) want = hit + normalize(heli.pos - hit) * 2.f;
                chaseEye = chaseEye + (want - chaseEye) * (1.f - std::exp(-dt * 12.f));
                // 0x67fbd cutscene camera: at the start a fixed point, the farthest of target + k*(10000, 15000, 0)
                // (k = 0..9) whose next step is still free (0x57570: ground, buildings, units); for 250 ticks it
                // stays there and watches the helicopter, then it closes in on the chase camera by
                // ((t - 250) / 4 + 4) / 128 per tick, from 400 ticks on it is the chase camera
                if (cutTick < 0) {
                    cutTick = 0;
                    cutCam = chaseEye;
                    const Vec3 d = Vec3{10000.f, 15000.f, 0.f} * r.unitScale;
                    for (int k = 0; k < 10; k++) {
                        Vec3 c = heli.pos + d * float(k), hit; int owner;
                        if (coll.raycast(c, c + d, hit, owner)) break;
                        cutCam = c;
                    }
                }
                for (float t = cutTick + dt * 60.f; cutTick < t; cutTick += 1.f) {
                    if (cutTick >= 400.f) cutCam = chaseEye;
                    else if (cutTick >= 250.f) cutCam = cutCam + (chaseEye - cutCam) * std::min(1.f, (std::floor((cutTick - 250.f) / 4.f) + 4.f) / 128.f);
                }
            } else if (!playerTank) {
                // standing briefing: the objects keep running, so the rotor turns (ROTATE_PART) and the
                // helicopter hovers (0x6458e)
                heli.rotorTicks += dt * 25.f * heli.rotorSpeed * 1.6f;
                for (bobAcc += dt; bobAcc >= step; bobAcc -= step) hoverBob(false);
            }
            accumulator = 0;
            combat.update(dt);
            simTime += dt;
            playerInst->pos = heli.pos; playerInst->rot = heli.rotation(); playerInst->rotorTicks = heli.rotorTicks;
            if (opt.briefShot > 0) { opt.briefShot -= dt; if (opt.briefShot <= 0) { takeShot = true; quitAfterShot = true; } }
        } else if (flying || scripted > 0) {
            if (opt.briefShot > 0 && scripted <= 0) { if (std::getenv("XA_DEBUG")) std::printf("ff %.2f dt %.4f\n", opt.briefShot, dt); if (opt.briefShot > 0.05f) { fastForward = true; dt = 1.f / 30.f; } opt.briefShot -= dt; if (opt.briefShot <= 0) { takeShot = true; quitAfterShot = true; } }   // testing: --brief past the briefing
            HeliInput in;
            if (scripted > 0) {
                in.forward = opt.flyInput[0]; in.strafe = opt.flyInput[1]; in.lift = opt.flyInput[2];
                in.yawRate = opt.flyInput[3];
                if (netPlay && std::getenv("XA_NETAUTO")) {   // testing: the player flies like a bot
                    static Bot autoBot; autoBot.slot = me; autoBot.skill = opt.netSkill;
                    BotOrders o = autoBot.think(heli, netGame, coll, step, netGame.rng);
                    in = o.in;
                    if (deathTimer <= 0) {
                        const Vec3 muzzle = heli.pos + heli.rotation().transformPoint({0, 8.5f, -1.6f});
                        if (o.gun) combat.fireAsParticipant(me, muzzle, o.aim, heli.vel, false);
                        if (o.rocket) combat.fireAsParticipant(me, muzzle, o.aim, heli.vel, true, autoBot.target());
                    }
                }
                dt = step; scripted -= step;
                Vec3 tgt;
                if (const char* tp = std::getenv("XA_TP")) {                 // testing: teleport once (GL units)
                    static float tpDelay = 0; static bool tpDone = false; tpDelay += step;
                    if (!tpDone && tpDelay > 1.f) { tpDone = true; std::sscanf(tp, "%f,%f,%f", &heli.pos.x, &heli.pos.y, &heli.pos.z); heli.vel = {}; }
                }
                static const bool pickTest = std::getenv("XA_PICKTEST") != nullptr;   // testing: fly to the nearest extra
                if (pickTest && combat.nearestPickup(heli.pos, tgt) && dot(tgt - heli.pos, tgt - heli.pos) < std::pow(std::max(300.f, float(std::atof(std::getenv("XA_PICKTEST")))), 2.f)) {
                    Vec3 d = tgt - heli.pos;
                    heli.yaw = std::atan2(-d.x, d.y);
                    in.lift = std::clamp((d.z + 2.f) * 0.3f, -1.f, 1.f);
                    in.forward = std::clamp(std::sqrt(d.x * d.x + d.y * d.y) * 0.05f, 0.f, 0.6f);
                    static Vec3 lastTgt{1e9f, 0, 0};
                    if (std::fabs(lastTgt.x - tgt.x) > 0.1f) { lastTgt = tgt; heli.pos = tgt + Vec3{12, 0, 6}; heli.vel = {0, 0, 0}; }
                    combat.arms.immortal = 10000;  // test: start near the extra, then fly normally
                    static float pt = 0; pt += step; if (pt > 1) { pt = 0; std::printf("pick: heli %.0f,%.0f,%.0f -> %.0f,%.0f,%.0f shield %.0f\n", heli.pos.x, heli.pos.y, heli.pos.z, tgt.x, tgt.y, tgt.z, combat.arms.shield); }
                } else if (std::getenv("XA_HUNTWI") && r.instanceForWorldObject(std::atoi(std::getenv("XA_HUNTWI")))) {   // testing: watch one unit
                    tgt = r.instanceForWorldObject(std::atoi(std::getenv("XA_HUNTWI")))->pos;
                    static bool placed = false;
                    if (!placed) { placed = true; Vec3 off{0, -45, 15}; if (const char* o = std::getenv("XA_HUNTOFF")) std::sscanf(o, "%f,%f,%f", &off.x, &off.y, &off.z); heli.pos = tgt + off; heli.vel = {}; }
                    Vec3 d = tgt - heli.pos; heli.yaw = std::atan2(-d.x, d.y);
                    in.forward = 0; in.lift = 0;
                } else if (std::getenv("XA_HUNT") && enemies.nearest(heli.pos, tgt)) {   // testing: hop next to the nearest enemy and shoot
                    static float hop = 0; hop -= step;
                    if (hop <= 0) { hop = 2.f; heli.pos = tgt + Vec3{0, -35, 18}; heli.vel = {}; std::printf("hunt: enemy at %.0f %.0f %.0f\n", tgt.x, tgt.y, tgt.z);
                        std::vector<std::pair<Vec3, Vec3>> cs; std::vector<int> ids; enemies.contacts(cs, &ids);
                        for (size_t q = 0; q < cs.size(); q++) { Vec3 dd = cs[q].first - tgt; if (dot(dd, dd) < 1.f) { const auto* tq = types.get(world.objects()[size_t(ids[q])].objClass); const auto* tg = combat.target(ids[q]);
                            std::printf("  wi %d %s set %s target %d hp %.0f\n", ids[q], tq ? tq->name.c_str() : "?", world.objects()[size_t(ids[q])].set.c_str(), tg ? int(tg->isTarget) : -1, tg ? tg->hp : 0.f); } } }
                    Vec3 d = tgt - heli.pos;
                    heli.yaw = std::atan2(-d.x, d.y);
                    aimPitch = std::clamp(std::atan2(d.z, std::sqrt(d.x * d.x + d.y * d.y)), -0.6f, 0.25f);
                    in.forward = 0; in.lift = 0;
                } else if (opt.autoAim && enemies.nearest(heli.pos, tgt)) {
                    Vec3 d = tgt - heli.pos;
                    heli.yaw = std::atan2(-d.x, d.y);
                    aimPitch = std::clamp(std::atan2(d.z, std::sqrt(d.x * d.x + d.y * d.y)), -0.6f, 0.25f);
                }
                if (scripted <= 0 && !opt.shot.empty()) flying = true;
            } else {
                in.forward = float(held(CForward)) - float(held(CBackward));
                in.strafe = float(held(CDriftRight)) - float(held(CDriftLeft));
                in.lift = float(held(CUp)) - float(held(CDown));
                in.yawRate = (float(held(CTurnLeft)) - float(held(CTurnRight))) * 1.6f;   // = full rotation input (12)
                {   // external view: look around while Alt / pad A is held (flying keys and the mouse turn pause meanwhile)
                    const bool outsideView = !(cockpit && !playerTank);
                    lookHeld = outsideView && (k[SDL_SCANCODE_LALT] || pad::held(SDL_CONTROLLER_BUTTON_A));
                    static bool f3Prev = false, snapPrev[4] = {false, false, false, false};
                    const bool f3 = k[SDL_SCANCODE_F3];
                    if (outsideView && f3 && !f3Prev) fixedTarget = std::fmod(fixedTarget + 1.5707963f, 6.2831853f);    // behind, right, front, left
                    f3Prev = f3;
                    const bool snap[4] = {k[SDL_SCANCODE_UP] || pad::held(SDL_CONTROLLER_BUTTON_DPAD_UP),
                                          k[SDL_SCANCODE_RIGHT] || pad::held(SDL_CONTROLLER_BUTTON_DPAD_RIGHT),
                                          k[SDL_SCANCODE_DOWN] || pad::held(SDL_CONTROLLER_BUTTON_DPAD_DOWN),
                                          k[SDL_SCANCODE_LEFT] || pad::held(SDL_CONTROLLER_BUTTON_DPAD_LEFT)};
                    for (int q = 0; q < 4; q++) { if (lookHeld && snap[q] && !snapPrev[q]) fixedTarget = float(q) * 1.5707963f; snapPrev[q] = snap[q]; }
                    if (lookHeld) {
                        orbYaw -= mouseDX * 0.004f; orbPitch = std::clamp(orbPitch + mouseDY * 0.004f, -0.2f, 1.2f);
                        orbYaw += pad::axis(SDL_CONTROLLER_AXIS_RIGHTX) * dt * 2.5f;
                        orbPitch = std::clamp(orbPitch - pad::axis(SDL_CONTROLLER_AXIS_RIGHTY) * dt * 1.5f, -0.2f, 1.2f);
                        in.forward = in.strafe = in.lift = in.yawRate = 0;
                    } else mouseYawLeft += -mouseDX * 0.0024f;                   // mouse turns directly (spread over the ticks)
                }
                in.boost = k[SDL_SCANCODE_LSHIFT] || pad::held(SDL_CONTROLLER_BUTTON_LEFTSTICK);
                // controller sticks: left = forward / back and turn, right = drift and height (tank: gun elevation)
                auto stick = [&](int fn) {      // Options > Controls: stick per function (default left Y / X, right Y / X)
                    int b = opt.settings.stick[fn];
                    if (lookHeld && b >= 0 && (b / 2 == SDL_CONTROLLER_AXIS_RIGHTX || b / 2 == SDL_CONTROLLER_AXIS_RIGHTY)) return 0.f;   // the right stick looks around
                    return b < 0 ? 0.f : kStickNatural[fn] * ((b & 1) ? -1.f : 1.f) * pad::axis(SDL_GameControllerAxis(b / 2));
                };
                in.forward = std::clamp(in.forward + stick(SForward) + touch::axis(SForward), -1.f, 1.f);
                in.yawRate = std::clamp(in.yawRate + (stick(STurn) + touch::axis(STurn)) * 1.6f, -1.6f, 1.6f);
                in.strafe = std::clamp(in.strafe + stick(SDrift) + touch::axis(SDrift), -1.f, 1.f);
                in.lift = std::clamp(in.lift + stick(SHeight) + touch::axis(SHeight), -1.f, 1.f);
                if (opt.benchmark) { in.forward = 0.55f; in.strafe = 0; { const float g = coll.groundBelow(heli.pos + Vec3{0, 0, 1}); in.lift = g > -1e8f && heli.pos.z - g < 45.f ? 0.4f : 0.f; } in.yawRate = 0.22f; }   // a wide climbing circle over the level
                if (std::getenv("XA_PADDEBUG")) std::printf("pad in f %.2f y %.2f s %.2f l %.2f pos %.1f %.1f %.1f\n", in.forward, in.yawRate, in.strafe, in.lift, heli.pos.x, heli.pos.y, heli.pos.z);
            }
            bool gun = scripted > 0 ? (opt.fire & 1) : held(CFire);
            bool rocket = scripted > 0 ? (opt.fire & 2) : held(CRocket);
            bool bomb = scripted <= 0 && held(CSmartBomb);
            bool thud = scripted <= 0 && held(CThunderbolt);
            {   // [SCALESPEED] (0x33939 ...): movement rates of the mission's vehicle in percent
                const int* sc = speedScale[playerTank ? 2 : 1];
                for (int q = 0; q < 4; q++) heli.scale[q] = float(sc[q]) / 100.f;
            }
            accumulator += dt;
            while (accumulator >= step) {
                in.mouseYaw = mouseYawLeft; mouseYawLeft = 0;
                if (playerTank && scripted <= 0 && !opt.autoAim) {
                    // 0x33f89: the tank's HEIGHT axis raises / lowers the gun: speed +-2.5 per tick and step (released:
                    // back by 60/tick, at most 400), angle -= speed/64, kept in -400..90 (4096 units per turn)
                    static float elevV = 0, elev = 0;
                    float H = std::clamp(in.lift * 12.f, -12.f, 12.f);
                    if (H == 0) elevV = elevV > 0 ? std::max(0.f, elevV - 60.f) : std::min(0.f, elevV + 60.f);
                    float a = elevV + H * 20.f / 8.f;
                    if (H < 0 && elevV > 0) elevV = 0; else if (H > 0 && elevV < 0) elevV = 0; else elevV = a;
                    elevV = std::clamp(elevV, -400.f, 400.f);
                    elev = std::clamp(elev - elevV * float(speedScale[2][3]) / 100.f / 64.f, -400.f, 90.f);
                    aimPitch = -elev * 6.2831853f / 4096.f;
                }
                if (deathTimer <= 0) heli.update(in, step, &coll);
                if (deathTimer <= 0 && !playerTank)
                    hoverBob(in.forward != 0 || in.strafe != 0 || in.yawRate != 0 || in.mouseYaw != 0);
                {   // 0x37ec5: the helicopter touching a HELI_BASE becomes the tank at the nearest TANK_BASE,
                    // the tank touching a TANK_BASE the helicopter at the nearest HELI_BASE (once per contact;
                    // only if the level has the other vehicle)
                    static bool baseTouch = false;
                    bool touch = false;
                    const auto& mine = playerTank ? tankBases : heliBases;
                    const auto& other = playerTank ? heliBases : tankBases;
                    const int otherTemplate = playerTank ? heliTemplate : tankTemplate;
                    if (deathTimer <= 0 && !briefing.active() && otherTemplate >= 0 && !other.empty()) {   // touching a base of the own kind
                        for (int b : mine) {
                            const WorldObject& o = world.objects()[size_t(b)];
                            Vec3 bp{o.pos[0] * r.unitScale, o.pos[1] * r.unitScale, o.pos[2] * r.unitScale};
                            float br = std::max(4.f, float(o.radius) * r.unitScale);
                            Vec3 d = heli.pos - bp;
                            if (d.x * d.x + d.y * d.y < (br + heli.radius) * (br + heli.radius) && std::fabs(d.z) < br + heli.clearance + 2.f) touch = true;
                        }
                    }
                    bool forced = forceVehicle != 0 && (forceVehicle == 2) != playerTank && otherTemplate >= 0;   // Alt+8 / Alt+9 (0x30d10)
                    forceVehicle = 0;
                    if ((touch && !baseTouch && !other.empty()) || forced) {
                        int best = -1; float bestD = 1e30f;
                        for (int b : other) {
                            const WorldObject& o = world.objects()[size_t(b)];
                            Vec3 d = heli.pos - Vec3{o.pos[0] * r.unitScale, o.pos[1] * r.unitScale, o.pos[2] * r.unitScale};
                            if (dot(d, d) < bestD) { bestD = dot(d, d); best = b; }
                        }
                        const WorldObject& to = world.objects()[size_t(otherTemplate)];
                        playerTank = !playerTank;
                        Heli nh; configureVehicle(nh);
                        if (forced || best < 0) { nh.pos = heli.pos; nh.yaw = heli.yaw; }
                        else {
                            const WorldObject& bo = world.objects()[size_t(best)];
                            nh.pos = {bo.pos[0] * r.unitScale, bo.pos[1] * r.unitScale, bo.pos[2] * r.unitScale};
                            nh.yaw = -to.angle[4] * 6.2831853f / 4096.f;  // the template's placement angle (clockwise)
                        }
                        float g = coll.groundBelow(nh.pos + Vec3{0, 0, 5});
                        if (g > -1e8f) nh.pos.z = g + nh.clearance;
                        nh.rotorSpeed = playerTank ? 1.f : 0.35f;
                        heli = nh;
                        if (playerInst) {
                            if (Renderer::Instance* ti = r.instanceForWorldObject(otherTemplate)) { playerInst->model = ti->model; playerInst->objClass = ti->objClass; }
                            else { playerInst->model = int(to.proto); playerInst->objClass = int(to.objClass); }
                        }
                        if (playerTank) cockpit = false;
                        if (audio.ok()) {
                            if (playerTank && rotorVoice) { audio.stop(rotorVoice); rotorVoice = 0; }
                            if (!playerTank && !rotorVoice) rotorVoice = audio.play(audio.sound("ROTOR04.WAV"), 0.f, 0.f, true);
                        }
                        std::printf("Vehicle change: now %s (%s)\n", playerTank ? "tank" : "helicopter", forced ? "cheat" : "base");
                    }
                    baseTouch = touch;
                }
                {   // touching energy barriers, crushing walls and blocks hurts: ENEMY.DEF cause_damage, once per 30 ticks
                    static float touchCool = 0; touchCool -= step;
                    int owner = coll.takeContact();
                    if (owner >= 0 && size_t(owner) < world.objects().size() && touchCool <= 0 && deathTimer <= 0) {
                        if (const ObjectType* tq = types.get(world.objects()[size_t(owner)].objClass)) {
                            std::string b = upperS(tq->behavior.substr(0, tq->behavior.find('.')));
                            if (b == "STATIC_SHIELD" || b == "SHIELD_ENEMY" || b == "MOVINGWALL" || b == "BLOCK_ENEMY") {
                                int dmg = defs.get(tq->behavior, "cause_damage", 0);
                                const Combat::Target* tg = combat.target(owner);
                                // original: the full cause_damage per frame while touching (0x56e28); the port uses 30 hits/s
                                if (dmg > 0 && (!tg || tg->alive)) { combat.damagePlayer(float(dmg)); touchCool = 1.f / 30.f; }
                            }
                        }
                    }
                }
                {   // magma drive (0x3378d): an extra forward push ramps up by 90/tick to the drive speed
                    // (heli 3780, tank 1800 raw units/tick, or the pad's MAGMA_SPEED_AND_TIME) and falls by 180/tick
                    static float magmaPush = 0;
                    float target = combat.arms.magmaOn ? (combat.arms.magmaSpeed > 0 ? combat.arms.magmaSpeed : (playerTank ? 1800.f : 3780.f)) : 0.f;
                    // tank (0x33de1): +16 / -48 per tick
                    float rate = (combat.arms.magmaOn ? (playerTank ? 16.f : 90.f) : (playerTank ? 48.f : 180.f)) * step * 60.f;
                    magmaPush += std::clamp(target - magmaPush, -rate, rate);
                    if (magmaPush > 0 && deathTimer <= 0) {
                        Vec3 fwd{-std::sin(heli.yaw), std::cos(heli.yaw), 0};
                        Vec3 body = heli.pos + fwd * (magmaPush * r.unitScale);   // moved along the heading every tick
                        Vec3 v0 = fwd * (magmaPush * r.unitScale * 60.f);
                        coll.resolveSphere(body, heli.radius, &v0, nullptr);
                        heli.pos = body;
                        static float flameT = 0; flameT -= step;
                        if (combat.arms.magmaOn && flameT <= 0) { flameT = 0.04f; combat.firePuff(heli.pos - fwd * (playerTank ? 5.f : 7.f) + Vec3{0, 0, 1.f}, 2.2f); }   // AFTERBURNER (MAGMASTRAHL)
                    }
                }
                if (heli.pos.z > ceilingZ && (opt.netMap.empty() || opt.settings.netCeiling)) { heli.pos.z = ceilingZ; heli.vel.z = std::min(heli.vel.z, 0.f); }   // MAXHEIGHT of the area (network maps: switchable)
                Mat4 hr = Mat4::rotZ(heli.yaw);
                Vec3 aim = normalize(hr.transformPoint({0, std::cos(aimPitch), std::sin(aimPitch)}));
                // RE 0x693c6: the guns fire straight ahead; with a locked target within +-150/4096 turn
                // (13 deg) of the nose the shot is aimed at the target (vertical and horizontal).
                const Renderer::Instance* lockInst = lockedTarget >= 0 ? r.instanceForWorldObject(lockedTarget) : nullptr;
                if (partLocked(lockedTarget) && otherInst[-100 - lockedTarget] >= 0) lockInst = &r.instances()[size_t(otherInst[-100 - lockedTarget])];
                if (lockInst) {
                    if (const Renderer::Instance* ti = lockInst) {
                        Vec3 muzzle = heli.pos + heli.rotation().transformPoint(playerTank ? Vec3{0, 5.f, 1.2f} : Vec3{0, 8.5f, -1.6f});
                        Vec3 d = ti->pos + Vec3{0, 0, 1.f} - muzzle;
                        float ty = std::atan2(-d.x, d.y), dyaw = ty - heli.yaw;
                        while (dyaw > 3.14159265f) dyaw -= 6.2831853f;
                        while (dyaw < -3.14159265f) dyaw += 6.2831853f;
                        if (std::fabs(dyaw) < 150.f / 4096.f * 6.2831853f && dot(d, d) > 1.f) aim = normalize(d);
                    }
                }
                // The crosshair is projected from the vehicle's centre (heli.pos + aim * 180) while the guns sit 1.6 below it:
                // parallel shots ran visibly under the crosshair. They converge on the crosshair point instead (not for a
                // locked target, which already has its own direction).
                if (lockedTarget == -1) {
                    const Vec3 gunPos = heli.pos + heli.rotation().transformPoint(playerTank ? Vec3{0, 5.f, 1.2f} : Vec3{0, 8.5f, -1.6f});
                    Vec3 toCross = heli.pos + aim * 180.f - gunPos;
                    if (dot(toCross, toCross) > 1.f) aim = normalize(toCross);
                }
                if (gun && heli.rotorSpeed > 0.5f && combat.fireWeapon(heli.pos + heli.rotation().transformPoint(playerTank ? Vec3{0, 5.f, 1.2f} : Vec3{0, 8.5f, -1.6f}), hr.transformPoint({1, 0, 0}), aim, heli.vel))
                    pad::rumble(playerTank ? 0.3f : 0.12f, playerTank ? 120 : 60);          // controller: gun recoil
                if ((rocket || bomb || thud) && heli.rotorSpeed > 0.5f) {
                    Vec3 o = heli.pos + heli.rotation().transformPoint(rocketPylons[pylon % rocketPylons.size()]);
                    if (bomb && combat.arms.smartbombs > 0 && combat.rocketCooldown <= 0 && visibleTargets.empty()) {
                        pickupMsg = {ingameText.get(27), 1.f, false};                // NO TARGET AVAILABLE
                        combat.rocketCooldown = 0.6f;
                    }
                    bool fired = bomb ? combat.fireSmartbomb(o, heli.vel, visibleTargets)
                               : thud ? combat.fireThunderbolt(o, aim, heli.vel, lockedTarget)
                                      : combat.fireRocket(o, aim, heli.vel, lockedTarget);
                    if (fired) { pylon++; pad::rumble(bomb || thud ? 0.8f : 0.4f, bomb || thud ? 400 : 150); }
                }
                if (netPlay && !endScreen) netStep(step);
                else if (netOnline) netReceive();   // results screen: stay in touch (the host's final table may still come)
                combat.setPlayer(heli.pos, 4.f, deathTimer <= 0);
                combat.playerLanded = heli.landed || (heli.pos.z - coll.groundBelow(heli.pos + Vec3{0, 0, 1}) < heli.clearance + 1.5f && dot(heli.vel, heli.vel) < 4.f);
                enemies.update(step, heli.pos, deathTimer <= 0);
                combat.update(step);
                if (opt.settings.cheatMenu && opt.settings.infAmmo) {              // launcher cheat: every weapon full, the third gun unlocked
                    auto& a = combat.arms;
                    for (int w = 0; w < 3; w++) a.ammo[w] = 6000;
                    a.weapon3 = true; a.rockets = 6; a.smartbombs = std::max(a.smartbombs, 9); a.thunderbolts = std::max(a.thunderbolts, 9);
                }
                if (opt.crashShot >= 0 && enemies.anyCrashing()) { opt.crashShot -= step; if (opt.crashShot < 0) { scripted = 0; quitAfterShot = true; crashShotNow = true; } }
                if (deathTimer <= 0) {
                    const float dmg = combat.takePlayerDamage();
                    if (!(opt.settings.cheatMenu && opt.settings.infHealth)) combat.arms.shield -= dmg;              // launcher cheat: infinite health
                    else combat.arms.shield = Combat::kMaxShield;
                    if (dmg > 0) pad::rumble(0.25f + std::min(0.75f, dmg / 800.f), 160);     // controller: hit
                    if (combat.arms.shield <= 0) {
                        pad::rumble(1.f, 700);
                        combat.arms.shield = 0;
                        // out of control: the helicopter falls, spinning, until it hits something
                        deathTimer = 30.f; crashing = true; crashSpin = 3.f;
                        heli.vel.z = std::max(heli.vel.z, 3.f);
                        combat.explodeAt(heli.pos, 6.f, false);
                        std::printf("Helicopter destroyed\n");
                        if (netPlay) netGame.shotDown(me, -1);   // the kill goes to the last attacker (0x56e25 -> 0x4c)
                        playMusic("DEAD", false);
                    }
                } else {
                    combat.takePlayerDamage();
                    if (crashing) {
                        heli.vel.z -= 30.f * step;
                        heli.yaw += crashSpin * step;
                        heli.tiltRoll = std::min(heli.tiltRoll + step * 0.7f, 0.9f);
                        heli.rotorSpeed = std::max(0.f, heli.rotorSpeed - step * 0.3f);
                        heli.rotorTicks += step * 25.f * heli.rotorSpeed * 1.6f;
                        Vec3 next = heli.pos + heli.vel * step, hit; int owner;
                        float g = coll.groundBelow(heli.pos + Vec3{0, 0, 1});
                        crashSmoke -= step;
                        if (crashSmoke <= 0) { combat.smokePuff(heli.pos, 4.f); combat.firePuff(heli.pos, 2.5f); crashSmoke = 0.05f; }
                        if (coll.raycast(heli.pos, next, hit, owner) || (g > -1e8f && next.z - heli.clearance <= g)) {
                            crashing = false; deathTimer = 3.f;
                            combat.explodeAt(heli.pos, 25.f, true);
                            playerInst->hidden = true;
                        } else heli.pos = next;
                    }
                    deathTimer -= step;
                    if (deathTimer <= 0 && netPlay) {   // network game: a random own start point, full shield, start weapons (0x40f6d)
                        NetPlace pl;
                        Heli fresh; configureVehicle(fresh);
                        fresh.pos = heli.pos; fresh.yaw = heli.yaw;
                        if (netGame.pickStart(me, pl)) { fresh.pos = pl.pos; fresh.pos.z += fresh.clearance + 6.f; fresh.yaw = pl.yaw; }
                        fresh.rotorSpeed = 1.f; fresh.landed = false;
                        heli = fresh;
                        combat.resetArms(2);
                        combat.arms.shield = Combat::kMaxShield; crashing = false;
                        playerInst->hidden = false;
                        netGame.respawned(me); myLife++;
                    } else if (deathTimer <= 0) {           // respawn on the pad and restart the mission
                        respawnHeli();
                        combat.arms.shield = Combat::kMaxShield; combat.arms.rockets = std::max(combat.arms.rockets, 2); crashing = false;
                        playerInst->hidden = false;
                        applyMission(mission.file, true);
                    }
                }
                missionClock += step;
                const bool inArea = insideBorder(heli.pos);
                if (inArea) wasInside = true;
                if (deathTimer <= 0 && !inArea && wasInside) {           // (a mission may start outside its area)
                    if (outsideTicks <= 180.f && outsideTicks + step * 60.f > 180.f) speakQueued = "066.WAV";
                    outsideTicks += step * 60.f;
                    if (outsideTicks >= 780.f) {
                        outsideTicks = 0;
                        std::printf("Mission %s failed: left the mission area\n", mission.file.c_str());
                        banner = {ingameText.get(10), 3.f, true};
                        applyMission(mission.file, true);
                        respawnHeli();
                    }
                } else outsideTicks = 0;
                if (missionTimer > 0) missionTimer = std::max(0.f, missionTimer - step);
                playTicks += step * 60.f;
                goalTimer -= step;
                if (goalTimer <= 0 && !enemies.anyCrashing()) {
                    goalTimer = 0.25f;
                    const auto& triggerGone = typeGone;
                    // *_WHEN_DESTROYED events (0x582f4): energy barriers go down, gates explode, objects appear
                    // once every object of the trigger TYP is destroyed. shieldDown[i]: 1 = done, 2 = timer running
                    if (shieldDown.size() != world.objects().size()) shieldDown.assign(world.objects().size(), 0);
                    for (size_t i = 0; i < world.objects().size(); i++) {
                        if (shieldDown[i] == 1) continue;
                        const ObjectType* st = types.get(world.objects()[i].objClass);
                        if (!st || st->whenDestroyed.empty() || isTemplateSet(world.objects()[i].set)) continue;
                        std::string set = upperS(world.objects()[i].set);
                        if (enemySets.count(set) && !activeSets.count(set)) continue;
                        // a TYP may list several events, run one after the other (L2 t-dummytuer-02-1, the grate of the
                        // hostage cave: APPEAR_WHEN_DESTROYED GEISELEGG, then TIME_EXPLODE_WHEN_DESTROYED GEISELEGG 3600: it
                        // closes when the hostages are rescued and bursts 60 s later). Only the first one used to run, so
                        // the grate stayed for good.
                        if (eventStage.size() != world.objects().size()) eventStage.assign(world.objects().size(), 0);
                        if (eventStage[i] >= st->whenDestroyed.size()) { shieldDown[i] = 1; continue; }
                        const auto& ev = st->whenDestroyed[eventStage[i]];
                        auto nextEvent = [&]() { if (++eventStage[i] < st->whenDestroyed.size()) shieldDown[i] = 0; };
                        if (shieldDown[i] == 0) {
                            if (!triggerGone(ev.trigger)) continue;
                            if (std::getenv("XA_DEBUG")) std::printf("event %d on %zu (%s): %s destroyed\n", ev.kind, i, st->name.c_str(), ev.trigger.c_str());
                            if (ev.kind == 2 || ev.kind == 3) { shieldDown[i] = 2; eventTimer[int(i)] = float(ev.ticks); continue; }
                        } else {                                                  // timer running (TIME_EXPLODE / FLICKER)
                            float& t = eventTimer[int(i)];
                            t -= 15.f;                                            // 0.25 s = 15 ticks
                            if (ev.kind == 3) if (Renderer::Instance* in = r.instanceForWorldObject(int(i))) in->hidden = !in->hidden;
                            if (t > 0) continue;
                        }
                        shieldDown[i] = 1;
                        if (std::getenv("XA_DEBUG")) std::printf("event %d on %zu (%s) done\n", ev.kind, i, st->name.c_str());
                        nextEvent();
                        Renderer::Instance* in = r.instanceForWorldObject(int(i));
                        if (ev.kind == 1 || ev.kind == 2) {
                            const Combat::Target* tg = combat.target(int(i));
                            // a target that is not active (ACTIVATIONAREA 1: the hostage-cave grate) does not take the
                            // damage: it then bursts and is removed like a non-target
                            if (tg && tg->isTarget && tg->alive) { combat.kill(int(i), in ? in->pos : heli.pos); if (!tg->alive) continue; }
                            if (in) combat.explodeAt(in->pos, std::max(6.f, in->radius), true);     // not destroyable by shots: it just bursts
                        }
                        if (ev.kind == 4) {                                       // appear
                            // an object already destroyed does not come back (the L2 grate is shot in MISS_02 before the
                            // hostages are out; its APPEAR then showed the dead grate for good)
                            if (const Combat::Target* tg = combat.target(int(i)); tg && tg->isTarget && !tg->alive) continue;
                            if (in) in->hidden = false;
                            // 0x590a0: appearing extras (not hostages) stay for 1500 ticks when the pilot is not "easy"
                            if (combat.isPickupObject(int(i)) && opt.difficulty > 0 && st->behavior.find("HOSTAGE") == std::string::npos) combat.setPickupLife(int(i), 1500.f / 60.f);
                            coll.setOwnerEnabled(int(i), true);
                            combat.setActive(int(i), true);
                            enemies.setActive(int(i), true);
                            continue;
                        }
                        coll.setOwnerEnabled(int(i), false);                      // remove / flicker
                        combat.setActive(int(i), false);
                        enemies.setActive(int(i), false);
                        if (in) in->hidden = true;
                    }
                    for (auto& g : gates) {
                        const ObjectType* gt = types.get(size_t(g.type));
                        if (g.fired || !gt || gt->activateWhenDestroyed.empty()) continue;
                        MissionFile::Cond c; c.kind = MissionFile::Cond::Destroyed; c.typ = gt->activateWhenDestroyed;
                        // 0x59d1c is driven by the destruction itself: the switch fires only after the TYP was seen alive in this
                        // mission. A TYP that has no object in the active lists from the start (L2 MISS_01: t-gener-04-2) would
                        // otherwise count as destroyed at once and switch to the wrong landscape (everything black).
                        if (!evalCond(c)) { g.armed = true; continue; }
                        if (!g.armed) continue;
                        g.fired = true;
                        if (std::getenv("XA_DEBUG")) std::printf("gate %d (%s) fired: %s destroyed\n", g.wi, gt->name.c_str(), c.typ.c_str());
                        applyScape(g.type);
                    }
                    if (std::getenv("XA_PICK") && !briefing.active() && !endScreen) {   // testing: the objects straight ahead (aim line)
                        static bool done = false; static int wait = 0;
                        if (!done && ++wait > 2) { done = true;
                            Vec3 dir{-std::sin(heli.yaw), std::cos(heli.yaw), 0}, a0 = heli.pos, hp; int ow = -1;
                            for (int k = 0; k < 6 && coll.raycast(a0, heli.pos + dir * 400.f, hp, ow); k++) {
                                const WorldObject& o = world.objects()[size_t(ow)]; const ObjectType* t = types.get(o.objClass);
                                std::printf("pick %d: owner %d %s set %s proto %u %s at %.1f %.1f %.1f dist %.1f\n", k, ow, t ? t->name.c_str() : "?", o.set.c_str(), o.proto,
                                            o.proto < models.models().size() ? models.models()[o.proto].name.c_str() : "?", hp.x, hp.y, hp.z, std::sqrt(dot(hp - heli.pos, hp - heli.pos)));
                                a0 = hp + dir * 0.05f;
                            }
                            if (const char* pw = std::getenv("XA_PICKWI")) if (Renderer::Instance* pi = r.instanceForWorldObject(std::atoi(pw)))   // testing: state of one instance
                                { std::printf("pickwi %s: coll flags %d tris %zu\n", pw, coll.ownerFlags(std::atoi(pw)), coll.ownerTriCount(std::atoi(pw)));
                                { Vec3 lo, hi; if (coll.ownerBounds(std::atoi(pw), lo, hi)) std::printf("pickwi %s: coll box %.1f %.1f %.1f .. %.1f %.1f %.1f\n", pw, lo.x, lo.y, lo.z, hi.x, hi.y, hi.z); }
std::printf("pickwi %s: model %s set %s hidden %d setHidden %d pos %.1f %.1f %.1f radius %.1f\n", pw, models.models()[size_t(pi->model)].name.c_str(), pi->set.c_str(), int(pi->hidden), int(r.hiddenSets.count(pi->set)), pi->pos.x * 1000, pi->pos.y * 1000, pi->pos.z * 1000, pi->radius * 1000); }
                            // render-side: every drawn polygon on the aim line (XA_PICK=dz tilts the ray up/down)
                            Vec3 rd = normalize(dir + Vec3{0, 0, float(std::atof(std::getenv("XA_PICK"))) - 1.f});
                            struct Hit { float t; std::string s; };
                            std::vector<Hit> hits;
                            for (const auto& in : r.instances()) {
                                if (in.hidden || r.hiddenSets.count(in.set) || in.model < 0 || size_t(in.model) >= models.models().size()) continue;
                                const Model& m = models.models()[size_t(in.model)]; const float* R = in.rot.m;
                                auto toL = [&](Vec3 v) { return Vec3{R[0] * v.x + R[1] * v.y + R[2] * v.z, R[4] * v.x + R[5] * v.y + R[6] * v.z, R[8] * v.x + R[9] * v.y + R[10] * v.z}; };
                                Vec3 o = toL(heli.pos - in.pos) * 1000.f, d = toL(rd);
                                for (size_t pi = 0; pi < m.polys.size(); pi++) {
                                    const Polygon& p = m.polys[pi];
                                    auto P = [&](size_t k) { const int32_t* v = &m.verts[size_t(p.idx[k]) * 3]; return Vec3{float(v[0]), float(v[1]), float(v[2])}; };
                                    for (size_t k = 1; k + 1 < p.idx.size(); k++) {
                                        Vec3 a = P(0), e1 = P(k) - a, e2 = P(k + 1) - a, pv = cross(d, e2); float det = dot(e1, pv);
                                        if (std::fabs(det) < 1e-9f) continue;
                                        Vec3 tv = o - a; float u = dot(tv, pv) / det; if (u < 0 || u > 1) continue;
                                        Vec3 qv = cross(tv, e1); float v = dot(d, qv) / det; if (v < 0 || u + v > 1) continue;
                                        float t = dot(e2, qv) / det; if (t <= 0) continue;
                                        Vec3 n = normalize(cross(e1, e2));
                                        char b[400]; std::snprintf(b, sizeof b, "%9.3f  set %s model %s type %s behav %s poly %zu kind %d tex %d n(%.3f %.3f %.3f) det %s",
                                            t / 1000.f, in.set.c_str(), m.name.c_str(), types.get(size_t(in.objClass)) ? types.get(size_t(in.objClass))->name.c_str() : "?", types.get(size_t(in.objClass)) ? types.get(size_t(in.objClass))->behavior.c_str() : "?", pi, int(p.kind), int(p.texture), n.x, n.y, n.z, det > 0 ? "+" : "-");
                                        hits.push_back({t, b}); break;
                                    }
                                }
                            }
                            std::sort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) { return a.t < b.t; });
                            for (size_t k = 0; k < hits.size() && k < 12; k++) std::printf("rpick %s\n", hits[k].s.c_str());
                        }
                    }
                    if (static const char* kl = std::getenv("XA_KILL"); kl && !briefing.active() && !endScreen) {   // testing: XA_KILL=wi,wi,... destroys those objects once
                        static bool done = false; static float waited = 0; waited += step;   // XA_KILLDELAY=<s>: kill later (targets wake up first)
                        if (!done && waited >= float(std::atof(std::getenv("XA_KILLDELAY") ? std::getenv("XA_KILLDELAY") : "0"))) { done = true; std::string rest = kl; size_t p = 0;
                            while (p < rest.size()) { int wi = std::atoi(rest.c_str() + p); Renderer::Instance* in = r.instanceForWorldObject(wi); combat.kill(wi, in ? in->pos : heli.pos);
                                size_t q = rest.find(',', p); if (q == std::string::npos) break; p = q + 1; } }
                    }
                    if (static const char* hp = std::getenv("XA_HELIPOS"); hp && !briefing.active() && !endScreen) {   // testing: start at x,y,z
                        static bool done = false; float x, y, z, yw = 0, tp = 0, tr = 0;
                        int nf = std::sscanf(hp, "%f,%f,%f,%f,%f,%f", &x, &y, &z, &yw, &tp, &tr);   // x,y,z[,yaw[,pitch,roll]] (the F12 file name gives all)
                        if (!done && nf >= 3) {
                            heli.pos = {x, y, z}; heli.vel = {}; heli.landed = false;
                            if (nf >= 4) heli.yaw = yw;
                            if (nf >= 6) { heli.tiltPitch = tp; heli.tiltRoll = tr; }
                        }
                        done = true;
                    }
                    if (static const char* sc = std::getenv("XA_SCAPE"); sc && !briefing.active() && !endScreen) {   // testing: XA_SCAPE=SWITCH_TO_RED switches the landscape once
                        static bool scDone = false;
                        if (!scDone) { scDone = true; currentScape.clear(); applyScapeByName(sc); }
                    }
                    if (static const char* kw = std::getenv("XA_KILL"); kw && !briefing.active() && !endScreen) {   // testing: XA_KILL=world index destroys that object after 1 s
                        static int killT = 0; static bool killed = false;
                        if (!killed && ++killT > 5) {
                            killed = true;
                            int wi = std::atoi(kw);
                            Renderer::Instance* ki = r.instanceForWorldObject(wi);
                            std::printf("XA_KILL %d: instance %d\n", wi, ki ? 1 : 0);
                            if (ki) combat.debugKill(wi, ki->pos);
                        }
                    }
                    if (static const char* pr = std::getenv("XA_PROBE"); pr && !briefing.active() && !endScreen) {   // testing: XA_PROBE=x,y,z;x,y,z... what blocks there
                        static bool probed = false;
                        if (!probed) {
                            probed = true;
                            for (size_t q = 0; q < world.objects().size(); q++) {   // solid for the player, but not drawn
                                const Renderer::Instance* oi = r.instanceForWorldObject(int(q));
                                const std::string& sn = world.objects()[q].set;
                                if (!coll.solidForPlayer(int(q))) continue;
                                if (oi && !oi->hidden && !r.hiddenSets.count(sn)) continue;
                                const ObjectType* ot = types.get(world.objects()[q].objClass);
                                std::printf("solid-invisible %zu %s set %s at %.0f,%.0f,%.0f inst %d\n", q, ot ? ot->name.c_str() : "?", sn.c_str(),
                                            world.objects()[q].pos[0] * r.unitScale, world.objects()[q].pos[1] * r.unitScale, world.objects()[q].pos[2] * r.unitScale, oi ? 1 : 0);
                            }
                            std::string all = pr; size_t p0 = 0;
                            while (p0 < all.size()) {
                                size_t p1 = all.find(';', p0); if (p1 == std::string::npos) p1 = all.size();
                                float x = 0, y = 0, z = 0;
                                if (std::sscanf(all.substr(p0, p1 - p0).c_str(), "%f,%f,%f", &x, &y, &z) == 3) {
                                    for (int a = 0; a < 16; a++) {
                                        float ang = float(a) * 6.2831853f / 16.f;
                                        Vec3 from{x, y, z}, to = from + Vec3{std::cos(ang), std::sin(ang), 0} * 60.f;
                                        Vec3 hp; int ow = -1;
                                        if (!coll.raycast(from, to, hp, ow)) continue;
                                        const Renderer::Instance* oi = ow >= 0 ? r.instanceForWorldObject(ow) : nullptr;
                                        const std::string sn = ow >= 0 ? world.objects()[size_t(ow)].set : "?";
                                        const ObjectType* ot = ow >= 0 ? types.get(world.objects()[size_t(ow)].objClass) : nullptr;
                                        bool invisible = !oi || oi->hidden || r.hiddenSets.count(sn);
                                        std::printf("probe %.0f,%.0f,%.0f dir %2d dist %5.1f owner %d %s set %s%s\n", x, y, z, a, std::sqrt(dot(hp - from, hp - from)), ow,
                                                    ot ? ot->name.c_str() : "?", sn.c_str(), invisible ? "  INVISIBLE" : "");
                                    }
                                }
                                p0 = p1 + 1;
                            }
                        }
                    }
                    static const char* autoGoal = std::getenv("XA_AUTOGOAL");      // testing: solve the goals of every mission
                    static float autoT = 0;
                    if (autoGoal && !briefing.active() && !endScreen) {
                        combat.arms.immortal = 10000; autoT -= 0.25f;
                        if (autoT <= 0) {
                            autoT = float(std::max(1, std::atoi(autoGoal)));
                            MissionFile::Rule* bestRule = nullptr;    // the main goal (most conditions), not a shortcut
                            for (auto& rule : mission.rules)
                                if (!rule.failed && !rule.conds.empty() && (!bestRule || rule.conds.size() > bestRule->conds.size())) bestRule = &rule;
                            for (auto& rule : mission.rules) {
                                if (&rule != bestRule) continue;
                                std::vector<int> orders;
                                for (const auto& c : rule.conds) orders.push_back(std::max(0, c.order));
                                std::sort(orders.begin(), orders.end()); orders.erase(std::unique(orders.begin(), orders.end()), orders.end());
                                int want = rule.stage < int(orders.size()) ? orders[size_t(rule.stage)] : -1;
                                for (const auto& c : rule.conds) {
                                    if (std::max(0, c.order) != want || evalCond(c)) continue;
                                    std::printf("autogoal %s: kind %d %s\n", mission.file.c_str(), int(c.kind), c.typ.c_str());
                                    if (c.kind == MissionFile::Cond::Collided) {
                                        const bool own = typeIndexByName(c.typ) == typeIndexByName(playerTank ? "ADV_PANZA" : "ADV");
                                        if (own) { heli.pos = {c.sphere[0] * r.unitScale, c.sphere[1] * r.unitScale, c.sphere[2] * r.unitScale}; heli.vel = {}; heli.landed = false; }
                                        else autoCollide.insert(upperS(c.typ));      // another object has to get there: declared so
                                    }
                                    else if (c.kind == MissionFile::Cond::Destroyed) {
                                        std::string rest = c.typ; int n = 0;
                                        while (!rest.empty()) {
                                            size_t p = rest.find(','); int cls = typeIndexByName(rest.substr(0, p));
                                            // barriers etc. go when their trigger TYP is destroyed: destroy that instead
                                            if (const ObjectType* et = cls >= 0 ? types.get(size_t(cls)) : nullptr; et && !et->whenDestroyed.empty()) {
                                                int tc = typeIndexByName(et->whenDestroyed.front().trigger);
                                                for (size_t i = 0; i < world.objects().size() && tc >= 0; i++)
                                                    if (int(world.objects()[i].objClass) == tc && !isTemplateSet(world.objects()[i].set)) {
                                                        std::string set = upperS(world.objects()[i].set);
                                                        if (enemySets.count(set) && !activeSets.count(set)) continue;
                                                        Renderer::Instance* in = r.instanceForWorldObject(int(i)); combat.kill(int(i), in ? in->pos : heli.pos);
                                                    }
                                            }
                                            for (size_t i = 0; i < world.objects().size() && cls >= 0; i++) {
                                                if (int(world.objects()[i].objClass) != cls || isTemplateSet(world.objects()[i].set)) continue;
                                                std::string set = upperS(world.objects()[i].set);
                                                if (enemySets.count(set) && !activeSets.count(set)) continue;
                                                Renderer::Instance* in = r.instanceForWorldObject(int(i));
                                                combat.kill(int(i), in ? in->pos : heli.pos); n++;
                                                if (c.nr > 0 && n >= c.nr) break;
                                            }
                                            if (p == std::string::npos) break;
                                            rest = rest.substr(p + 1);
                                        }
                                    } else if (c.kind == MissionFile::Cond::Rescued) {
                                        std::vector<Vec3> hs; combat.hostages(hs); for (auto& [rc, rn] : combat.rescued) std::printf("  rescued %s x%d\n", types.get(size_t(rc)) ? types.get(size_t(rc))->name.c_str() : "?", rn); std::printf("  hostages %zu heli %.0f %.0f %.0f landed %d\n", hs.size(), heli.pos.x, heli.pos.y, heli.pos.z, int(heli.landed));
                                        if (hs.empty()) {     // hostages are freed from buildings (RELEASE_EXTRA HOSTAGE) or cages (APPEAR_WHEN_DESTROYED)
                                            for (int wi : combat.hostageReleasers()) { Renderer::Instance* in = r.instanceForWorldObject(wi); combat.kill(wi, in ? in->pos : heli.pos); }
                                            std::string rest = c.typ;
                                            while (!rest.empty()) {
                                                size_t p = rest.find(','); int cls = typeIndexByName(rest.substr(0, p));
                                                if (const ObjectType* et = cls >= 0 ? types.get(size_t(cls)) : nullptr; et && !et->whenDestroyed.empty()) {
                                                    int tc = typeIndexByName(et->whenDestroyed.front().trigger);
                                                    for (size_t i = 0; i < world.objects().size() && tc >= 0; i++)
                                                        if (int(world.objects()[i].objClass) == tc && !isTemplateSet(world.objects()[i].set)) {
                                                            Renderer::Instance* in = r.instanceForWorldObject(int(i)); combat.kill(int(i), in ? in->pos : heli.pos);
                                                        }
                                                }
                                                if (p == std::string::npos) break;
                                                rest = rest.substr(p + 1);
                                            }
                                        }
                                        if (!hs.empty()) {      // barriers around the hostages: destroy their generators too
                                            for (size_t i = 0; i < world.objects().size(); i++) {
                                                const ObjectType* et = types.get(world.objects()[i].objClass);
                                                if (!et || et->whenDestroyed.empty() || (et->whenDestroyed.front().kind != 0 && et->whenDestroyed.front().kind != 3)) continue;
                                                if (!activeSets.count(upperS(world.objects()[i].set))) continue;
                                                int tc = typeIndexByName(et->whenDestroyed.front().trigger);
                                                for (size_t j = 0; j < world.objects().size() && tc >= 0; j++)
                                                    if (int(world.objects()[j].objClass) == tc && activeSets.count(upperS(world.objects()[j].set))) {
                                                        Renderer::Instance* in = r.instanceForWorldObject(int(j)); combat.kill(int(j), in ? in->pos : heli.pos);
                                                    }
                                            }
                                        }
                                        if (!hs.empty()) {
                                            static int hk = 0; hk++;
                                            Vec3 at = hs[size_t(hk / 2) % hs.size()] + Vec3{(hk & 1) ? 9.f : -9.f, 0, 0};
                                            at.z = hs[size_t(hk / 2) % hs.size()].z;
                                            float g = coll.groundBelow(at + Vec3{0, 0, 3});
                                            if (g > -1e8f) at.z = g + heli.clearance;
                                            heli.pos = at; heli.vel = {}; heli.landed = true; std::printf("  -> to %.0f %.0f %.0f (hostage %.0f %.0f %.0f)\n", at.x, at.y, at.z, hs[size_t(hk / 2) % hs.size()].x, hs[size_t(hk / 2) % hs.size()].y, hs[size_t(hk / 2) % hs.size()].z);
                                        }
                                    }
                                    break;
                                }
                                break;
                            }
                        }
                    }
                    for (const auto& rule : mission.rules) {
                        // a success block without conditions (MISS_51: tunnel flight) loads its follow-up right away;
                        // [CONTINUE] blocks (reaching the tunnel entrance) have no action of their own
                        if (rule.action == "[CONTINUE]") continue;
                        if (rule.conds.empty() && (rule.failed || rule.next.empty())) continue;
                        // [FAILED]: any condition (e.g. one convoy truck reaching its goal).
                        // [SUCCESSFULL]: every condition; ORDER n groups are met one after the other
                        // (a finished group stays finished).
                        bool all = true, any = false;
                        if (rule.failed) { for (const auto& c : rule.conds) if (evalCond(c)) { any = true; break; } }
                        else {
                            std::vector<int> orders;
                            for (const auto& c : rule.conds) orders.push_back(std::max(0, c.order));
                            std::sort(orders.begin(), orders.end()); orders.erase(std::unique(orders.begin(), orders.end()), orders.end());
                            auto& st = const_cast<MissionFile::Rule&>(rule).stage;
                            while (st < int(orders.size())) {
                                bool ok = true;
                                for (const auto& c : rule.conds) if (std::max(0, c.order) == orders[size_t(st)] && !evalCond(c)) { ok = false; break; }
                                if (!ok) break;
                                st++;
                            }
                            all = st >= int(orders.size());
                        }
                        if (rule.failed ? !any : !all) continue;
                        if (rule.failed) { std::printf("Mission %s failed\n", mission.file.c_str()); missionStatus = "FAILED - restarting"; banner = {ingameText.get(10), 3.f, true}; applyMission(mission.file, true); }
                        else if (rule.next == "FINALMISSION" || rule.next == "GOTOMENU") {   // end of the level
                            std::printf("Mission %s accomplished, level complete (%s)\n", mission.file.c_str(), rule.next.c_str());
                            missionStatus = "LEVEL COMPLETE"; mission.rules.clear(); endScreen = true; endT = 0; endToMenu = rule.next == "GOTOMENU"; if (timerShown && missionTimer > 0) { bonusLeft = missionTimer; bonusBeepScore = combat.score; }
                        }
                        else if (!rule.next.empty()) {
                            // 0x39434: [LOADMISSION] says "mission successful" (speech 077) and saves; [LOADSUBMISSION]
                            // continues silently and saves; [LOADNEXTMISSION] (0x35a0c) continues without a save.
                            // A mission with [DONOTSAVEGAME] is never saved.
                            std::printf("Mission %s accomplished -> %s (%s)\n", mission.file.c_str(), rule.next.c_str(), rule.action.c_str());
                            missionStatus = "accomplished"; if (timerShown && missionTimer > 0) bonusLeft = missionTimer;
                            const bool loud = rule.action == "[LOADMISSION]" && !rule.conds.empty();
                            if (loud) { banner = {ingameText.get(6), 3.f, true}; playMusic("MISOK", false); speakQueued = "077.WAV"; }
                            MissionFile peek;
                            if (rule.action != "[LOADNEXTMISSION]" && peek.load(fs, lv, rule.next, opt.difficulty) && (!peek.noSave || (opt.settings.energyAnim && opt.settings.enhSaveAll))) saveGame(opt.level, rule.next, true);   // Enhanced: [DONOTSAVEGAME] missions (L2 MISS_09) save too
                            if (applyMission(rule.next, false)) startMissionIntro();
                        }
                        else { std::printf("Mission %s accomplished, level complete\n", mission.file.c_str()); missionStatus = "LEVEL COMPLETE"; mission.rules.clear(); endScreen = true; endT = 0; endToMenu = false; if (timerShown && missionTimer > 0) bonusLeft = missionTimer; }
                        break;
                    }
                }
                accumulator -= step; simTime += step;
                if (tickerStart < 0) tickerStart = simTime;              // the ticker starts with the flight
            }
            combat.setGunSound(gun && heli.rotorSpeed > 0.5f);
            audio.setVoice(rotorVoice, 0.15f + 0.5f * heli.rotorSpeed, 0.6f + 0.5f * heli.rotorSpeed);
            playerInst->pos = heli.pos;
            playerInst->rot = heli.rotation();
            playerInst->rotorTicks = heli.rotorTicks;
            // Chase camera: behind and above, smoothed.
            float a = 1.f - std::exp(-dt * 4.f);
            float dy = heli.yaw - camYaw;
            while (dy > 3.14159265f) dy -= 6.2831853f;
            while (dy < -3.14159265f) dy += 6.2831853f;
            camYaw += dy * a;
            if (!lookHeld) { orbYaw -= orbYaw * (1.f - std::exp(-dt * 3.f)); orbPitch -= orbPitch * (1.f - std::exp(-dt * 3.f)); }
            float df = fixedTarget - fixedYaw;
            while (df > 3.14159265f) df -= 6.2831853f;
            while (df < -3.14159265f) df += 6.2831853f;
            fixedYaw += df * (1.f - std::exp(-dt * 5.f));
            const float ca = camYaw + fixedYaw + orbYaw;
            Vec3 back{std::sin(ca), -std::cos(ca), 0};
            const float dist = playerTank ? 24.f : 42.f, hgt = playerTank ? 9.f : 13.f;
            Vec3 want = heli.pos + back * (dist * std::cos(orbPitch)) + Vec3{0, 0, hgt + dist * std::sin(orbPitch)};
            // keep the camera on the helicopter's side of walls, ceilings and the ground (caves!)
            auto pullIn = [&](Vec3 p) {
                Vec3 pivot = heli.pos + Vec3{0, 0, 3.f}, hit; int owner;
                if (coll.raycast(pivot, p, hit, owner)) {
                    Vec3 d = p - pivot; float l = std::sqrt(dot(d, d));
                    Vec3 hd = hit - pivot; float hl = std::sqrt(dot(hd, hd));
                    if (l > 1e-3f) p = pivot + d * (std::max(0.f, hl - 2.f) / l);
                }
                return p;
            };
            want = pullIn(want);
            chaseEye = pullIn(chaseEye + (want - chaseEye) * (1.f - std::exp(-dt * 6.f)));
        } else {
            Vec3 fwd{std::cos(yaw * d2r) * std::cos(pitch * d2r), std::sin(yaw * d2r) * std::cos(pitch * d2r), std::sin(pitch * d2r)};
            Vec3 right = normalize(cross(fwd, {0, 0, 1}));
            float sp = (k[SDL_SCANCODE_LSHIFT] ? 800.f : 120.f) * dt;
            if (k[SDL_SCANCODE_W]) eye = eye + fwd * sp;
            if (k[SDL_SCANCODE_S]) eye = eye - fwd * sp;
            if (k[SDL_SCANCODE_D]) eye = eye + right * sp;
            if (k[SDL_SCANCODE_A]) eye = eye - right * sp;
            if (k[SDL_SCANCODE_E]) eye.z += sp;
            if (k[SDL_SCANCODE_Q]) eye.z -= sp;
            simTime += dt;
        }
        if (crashShotNow) { takeShot = true; crashShotNow = false; }
        if (scripted > 0 || (fastForward && !takeShot)) continue;

        int w, h; SDL_GL_GetDrawableSize(win, &w, &h);
        // Briefings run on the cockpit monitor (0x2f385: D6-MAIN.RLE frame instead of the HUD); the ZOOM commands move
        // the view between the pilot's eye and that monitor (BEHAVIOR.TYP ADV_HELI CAMERA_BRIEFING -587 2700 0).
        const char* zoomTest = std::getenv("XA_ZOOMK");      // testing: fixed zoom position in the cockpit
        const bool zoomView = (briefing.active() && briefing.zooming() || (zoomTest && !briefing.active())) && !playerTank && cockpitModel >= 0 && playerInst && deathTimer <= 0;
        const bool monitorView = briefing.active() && briefing.onMonitor && !briefing.zooming() && playerInst;
        // with the outside view the zoom first flies from the chase camera into the cockpit (and back out at the end)
        const float zoomRaw = zoomTest && !briefing.active() ? float(std::atof(zoomTest)) : briefing.zoom;
        constexpr float kOutPart = 0.45f;
        const bool viaOutside = !cockpit || briefing.zoomingIn() || zoomTest;   // the briefing always starts with the helicopter seen from outside
        const bool zoomOutside = zoomView && viaOutside && zoomRaw < kOutPart * 0.9f;
        // cutscenes (HELIMOTION / SETCAMERA without the monitor, e.g. L1 MISS_51, L3 after the briefing) always show the helicopter from outside
        const bool inside = (cockpit && !playerTank && flying && !briefing.active() && deathTimer <= 0 && playerInst) || (zoomView && !zoomOutside);
        float monX0 = 0, monY0 = 0, monX1 = float(w), monY1 = float(h);        // monitor picture in window pixels
        // HELIMOTION cutscenes are letterboxed: black bars of 72 of 480 lines above and below (measured on a recording
        // of the original, 640x336 picture)
        if (!briefing.active() || !briefing.heliMoving) cutTick = -1;
        const bool letterbox = cutTick >= 0 && briefing.heliMoving && !monitorView && !zoomView;
        if (monitorView) {
            float sc = float(h) / 480.f, ox = float(w) * 0.5f - 320.f * sc;
            monX0 = ox + Hud::kMonX0 * sc; monX1 = ox + Hud::kMonX1 * sc; monY0 = Hud::kMonY0 * sc; monY1 = Hud::kMonY1 * sc;
            r.vpX = int(monX0); r.vpW = int(monX1 - monX0); r.vpY = h - int(monY1); r.vpH = int(monY1 - monY0);
        } else if (letterbox) {
            int bar = h * 72 / 480;
            monY0 = float(bar); monY1 = float(h - bar);
            r.vpX = 0; r.vpW = w; r.vpY = bar; r.vpH = h - 2 * bar;
        } else r.vpW = 0;
        const float aspect = monitorView || letterbox ? (monX1 - monX0) / std::max(1.f, monY1 - monY0) : float(w) / float(std::max(h, 1));
        float fovDeg = inside ? 70.f : 60.f;
        if (zoomView && viaOutside && zoomRaw < kOutPart) fovDeg = 60.f + 10.f * zoomRaw / kOutPart;
        // The cockpit needs a tiny near plane; the world gets 0.5 and the cockpit is drawn afterwards in its own depth
        // range (Renderer::drawOverlay). With one shared near plane of 0.05 the 24-bit depth steps at a few hundred units
        // were coarse enough for window panes (0.2-0.7 units in front of their wall) to sink into the wall.
        const float cockpitNear = zoomView ? 0.005f : 0.05f;
        float zNear = inside ? 0.5f : zoomView ? 0.005f : 0.5f;
        static const char* zn = std::getenv("XA_ZNEAR"); if (zn) zNear = float(std::atof(zn));   // testing: depth precision experiments
        Mat4 proj = Mat4::perspective(fovDeg * d2r, aspect, zNear, 20000.f);
        Mat4 projCockpit = Mat4::perspective(fovDeg * d2r, aspect, cockpitNear, 20000.f);
        Vec3 camPos; Mat4 view;
        if (zoomView) {
            Mat4 hm = Mat4::translate(heli.pos) * heli.rotation();
            // left monitor of HELICOCK.3DI: green screen of texture page 7 (u 2688..10240, v 5760..11904) mapped onto
            // the tilted panel face (polys 55/56): centre (-0.526, 3.221, -0.244), 0.40 x 0.28 m, facing (0, -0.823, 0.568)
            const Vec3 eyeL{0, 1.2f, 0.85f}, mon{-0.526f, 3.221f, -0.244f}, nrm{0, -0.823f, 0.568f}, monUp{0, 0.568f, 0.823f};
            const Vec3 endL = mon + nrm * 0.218f;             // the screen fills the D6-MAIN picture (438 of 480 lines, fov 70)
            float kz = !viaOutside ? zoomRaw : std::max(0.f, (zoomRaw - kOutPart) / (1.f - kOutPart)); kz = kz * kz * (3 - 2 * kz);
            Vec3 posL = eyeL + (endL - eyeL) * kz;
            Vec3 fwdL = eyeL + Vec3{0, 1.f, 0};
            float kl = std::min(1.f, kz * 1.5f); kl = kl * kl * (3 - 2 * kl);
            Vec3 lookL = fwdL + (mon - fwdL) * kl;
            Vec3 upL = normalize(Vec3{0, 0, 1} + (monUp - Vec3{0, 0, 1}) * kz);
            camPos = hm.transformPoint(posL);
            view = Mat4::lookAt(camPos, hm.transformPoint(lookL), heli.rotation().transformPoint(upL));
            if (viaOutside && zoomRaw < kOutPart) {           // outside part: chase camera -> pilot's eye
                float ko = zoomRaw / kOutPart; ko = ko * ko * (3 - 2 * ko);
                Vec3 chaseLook = heli.pos + Vec3{0, 0, 4.f} + heli.forwardDir() * 10.f;
                Vec3 eyeW = hm.transformPoint(eyeL), eyeLook = hm.transformPoint(eyeL + Vec3{0, 10.f, 0});
                camPos = chaseEye + (eyeW - chaseEye) * ko;
                Vec3 up = normalize(Vec3{0, 0, 1} + (heli.rotation().transformPoint({0, 0, 1}) - Vec3{0, 0, 1}) * ko);
                view = Mat4::lookAt(camPos, chaseLook + (eyeLook - chaseLook) * ko, up);
            }
        } else if (briefing.active() && briefing.hasCamera) {
            camPos = briefing.camPos;
            view = Mat4::lookAt(briefing.camPos, briefing.camTarget, {0, 0, 1});
        } else if (const char* wch = std::getenv("XA_WATCH"); wch && r.instanceForWorldObject(std::atoi(wch))) {   // testing: camera on world object n
            const Renderer::Instance* wi = r.instanceForWorldObject(std::atoi(wch));
            float off[3] = {25, -25, 15};
            if (const char* wo = std::getenv("XA_WATCHOFS")) std::sscanf(wo, "%f,%f,%f", &off[0], &off[1], &off[2]);
            camPos = wi->pos + Vec3{off[0], off[1], off[2]};
            if (std::getenv("XA_WATCHSIDE")) {   // testing: camera on the right of the motion, which then goes to screen right
                Vec3 dir{1, 0, 0};
                std::vector<std::pair<Vec3, Vec3>> cs; std::vector<int> cid; enemies.contacts(cs, &cid);
                for (size_t k = 0; k < cs.size(); k++) if (cid[k] == std::atoi(wch)) { Vec3 v = cs[k].second; v.z = 0; if (dot(v, v) > 1e-6f) dir = normalize(v); }
                camPos = wi->pos + Vec3{dir.y, -dir.x, 0} * 22.f + Vec3{0, 0, 6};
            }
            view = Mat4::lookAt(camPos, wi->pos, {0, 0, 1});
        } else if (inside && std::getenv("XA_LOOKAT")) {      // testing: XA_LOOKAT=x,y,z,tx,ty,tz in the helicopter frame
            Mat4 hm = Mat4::translate(heli.pos) * heli.rotation();
            float a[6] = {0, 1.2f, 0.85f, -0.587f, 2.7f, 0};
            std::sscanf(std::getenv("XA_LOOKAT"), "%f,%f,%f,%f,%f,%f", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);
            camPos = hm.transformPoint({a[0], a[1], a[2]});
            view = Mat4::lookAt(camPos, hm.transformPoint({a[3], a[4], a[5]}), heli.rotation().transformPoint({0, 0, 1}));
        } else if (inside) {
            Mat4 hr = heli.rotation();
            camPos = (Mat4::translate(heli.pos) * hr).transformPoint({0, 1.2f, 0.85f});
            // 0x66c31: the camera matrix adds the lead angles to the helicopter's (the cockpit model does not)
            hr = hr * Mat4::rotZ(heli.cockpitYaw()) * Mat4::rotX(heli.cockpitPitch());
            Vec3 dir = hr.transformPoint({0, std::cos(aimPitch * 0.5f), std::sin(aimPitch * 0.5f)});
            Vec3 up = hr.transformPoint({0, 0, 1});
            view = Mat4::lookAt(camPos, camPos + dir, up);
        } else if (letterbox) {                               // 0x67fbd: cutscene camera, always aimed at the helicopter
            camPos = cutCam;
            view = Mat4::lookAt(cutCam, heli.pos, {0, 0, 1});
        } else if (flying || briefing.active()) {
            camPos = chaseEye;
            view = Mat4::lookAt(chaseEye, heli.pos + Vec3{0, 0, 4.f} + heli.forwardDir() * (10.f * std::max(0.f, std::cos(fixedYaw + orbYaw))), {0, 0, 1});
        } else {
            Vec3 fwd{std::cos(yaw * d2r) * std::cos(pitch * d2r), std::sin(yaw * d2r) * std::cos(pitch * d2r), std::sin(pitch * d2r)};
            camPos = eye;
            view = Mat4::lookAt(eye, eye + fwd, {0, 0, 1});
        }
        float t = opt.time >= 0 ? opt.time : simTime;
        if (playerInst) playerInst->hidden = inside || (deathTimer > 0 && !crashing);
        std::vector<Renderer::Extra> extras = combat.extras;
        extras.insert(extras.end(), enemies.extras.begin(), enemies.extras.end());
        if (const char* sm = std::getenv("XA_SHOWMODELS")) {   // testing: XA_SHOWMODELS=ENEMYGES,ENEMYGS3 shows models in a row ahead of the helicopter
            std::string names = sm; size_t pos = 0; int k = 0;
            while (pos <= names.size()) {
                size_t e = names.find(',', pos); if (e == std::string::npos) e = names.size();
                std::string n = names.substr(pos, e - pos); pos = e + 1;
                int mi = models.find(n + ".3DI");
                if (mi >= 0) extras.push_back({mi, -1, heli.pos + Vec3{-std::sin(heli.yaw), std::cos(heli.yaw), 0} * 14.f + Vec3{std::cos(heli.yaw), std::sin(heli.yaw), 0} * (3.f * float(k) - 3.f) + Vec3{0, 0, 2.f}, Mat4()});
                k++;
            }
        }
        r.barrierAnim = opt.settings.energyAnim && opt.settings.enhBarrier;   // OpenAssault extra (not in the original): energy barrier shimmer
        r.skyHorizonFog = opt.settings.energyAnim && opt.settings.enhSky;   // and the sky fading into the fog at the horizon
        r.waterAnim = opt.settings.energyAnim && opt.settings.enhWater;
        r.seamBlend = opt.settings.energyAnim && opt.settings.enhSeams;   // and softened landscape page borders   // and rippling water
        r.draw(proj, view, camPos, w, h, t, &extras, &combat.sprites);
        if (inside) r.drawOverlay(projCockpit, view, camPos, w, h, t, {{cockpitModel, typeIndexByName("ADV_COCKPIT"), heli.pos, heli.rotation()}});
        audio.setListener(camPos, {view.m[0], view.m[4], view.m[8]});
        enemies.sounds(audio, camPos, dt, !askQuit && !endScreen);
        std::vector<Renderer::HudQuad> hud;
        text.begin(w, h);
        if (briefing.active()) {
            const uint8_t white[4] = {230, 240, 255, 255}, shade[4] = {0, 0, 0, 150};
            if (monitorView) {
                // texts and target marks on the monitor; the scripts use 1024x768 positions of the 4:3 picture
                const float sc = float(h) / 480.f, ox = float(w) * 0.5f - 320.f * sc;
                std::vector<Renderer::HudQuad> mon;
                text.sx = text.sy = sc;
                for (const auto& t : briefing.texts) {
                    if (!briefing.showText && !t.always && t.voiced) continue;   // BRIEFING 2: voice only (texts without a voice stay)
                    std::string full = missionText.get(t.id);
                    std::string shown = full.substr(0, size_t(std::clamp(t.typed, 0.f, float(full.size()))));
                    float maxW = float(t.widthChars) * 9.f;
                    auto lines = text.wrap(text.small, full, maxW);
                    float y = t.y * 480.f / 768.f, x = t.x * 640.f / 1024.f;
                    text.box(mon, x - 8, y - 6, x + maxW + 8, y + float(lines.size()) * 17.f + 6, shade);
                    size_t used = 0;
                    for (const auto& ln : lines) {
                        if (used >= shown.size()) break;
                        std::string part = ln.substr(0, std::min(ln.size(), shown.size() - used));
                        text.draw(mon, text.small, part, x, y, white);
                        used += ln.size() + 1; y += 17.f;
                    }
                }
                for (auto& q : mon) { q.x0 += ox; q.x1 += ox; }
                // selected targets: corner brackets
                Mat4 vpm = proj * view;
                for (const auto& n : briefing.selected) {
                    Vec3 p; float rad;
                    if (!briefing.findObject(n, p, rad)) continue;
                    float cx = vpm.m[0] * p.x + vpm.m[4] * p.y + vpm.m[8] * p.z + vpm.m[12];
                    float cy = vpm.m[1] * p.x + vpm.m[5] * p.y + vpm.m[9] * p.z + vpm.m[13];
                    float cw = vpm.m[3] * p.x + vpm.m[7] * p.y + vpm.m[11] * p.z + vpm.m[15];
                    if (cw <= 0) continue;
                    float sx = monX0 + (cx / cw * 0.5f + 0.5f) * (monX1 - monX0), sy = monY0 + (0.5f - cy / cw * 0.5f) * (monY1 - monY0);
                    float sz = std::clamp(rad / cw * (monY1 - monY0) * 0.9f, 12.f, 200.f);
                    const uint8_t red[4] = {255, 60, 40, 230};
                    auto q = [&](float a, float b, float c, float d) { hud.push_back({a, b, c, d, {red[0], red[1], red[2], red[3]}}); };
                    q(sx - sz, sy - sz, sx - sz + 10, sy - sz + 2); q(sx - sz, sy - sz, sx - sz + 2, sy - sz + 10);
                    q(sx + sz - 10, sy - sz, sx + sz, sy - sz + 2); q(sx + sz - 2, sy - sz, sx + sz, sy - sz + 10);
                    q(sx - sz, sy + sz - 2, sx - sz + 10, sy + sz); q(sx - sz, sy + sz - 10, sx - sz + 2, sy + sz);
                    q(sx + sz - 10, sy + sz - 2, sx + sz, sy + sz); q(sx + sz - 2, sy + sz - 10, sx + sz, sy + sz);
                }
                if (briefing.distort > 0) {   // DISTORT (0x578e4): random noise over the monitor picture
                    static unsigned nr = 12345u;
                    const int cs = 4;
                    for (int y = int(monY0); y < int(monY1); y += cs)
                        for (int x = int(monX0); x < int(monX1); x += cs) {
                            nr = nr * 1103515245u + 12345u; uint8_t g = uint8_t((nr >> 16) & 0xff);
                            hud.push_back({float(x), float(y), float(x + cs), float(y + cs), {g, g, g, 200}});
                        }
                }
                hud2d.briefingFrame(hud, w, h);
                hud.insert(hud.end(), mon.begin(), mon.end());
                text.begin(w, h);
            }
            const uint8_t hint[4] = {200, 200, 200, 200};
            if (monitorView) {          // inside the monitor, under the picture
                const float sc = float(h) / 480.f, ox = float(w) * 0.5f - 320.f * sc;
                std::vector<Renderer::HudQuad> hq; text.sx = text.sy = sc;
                text.draw(hq, text.small, lang::tr("SPACE / ESC: SKIP BRIEFING"), Hud::kMonX1 - text.width(text.small, lang::tr("SPACE / ESC: SKIP BRIEFING")) - 8.f, Hud::kMonY1 - 16.f, hint);
                for (auto& q : hq) { q.x0 += ox; q.x1 += ox; }
                hud.insert(hud.end(), hq.begin(), hq.end());
                text.begin(w, h);
            } else
                text.draw(hud, text.small, lang::tr("SPACE / ESC: SKIP BRIEFING"), 640.f - text.width(text.small, lang::tr("SPACE / ESC: SKIP BRIEFING")) - 12.f, 452.f, hint);
            if (briefing.fade > 0) hud.push_back({0, 0, float(w), float(h), {0, 0, 0, uint8_t(255 * briefing.fade)}});
        } else if (flying) {
            // Original cockpit HUD (GLOBAL\COCKPIT): panels, shield bar, counters, radar, target marks.
            Mat4 vpm = proj * view;
            auto project = [&](Vec3 p, float& sx, float& sy) {
                float cx = vpm.m[0] * p.x + vpm.m[4] * p.y + vpm.m[8] * p.z + vpm.m[12];
                float cy = vpm.m[1] * p.x + vpm.m[5] * p.y + vpm.m[9] * p.z + vpm.m[13];
                float cw = vpm.m[3] * p.x + vpm.m[7] * p.y + vpm.m[11] * p.z + vpm.m[15];
                if (cw <= 0.01f) return false;
                sx = (cx / cw * 0.5f + 0.5f) * float(w); sy = (0.5f - cy / cw * 0.5f) * float(h);
                return sx > -50 && sy > -50 && sx < float(w) + 50 && sy < float(h) + 50;
            };
            Hud::State hs;
            hs.hudOn = hudOn;
            const Vec3 camRight{view.m[0], view.m[4], view.m[8]};
            auto markRadius = [&](Vec3 p, int wi, float sx, float sy) {   // 0x3c3a8: projected radius / 3 (640x480 pixels)
                const Renderer::Instance* in = r.instanceForWorldObject(wi);
                float rad = in ? in->radius : 3.f, ex, ey;
                if (!project(p + camRight * rad, ex, ey)) return 6.f;
                return std::sqrt((ex - sx) * (ex - sx) + (ey - sy) * (ey - sy)) / 3.f * 480.f / float(h);
            };
            auto energyOf = [&](int wi) {
                const Combat::Target* t = combat.target(wi);
                return t && t->maxHp > 0 ? t->hp / t->maxHp : 1.f;
            };
            hs.shield = combat.arms.shield / Combat::kMaxShield;
            hs.shieldBlink = combat.arms.immortal > 0;
            hs.rockets = combat.arms.rockets;
            hs.weapon = combat.arms.sel;
            for (int wq = 0; wq < 3; wq++) { hs.ammo[wq] = combat.arms.ammo[wq]; hs.level[wq] = combat.arms.level[wq]; }
            hs.weapon3 = combat.arms.weapon3;
            hs.smartbombs = combat.arms.smartbombs; hs.thunderbolts = combat.arms.thunderbolts; hs.magma = int(combat.arms.magma);
            hs.score = combat.score;
            if (timerShown) hs.timeLeft = int(missionTimer);
            Vec3 aimDir = Mat4::rotZ(heli.yaw).transformPoint({0, std::cos(aimPitch), std::sin(aimPitch)});
            hs.aimValid = project(heli.pos + aimDir * 180.f, hs.aimX, hs.aimY);
            std::vector<std::pair<Vec3, Vec3>> contacts;
            std::vector<int> contactIds;
            enemies.contacts(contacts, &contactIds);
            std::vector<int> markIds;
            // 0x3c1b0: in play only objects whose TYP is named in a mission goal condition (the condition TypList 0x21af58,
            // filled by the script loader 0x5312a) get a mark: enemy behaviours 0x53..0x7d (ADV_FRIEND blue) and the static
            // houses / doors / shields 0x45..0x4a. UNSELECTIBLE and the energy are not looked at. (The third pass, 0x3cd75,
            // is the briefing's SELECTTARGET.) The port used to mark every enemy unit.
            std::set<int> goalCls;
            for (const auto& rule : mission.rules)
                for (const auto& c : rule.conds) {
                    std::string list = c.typ; size_t a = 0;
                    while (a <= list.size()) {
                        size_t b = list.find(',', a); if (b == std::string::npos) b = list.size();
                        std::string nm = list.substr(a, b - a);
                        while (!nm.empty() && nm.back() == ' ') nm.pop_back();
                        while (!nm.empty() && nm.front() == ' ') nm.erase(0, 1);
                        if (!nm.empty()) { int k = typeIndexByName(nm); if (k >= 0) goalCls.insert(k); }
                        a = b + 1;
                    }
                }
            auto goalMarked = [&](int wi) { return wi >= 0 && size_t(wi) < world.objects().size() && goalCls.count(int(world.objects()[size_t(wi)].objClass)) > 0; };
            struct LockCand { int id; float scr2, dist; };
            std::vector<LockCand> lockCands;
            const float lockScrR = float(h) * 128.f / 480.f;                     // 0x253604: 128 pixels at 640x480
            const float sightR = r.fogFar > 0 ? r.fogFar : 700.f;               // 0x253620: sight range of the vehicle
            visibleTargets.clear();
            float bestD = 1e30f; int best = -1;
            const float radarRange = 500.f;
            Vec3 fwd2{-std::sin(heli.yaw), std::cos(heli.yaw), 0}, right2{std::cos(heli.yaw), std::sin(heli.yaw), 0};
            for (size_t i = 0; i < contacts.size(); i++) {
                Vec3 d = contacts[i].first - heli.pos;
                float rx = dot(d, right2) / radarRange, ry = dot(d, fwd2) / radarRange, l = std::sqrt(rx * rx + ry * ry);
                if (l > 1.f) { rx /= l; ry /= l; }
                hs.radar.push_back({rx, ry, true});
                float dist = std::sqrt(dot(d, d)), sx, sy;
                bool seen = true;                                       // no marks through hills
                if (dist < 700.f) {
                    Vec3 hit; int owner = -1;
                    Vec3 tp = contacts[i].first + Vec3{0, 0, 1.5f};
                    if (coll.raycast(heli.pos, tp, hit, owner) && owner != contactIds[i]) {
                        Vec3 hd = hit - heli.pos;
                        seen = std::sqrt(dot(hd, hd)) > dist - 6.f;
                    }
                }
                if (dist < 700.f && seen && project(contacts[i].first, sx, sy)) {
                    visibleTargets.push_back(contactIds[i]);   // the smart bomb takes every enemy on the screen
                    if (goalMarked(contactIds[i]) || netPlay) {
                        hs.marks.push_back({sx, sy, false, markRadius(contacts[i].first, contactIds[i], sx, sy), Hud::MEnemy, energyOf(contactIds[i])});
                        markIds.push_back(contactIds[i]);
                    }
                }
            }
            if (!goalCls.empty()) {   // 0x3c6e2: goal TYPs of the static behaviours 0x45..0x4a (houses, doors, shields)
                static const std::set<std::string> statics = {"STATIC_HOUSE_ENEMY", "STATIC_DOOR", "STATIC_SHIELD_0", "STATIC_SHIELD", "STATIC_SECRETDOOR_0", "STATIC_SECRETDOOR"};
                const auto& wobjs = world.objects();
                for (size_t i = 0; i < wobjs.size(); i++) {
                    if (!goalCls.count(int(wobjs[i].objClass)) || isTemplateSet(wobjs[i].set) || !activeSets.count(upperS(wobjs[i].set))) continue;
                    const ObjectType* ot = types.get(wobjs[i].objClass);
                    if (!ot || !statics.count(upperS(ot->behavior.substr(0, ot->behavior.find('.'))))) continue;
                    const Renderer::Instance* in = r.instanceForWorldObject(int(i));
                    if (!in || in->hidden) continue;
                    const Combat::Target* tg = combat.target(int(i));
                    if (tg && (!tg->alive || !tg->active)) continue;
                    Vec3 d = in->pos - heli.pos; float sx, sy;
                    if (dot(d, d) >= 700.f * 700.f || !project(in->pos, sx, sy)) continue;
                    hs.marks.push_back({sx, sy, false, markRadius(in->pos, int(i), sx, sy), Hud::MEnemy, energyOf(int(i))});
                    markIds.push_back(int(i));
                }
            }
            int partMark[NetGame::kMaxPlayers] = {-1, -1, -1, -1};   // index of each vehicle's mark in hs.marks
            if (netPlay) {   // network game: the other vehicles (radar: enemy dots; view: enemy marks with the shield)
                for (int os = 0; os < NetGame::kMaxPlayers; os++) {
                    const NetPlayer& q = netGame.players[os];
                    if (os == me || !q.active || !q.alive || otherInst[os] < 0 || r.instances()[size_t(otherInst[os])].hidden) continue;
                    const Vec3 op = otherPos[os];
                    Vec3 d = op - heli.pos;
                    if (netGame.settings.radar) {
                        float rx = dot(d, right2) / radarRange, ry = dot(d, fwd2) / radarRange, l = std::sqrt(rx * rx + ry * ry);
                        if (l > 1.f) { rx /= l; ry /= l; }
                        hs.radar.push_back({rx, ry, true});
                    }
                    float sx, sy, ex, ey;
                    if (dot(d, d) < 700.f * 700.f && project(op, sx, sy)) {
                        Vec3 hit; int owner = -1;
                        bool seen = !coll.raycast(heli.pos, op, hit, owner);
                        if (seen) {
                            float rad = r.instances()[size_t(otherInst[os])].radius;
                            float mr = project(op + camRight * rad, ex, ey) ? std::sqrt((ex - sx) * (ex - sx) + (ey - sy) * (ey - sy)) / 3.f * 480.f / float(h) : 6.f;
                            hs.marks.push_back({sx, sy, false, mr, Hud::MEnemy, q.shield / NetGame::kMaxShield});
                            partMark[os] = int(hs.marks.size()) - 1;
                        }
                    }
                }
            }
            {
                std::vector<Vec3> hos; combat.hostages(hos);
                for (const Vec3& hp : hos) {
                    Vec3 d = hp - heli.pos;
                    float rx = dot(d, right2) / radarRange, ry = dot(d, fwd2) / radarRange, l = std::sqrt(rx * rx + ry * ry);
                    if (l > 1.f) { rx /= l; ry /= l; }
                    hs.radar.push_back({rx, ry, false, true});
                }
            }
            {   // ADV_FRIEND units: blue circle, TARGETF.DAT and a blue energy bar (never locked)
                std::vector<Vec3> fr; std::vector<int> fid; enemies.friends(fr, fid);
                for (size_t i = 0; i < fr.size(); i++) {
                    Vec3 d = fr[i] - heli.pos; float sx, sy;
                    { float rx = dot(d, right2) / radarRange, ry = dot(d, fwd2) / radarRange, l = std::sqrt(rx * rx + ry * ry);
                      if (l > 1.f) { rx /= l; ry /= l; }
                      hs.radar.push_back({rx, ry, false, false, true}); }
                    if (dot(d, d) < 700.f * 700.f && goalMarked(fid[i]) && project(fr[i], sx, sy))   // goal TYPs only (0x3c1b0)
                        hs.marks.push_back({sx, sy, false, markRadius(fr[i], fid[i], sx, sy), Hud::MFriend, energyOf(fid[i])});
                }
            }
            hs.radar.push_back({0, 0, false});
            if (borderPoly.size() >= 3) {
                // 0x55120: the closed border polygon, a dot every 2 radar pixels (47 px = radarRange), kept inside the circle
                const float step = radarRange * 2.f / 47.f;
                for (size_t i = 0, j = borderPoly.size() - 1; i < borderPoly.size(); j = i++) {
                    const Vec3 &a = borderPoly[j], &b = borderPoly[i];
                    Vec3 e = b - a;
                    float len = std::sqrt(dot(e, e));
                    if (len < 1e-3f) continue;
                    // skip edges that cannot reach the circle (distance of the segment's bounding sphere)
                    Vec3 mid = (a + b) * 0.5f - heli.pos; mid.z = 0;
                    if (std::sqrt(dot(mid, mid)) - len * 0.5f > radarRange) continue;
                    int n = std::max(1, int(len / step));
                    for (int k = 0; k < n; k++) {
                        Vec3 d = a + e * (float(k) / float(n)) - heli.pos;
                        float rx = dot(d, right2) / radarRange, ry = dot(d, fwd2) / radarRange;
                        if (rx * rx + ry * ry < 1.f) hs.radarBorder.push_back({rx, ry});
                    }
                }
            }
            // Target selection (0x3b09e): the locked target stays until a key changes it.
            //  - destroyed (0x72a8a): cleared, and No. 2 runs; outside the sight box: No. 1 runs
            //  - No. 1 (0x3b16b): the candidate nearest to the screen centre, not the current one
            //  - No. 2 (0x3b265): the nearest candidate farther away than the current one, else the nearest; a
            //    press more than 40 ticks after the last one, or after No. 1, starts again from the nearest
            if (lockedTarget >= 0) {
                const Combat::Target* tg = combat.target(lockedTarget);
                const Renderer::Instance* ti = r.instanceForWorldObject(lockedTarget);
                if (!tg || !tg->alive || !tg->active || !ti) { lockedTarget = -1; lockReq2 = true; }
                else {
                    Vec3 d = ti->pos - heli.pos;
                    if (std::fabs(d.x) > sightR || std::fabs(d.y) > sightR || std::fabs(d.z) > sightR) lockReq1 = true;
                }
            } else if (partLocked(lockedTarget)) {    // a vehicle: shot down or gone -> the lock is cleared (0x371c3)
                const int ls = -100 - lockedTarget;
                const NetPlayer& q = netGame.players[ls];
                if (!netPlay || !q.active || !q.alive || otherInst[ls] < 0 || r.instances()[size_t(otherInst[ls])].hidden) { lockedTarget = -1; lockReq2 = true; }
                else {
                    Vec3 d = otherPos[ls] - heli.pos;
                    if (std::fabs(d.x) > sightR || std::fabs(d.y) > sightR || std::fabs(d.z) > sightR) lockReq1 = true;
                }
            }
            if (opt.autoAim && lockedTarget < 0) lockReq1 = true;               // testing: --autoaim keeps a target locked
            // 0x3ad1b (only built for a request): every object of the mission's enemy set (the runtime object
            // list 0x1d42d8, 0x21c57c objects; landscape sets are never in it) with energy left, inside the sight
            // box (per axis), on the screen within 128 pixels of its centre, not hidden (depth test with
            // radius * 1.25), not SHIELD_ENEMY and not UNSELECTIBLE; its distance is kept for stepping (0x20dbc8)
            if (lockReq1 || lockReq2) {
                const auto& wobjs = world.objects();
                for (size_t i = 0; i < wobjs.size(); i++) {
                    if (int(i) == playerWorld || isTemplateSet(wobjs[i].set) || !activeSets.count(upperS(wobjs[i].set))) continue;
                    const ObjectType* ot = types.get(wobjs[i].objClass);
                    if (!ot || ot->unselectible || ot->behavior == "SHIELD_ENEMY") continue;
                    // Enhanced option: placed extras are not lock targets (the original lists them)
                    if (opt.settings.energyAnim && opt.settings.enhNoExtraLock && combat.isExtraObject(int(i))) continue;
                    const Renderer::Instance* in = r.instanceForWorldObject(int(i));
                    if (!in || in->hidden) continue;
                    const Combat::Target* tg = combat.target(int(i));
                    if (tg && (!tg->alive || !tg->active)) continue;
                    Vec3 d = in->pos - heli.pos;
                    if (std::fabs(d.x) >= sightR || std::fabs(d.y) >= sightR || std::fabs(d.z) >= sightR) continue;
                    float sx, sy;
                    if (!project(in->pos, sx, sy)) continue;
                    float cx = sx - float(w) / 2, cy = sy - float(h) / 2;
                    if (cx * cx + cy * cy >= lockScrR * lockScrR) continue;
                    float dist = std::sqrt(dot(d, d));
                    Vec3 hit; int owner = -1;
                    if (coll.raycast(heli.pos, in->pos, hit, owner) && owner != int(i)) {
                        Vec3 hd = hit - heli.pos;
                        if (std::sqrt(dot(hd, hd)) < dist - in->radius * 1.25f) continue;
                    }
                    lockCands.push_back({int(i), cx * cx + cy * cy, dist});
                }
                for (int os = 0; netPlay && os < NetGame::kMaxPlayers; os++) {   // network game: the other vehicles
                    const NetPlayer& q = netGame.players[os];
                    if (os == me || !q.active || !q.alive || otherInst[os] < 0 || r.instances()[size_t(otherInst[os])].hidden) continue;
                    Vec3 d = otherPos[os] - heli.pos;
                    if (std::fabs(d.x) >= sightR || std::fabs(d.y) >= sightR || std::fabs(d.z) >= sightR) continue;
                    float sx, sy;
                    if (!project(otherPos[os], sx, sy)) continue;
                    float cx = sx - float(w) / 2, cy = sy - float(h) / 2;
                    if (cx * cx + cy * cy >= lockScrR * lockScrR) continue;
                    Vec3 hit; int owner = -1;
                    if (coll.raycast(heli.pos, otherPos[os], hit, owner)) continue;
                    lockCands.push_back({-100 - os, cx * cx + cy * cy, std::sqrt(dot(d, d))});
                }
            }
            const float nowTick = simTime * 60.f;
            if (lockReq2) { if (lockCycleTick >= 0 && nowTick - lockCycleTick > 40.f) lockCycling = false; lockCycleTick = nowTick; }
            if (lockReq1) {
                if (lockCycling) lockedTarget = -1;
                lockCycling = false;
                int pick = -1; float bd = 1e30f;
                for (const auto& lc : lockCands) if (lc.scr2 < bd && lc.id != lockedTarget) { bd = lc.scr2; pick = lc.id; }
                lockedTarget = pick;
            }
            if (lockReq2) {
                if (!lockCycling) lockedTarget = -1;
                lockCycling = true;
                float d0 = -1;
                for (const auto& lc : lockCands) if (lc.id == lockedTarget) d0 = lc.dist;
                int pick = -1; float bd = 1e30f;
                if (d0 >= 0) for (const auto& lc : lockCands) if (lc.dist > d0 && lc.dist - d0 < bd) { bd = lc.dist - d0; pick = lc.id; }
                if (pick < 0) { bd = 1e30f; for (const auto& lc : lockCands) if (lc.dist < bd) { bd = lc.dist; pick = lc.id; } }
                lockedTarget = pick;
            }
            // 0x3b5f1: a request that finds nothing shows NO TARGET AVAILABLE (INGAME 27) for 60 ticks
            if ((lockReq1 || lockReq2) && lockedTarget == -1) pickupMsg = {ingameText.get(27), 1.f, false};
            if ((lockReq1 || lockReq2) && std::getenv("XA_DEBUG")) {
                const ObjectType* lt = lockedTarget >= 0 ? types.get(world.objects()[size_t(lockedTarget)].objClass) : nullptr;
                std::printf("lock %s: %zu candidates -> %d %s (", lockReq1 ? "No.1" : "No.2", lockCands.size(), lockedTarget, lt ? lt->name.c_str() : "-");
                for (const auto& lc : lockCands) { const ObjectType* ct = lc.id >= 0 ? types.get(world.objects()[size_t(lc.id)].objClass) : nullptr; std::printf(" %s", ct ? ct->name.c_str() : lc.id <= -100 ? "vehicle" : "?"); }
                std::printf(" )\n");
            }
            lockReq1 = lockReq2 = false;
            best = -1;
            for (size_t m = 0; m < markIds.size(); m++) if (markIds[m] == lockedTarget) best = int(m);
            if (partLocked(lockedTarget)) best = partMark[-100 - lockedTarget];
            if (best < 0 && lockedTarget >= 0)      // a locked object without an enemy mark (building, extra) gets one
                if (const Renderer::Instance* ti = r.instanceForWorldObject(lockedTarget); ti && !ti->hidden) {
                    float sx, sy;
                    if (project(ti->pos, sx, sy)) {
                        hs.marks.push_back({sx, sy, false, markRadius(ti->pos, lockedTarget, sx, sy), Hud::MEnemy, energyOf(lockedTarget)});
                        markIds.push_back(lockedTarget);
                        best = int(hs.marks.size()) - 1;
                    }
                }
            if (best >= 0) {
                hs.marks[size_t(best)].locked = true;
                if (partLocked(lockedTarget)) {    // a vehicle: lead point from its own speed
                    const int ls = -100 - lockedTarget;
                    Vec3 d = otherPos[ls] - heli.pos;
                    float tFly = std::sqrt(dot(d, d)) / 600.f;
                    hs.leadValid = project(otherPos[ls] + (otherVel[ls] - heli.vel) * tFly, hs.leadX, hs.leadY);
                    if (hs.leadValid) {
                        if (leadSmooth.x > 1e8f) leadSmooth = {hs.leadX, hs.leadY, 0};
                        float k = std::min(1.f, dt * 6.f);
                        leadSmooth.x += (hs.leadX - leadSmooth.x) * k; leadSmooth.y += (hs.leadY - leadSmooth.y) * k;
                        hs.leadX = leadSmooth.x; hs.leadY = leadSmooth.y;
                    }
                }
                // lead point for the cannon (projectile speed 600 units/s)
                for (const auto& c : contacts) {
                    if (partLocked(lockedTarget)) break;
                    float sx, sy;
                    if (!project(c.first, sx, sy) || std::fabs(sx - hs.marks[size_t(best)].x) > 0.5f || std::fabs(sy - hs.marks[size_t(best)].y) > 0.5f) continue;
                    Vec3 d = c.first - heli.pos;
                    float tFly = std::sqrt(dot(d, d)) / 600.f;
                    hs.leadValid = project(c.first + (c.second - heli.vel) * tFly, hs.leadX, hs.leadY);
                    // 0x3bcb8: the lead point follows with 1/10 of the distance per tick
                    if (hs.leadValid) {
                        if (leadSmooth.x > 1e8f) leadSmooth = {hs.leadX, hs.leadY, 0};
                        float k = std::min(1.f, dt * 6.f);
                        leadSmooth.x += (hs.leadX - leadSmooth.x) * k; leadSmooth.y += (hs.leadY - leadSmooth.y) * k;
                        hs.leadX = leadSmooth.x; hs.leadY = leadSmooth.y;
                    }
                    break;
                }
            }
            if (!hs.leadValid) leadSmooth = {1e9f, 0, 0};
            hud2d.build(hud, hs, w, h);
            const uint8_t yellow[4] = {255, 220, 90, 240};
            // 0x41d78: the ticker runs right to left at 1 pixel per tick in the strip x 6..633, y 459 (17 high) and
            // starts again once the whole text has left the strip
            if (!tickerText.empty()) {
                if (tickerStart < 0) tickerStart = simTime;   // (no simulation step yet)
                const float tw = text.width(text.small, tickerText);
                float el = (simTime - tickerStart) * 60.f;
                if (el > tw + 627.f) { tickerStart = simTime; el = 0; }
                const uint8_t tick[4] = {200, 240, 210, 255};
                text.drawClipped(hud, text.small, tickerText, 6.f + 627.f - el, 460.f, tick, 6.f, 633.f);
            }
            if (combat.incomingMissile() && int(simTime * 4) % 2 == 0) { const std::string im = ingameText.get(13); const uint8_t red2[4] = {255, 80, 60, 255}; text.draw(hud, text.big, im, 320.f - text.width(text.big, im) / 2, 120.f, red2); }
            if (outsideTicks > 180.f) {
                std::string wmsg = ingameText.get(0) + "  " + std::to_string(int((780.f - outsideTicks) / 60.f) + 1);
                const uint8_t red[4] = {255, 80, 60, 255};
                text.draw(hud, text.big, wmsg, 320.f - text.width(text.big, wmsg) / 2, 150.f, red);
            }
            if (netPlay && !endScreen) {   // network game: scoreboard (name, kills, shield bar), time left, messages
                static const uint8_t kCol[4][4] = {{90, 150, 255, 255}, {255, 90, 80, 255}, {255, 220, 70, 255}, {90, 220, 100, 255}};
                const float sx = float(w) / 640.f, sy = float(h) / 480.f;
                float y = 96.f;
                for (const auto& q : netGame.players) {
                    if (!q.active) continue;
                    const uint8_t* c = kCol[q.color & 3];
                    char line[64]; std::snprintf(line, sizeof line, "%s %d", q.name.c_str(), q.kills);
                    text.draw(hud, text.small, line, 10.f, y, c);
                    const float bw = 70.f * std::clamp(q.shield / NetGame::kMaxShield, 0.f, 1.f);
                    hud.push_back({10.f * sx, (y + 15.f) * sy, (10.f + 70.f) * sx, (y + 18.f) * sy, {30, 30, 30, 160}});
                    if (bw > 0) hud.push_back({10.f * sx, (y + 15.f) * sy, (10.f + bw) * sx, (y + 18.f) * sy, {c[0], c[1], c[2], 220}});
                    y += 24.f;
                }
                if (netGame.timeLimit() > 0) {
                    char tb[64]; long left = long(netGame.timeLeft());
                    std::snprintf(tb, sizeof tb, ingameText.get(80).c_str(), left / 60, left % 60);
                    text.draw(hud, text.small, tb, 320.f - text.width(text.small, tb) / 2, 46.f, yellow);
                }
                if (chatOpen) { const std::string cl = "> " + lang::toFont(chatText) + "_"; text.draw(hud, text.small, cl, 20.f, 400.f, yellow); }
                float my = 380.f;
                for (auto it = netMsgs.rbegin(); it != netMsgs.rend(); ++it) {
                    if (it->time <= 0) continue;
                    text.draw(hud, text.small, it->text, 320.f - text.width(text.small, it->text) / 2, my, yellow);
                    my -= 15.f;
                }
            }
            if (askQuit) { const std::string q = ingameText.get(4); text.draw(hud, text.big, q, 320.f - text.width(text.big, q) / 2, 240.f, yellow); }
            if (pickupMsg.time > 0) text.draw(hud, text.small, pickupMsg.text, 320.f - text.width(text.small, pickupMsg.text) / 2, 354.f, yellow);
            if (banner.time > 0) text.draw(hud, text.big, banner.text, 320.f - text.width(text.big, banner.text) / 2, 200.f, yellow);
            if (bonusLeft > 0 && !endScreen) {
                char bb[64]; std::snprintf(bb, sizeof bb, ingameText.get(82).c_str(), long(bonusLeft) / 60, long(bonusLeft) % 60);
                text.draw(hud, text.big, bb, 320.f - text.width(text.big, bb) / 2, 235.f, yellow);
            }
            if (deathTimer > 0 && !crashing) text.draw(hud, text.big, lang::tr("SIOUX DESTROYED"), 320.f - text.width(text.big, lang::tr("SIOUX DESTROYED")) / 2, 230.f, yellow);
        }
        if (endScreen && netPlay) {   // network game over: GAME OVER and the results (GFX 228 RESULTS, 250 Kills, 251 Defeats)
            float k = std::min(1.f, endT / 0.8f);
            float bw = 460.f * k, bh = 200.f * k, sx = float(w) / 640.f, sy = float(h) / 480.f;
            hud.push_back({(320.f - bw / 2) * sx, (240.f - bh / 2) * sy, (320.f + bw / 2) * sx, (240.f + bh / 2) * sy, {0, 0, 0, 200}});
            const uint8_t col[4] = {255, 220, 90, 255};
            if (k >= 1.f) {
                const std::string go = ingameText.get(199);
                text.draw(hud, text.big, go, 320.f - text.width(text.big, go) / 2, 152.f, col);
                std::vector<int> order;
                for (int i = 0; i < NetGame::kMaxPlayers; i++) if (netGame.players[i].active) order.push_back(i);
                std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
                    const NetPlayer &pa = netGame.players[a], &pb = netGame.players[b];
                    return pa.kills != pb.kills ? pa.kills > pb.kills : pa.defeats < pb.defeats; });
                float y = 195.f;
                const std::string hk = lang::tr("Kills"), hd = lang::tr("Defeats");
                text.draw(hud, text.small, hk, 380.f - text.width(text.small, hk) / 2, y, col);
                text.draw(hud, text.small, hd, 480.f - text.width(text.small, hd) / 2, y, col);
                y += 20.f;
                for (int i : order) {
                    const NetPlayer& q = netGame.players[i];
                    char n1[16], n2[16];
                    std::snprintf(n1, sizeof n1, "%d", q.kills); std::snprintf(n2, sizeof n2, "%d", q.defeats);
                    text.draw(hud, text.small, q.name, 140.f, y, col);
                    text.draw(hud, text.small, n1, 380.f - text.width(text.small, n1) / 2, y, col);
                    text.draw(hud, text.small, n2, 480.f - text.width(text.small, n2) / 2, y, col);
                    y += 18.f;
                }
                const std::string l4 = ingameText.get(1);
                if (int(endT * 2) % 2 == 0) text.draw(hud, text.small, l4, 320.f - text.width(text.small, l4) / 2, 318.f, col);
            }
        } else if (endScreen) {
            // level-end screen (0x354b4): a box opens in the middle, then the operation summary
            // INGAME.CHR 9 NEXT OPERATION AREA REACHED, 80 TIME, 81 SCORE, 7 PRESS F12 FOR NEXT MISSION
            float k = std::min(1.f, endT / 0.8f);
            float bw = 460.f * k, bh = 170.f * k, sx = float(w) / 640.f, sy = float(h) / 480.f;
            hud.push_back({(320.f - bw / 2) * sx, (240.f - bh / 2) * sy, (320.f + bw / 2) * sx, (240.f + bh / 2) * sy, {0, 0, 0, 200}});
            const uint8_t col[4] = {255, 220, 90, 255};
            if (k >= 1.f) {
                char buf[96];
                auto fmt = [&](int id, long a, long b) { std::string f = ingameText.get(id); std::snprintf(buf, sizeof buf, f.c_str(), a, b); return std::string(buf); };
                long mins = long(playTicks / 3600.f), secs = long(playTicks / 60.f) % 60;
                std::string l1 = ingameText.get(9), l2 = fmt(80, mins, secs), l3 = fmt(81, long(combat.score), 0), l4 = ingameText.get(7);
                text.draw(hud, text.big, l1, 320.f - text.width(text.big, l1) / 2, 175.f, col);
                text.draw(hud, text.big, l2, 320.f - text.width(text.big, l2) / 2, 215.f, col);
                text.draw(hud, text.big, l3, 320.f - text.width(text.big, l3) / 2, 245.f, col);
                if (bonusLeft > 0) { std::snprintf(buf, sizeof buf, ingameText.get(82).c_str(), long(bonusLeft) / 60, long(bonusLeft) % 60); text.draw(hud, text.small, buf, 320.f - text.width(text.small, buf) / 2, 272.f, col); }
                if (int(endT * 2) % 2 == 0) text.draw(hud, text.small, l4, 320.f - text.width(text.small, l4) / 2, 290.f, col);
            }
        }
        static float fpsAcc = 0, fpsShown = 0; static int fpsFrames = 0;
        fpsAcc += dt; fpsFrames++;
        if (fpsAcc >= 0.5f) { fpsShown = float(fpsFrames) / fpsAcc; fpsAcc = 0; fpsFrames = 0; }
        if (!hud.empty()) r.drawHud(hud, w, h);
        osd::draw(r, w, h, dt, opt.showFps && flying && dt > 0 ? fpsShown : -1.f);
        if (opt.benchmark && flying && !briefing.active()) {   // --benchmark: frame times of the flight, from its second second
            static std::vector<double> times; static Uint64 last = 0; static double spent = 0;
            const Uint64 now = SDL_GetPerformanceCounter();
            if (last) { const double ft = double(now - last) / double(SDL_GetPerformanceFrequency()); spent += ft; if (spent > 1.0) times.push_back(ft); }
            last = now;
            if (spent > 1.0 + opt.benchSeconds && !times.empty()) {
                double sum = 0; for (double t : times) sum += t;
                std::vector<double> st = times; std::sort(st.begin(), st.end(), std::greater<double>());
                const size_t k = std::max<size_t>(1, st.size() / 100); double worst = 0; for (size_t i = 0; i < k; i++) worst += st[i];
                const double avg = double(times.size()) / sum, low = double(k) / worst;
                char line[300];
                std::snprintf(line, sizeof line, "%s: %.0f FPS, %s: %.0f FPS  (%dx%d, HD %s, %s %d%%, %s %d)", lang::trUtf8("average").c_str(), avg,
                              lang::trUtf8("slowest 1%").c_str(), low, w, h, opt.settings.hdTextures ? "on" : "off", lang::trUtf8("View distance").c_str(),
                              opt.settings.viewDistance, "detail", opt.settings.viewRange);
                std::printf("BENCHMARK %.1f %.1f %s\n", avg, low, line);
                std::string out = std::getenv("XA_BENCHOUT") ? std::getenv("XA_BENCHOUT") : "";
                if (out.empty()) if (char* b = appBasePath()) { out = std::string(b) + "benchmark.txt"; SDL_free(b); }
                if (FILE* bf = std::fopen(out.c_str(), std::getenv("XA_BENCHOUT") ? "w" : "a")) {
                    if (std::getenv("XA_BENCHOUT")) std::fprintf(bf, "%.2f %.2f\n", avg, low); else std::fprintf(bf, "%s\n", line);   // --tune reads the numbers
                    std::fclose(bf);
                }
                running = false;
            }
        }
        banner.time -= dt; goalBanner.time -= dt; pickupMsg.time -= dt;
        for (auto& m : netMsgs) m.time -= dt;

        titleTimer += dt;
        if (titleTimer > 0.25f && flying) {
            titleTimer = 0;
            char title[200];
            float g = coll.groundBelow(heli.pos + Vec3{0, 0, 1});
            char tl[32] = "";
            if (timerShown) { int left = int(missionTimer); std::snprintf(tl, sizeof tl, "  time %d:%02d", left / 60, left % 60); }
            // position is in the screenshot file name (F12), FPS is on the HUD (F10)
            std::snprintf(title, sizeof title, "OpenAssault - %s %s  enemies %d  shield %.0f%%  score %d  rockets %d%s  alt %.0f",
                          mission.file.c_str(), missionStatus.c_str(), enemies.activeCount(), combat.arms.shield / Combat::kMaxShield * 100.f,
                          combat.score, combat.arms.rockets, tl, g > -1e8f ? heli.pos.z - heli.clearance - g : 0.f);
            SDL_SetWindowTitle(win, title);
        }

        if (takeShot || (!opt.shot.empty() && !(endScreen && endT < 1.5f))) {
            std::vector<uint8_t> px(size_t(w) * h * 4);
            gl::PixelStorei(gl::PACK_ALIGNMENT, 1);
            gl::ReadPixels(0, 0, w, h, gl::RGBA, gl::UNSIGNED_BYTE, px.data());
            SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ABGR8888);
            for (int y = 0; y < h; y++) std::memcpy((uint8_t*)s->pixels + y * s->pitch, &px[size_t(h - 1 - y) * w * 4], size_t(w) * 4);
            std::string name = opt.shot;
            if (name.empty()) {   // F12: <game folder>/screenshots/openassault_<n>[_L<level>M<mission>_x_y_z_yaw_pitch_roll].bmp (next free number, position while flying)
                std::string dir = "screenshots";
                if (char* b = appBasePath()) { dir = std::string(b) + "screenshots"; SDL_free(b); }
                std::error_code ec; std::filesystem::create_directories(dir, ec);
                char pos[96] = "";
                if (flying) {   // _L<level>M<mission>_x_y_z_yaw_pitch_roll (mission from MISS_<nn>.SCR)
                    std::string mn; for (char c : mission.file) if (c >= '0' && c <= '9') mn += c;
                    std::snprintf(pos, sizeof pos, "_L%dM%s_%.1f_%.1f_%.1f_%.3f_%.3f_%.3f", opt.level, mn.empty() ? "0" : mn.c_str(), heli.pos.x, heli.pos.y, heli.pos.z, heli.yaw, heli.tiltPitch, heli.tiltRoll);
                }
                auto used = [&](int n) {   // number already taken by any file (with or without a position suffix)
                    std::string pre = "openassault_" + std::to_string(n);
                    for (auto& f : std::filesystem::directory_iterator(dir, ec)) {
                        std::string fn = f.path().filename().string();
                        if (fn.rfind(pre, 0) == 0 && (fn[pre.size()] == '.' || fn[pre.size()] == '_')) return true;
                    }
                    return false;
                };
                while (used(shotIndex)) shotIndex++;
                name = dir + "/openassault_" + std::to_string(shotIndex++) + pos + ".bmp";
            }
            SDL_SaveBMP(s, name.c_str()); SDL_FreeSurface(s);
            if (flying) std::printf("Saved %s (heli %.1f,%.1f,%.1f yaw %.2f landed %d score %d kills %d rockets %d shield %.0f enemies %d %s)\n", name.c_str(), heli.pos.x, heli.pos.y, heli.pos.z, heli.yaw, int(heli.landed), combat.score, combat.kills, combat.arms.rockets, combat.arms.shield, enemies.activeCount(), mission.file.c_str());
            else std::printf("Saved %s (camera %.1f,%.1f,%.1f,%.1f,%.1f)\n", name.c_str(), eye.x, eye.y, eye.z, yaw, pitch);
            if (!opt.shot.empty() || quitAfterShot) running = false;
        }
        // F11: the next 120 frames (every frame, shrunk to at most 1280 wide) go to screenshots/rec_<n>/ as
        // f<frame>_L<level>M<mission>_x_y_z_yaw.bmp: for flicker and other things that a single picture cannot show
        if (startRec && recLeft <= 0) {
            std::string dir = "screenshots";
            if (char* b = appBasePath()) { dir = std::string(b) + "screenshots"; SDL_free(b); }
            std::error_code ec; int n = 0;
            do { recDir = dir + "/rec_" + std::to_string(n++); } while (std::filesystem::exists(recDir, ec));
            std::filesystem::create_directories(recDir, ec);
            recLeft = 120; recIndex = 0;
            std::printf("Recording 120 frames to %s\n", recDir.c_str());
        }
        if (recLeft > 0) {
            std::vector<uint8_t> px(size_t(w) * h * 4);
            gl::PixelStorei(gl::PACK_ALIGNMENT, 1);
            gl::ReadPixels(0, 0, w, h, gl::RGBA, gl::UNSIGNED_BYTE, px.data());
            const int f = std::max(1, (w + 1279) / 1280), ow = w / f, oh = h / f;
            SDL_Surface* rs = SDL_CreateRGBSurfaceWithFormat(0, ow, oh, 24, SDL_PIXELFORMAT_BGR24);
            for (int y = 0; y < oh; y++) {
                uint8_t* d = (uint8_t*)rs->pixels + y * rs->pitch;
                for (int x = 0; x < ow; x++) {
                    int sum[3] = {0, 0, 0};
                    for (int dy = 0; dy < f; dy++) for (int dx = 0; dx < f; dx++) {
                        const uint8_t* q = &px[(size_t(h - 1 - (y * f + dy)) * w + size_t(x * f + dx)) * 4];
                        sum[0] += q[0]; sum[1] += q[1]; sum[2] += q[2];
                    }
                    d[x * 3] = uint8_t(sum[2] / (f * f)); d[x * 3 + 1] = uint8_t(sum[1] / (f * f)); d[x * 3 + 2] = uint8_t(sum[0] / (f * f));
                }
            }
            std::string mn; for (char c : mission.file) if (c >= '0' && c <= '9') mn += c;
            char nm[200];
            std::snprintf(nm, sizeof nm, "/f%03d_L%dM%s_%.1f_%.1f_%.1f_%.3f.bmp", recIndex++, opt.level, mn.empty() ? "0" : mn.c_str(), heli.pos.x, heli.pos.y, heli.pos.z, heli.yaw);
            SDL_SaveBMP(rs, (recDir + nm).c_str()); SDL_FreeSurface(rs);
            if (--recLeft == 0) std::printf("Recording done: %s\n", recDir.c_str());
        }
        SDL_GL_SwapWindow(win);
    }
    audio.stopMusic();
    if (rotorVoice) audio.stop(rotorVoice);
    enemies.sounds(audio, {}, 0, false);
    if (distortVoice) audio.stop(distortVoice);
    if (speechVoice) audio.stop(speechVoice);
    combat.setGunSound(false);
    SDL_SetRelativeMouseMode(SDL_FALSE);
    opt.lastScore = combat.score + int(bonusLeft * float(combat.scorePercent));
    return exitCode;
}

// The steps of --tune, finest first: what the launcher's "Tune the settings" may change (the Enhanced choices stay the player's).
struct TunePreset { bool hd; int view, detail; };
static const TunePreset kTune[] = {{true, 300, 2}, {true, 200, 2}, {true, 150, 2}, {true, 100, 2}, {false, 100, 2}, {false, 100, 1}, {false, 70, 0}};
static void applyPreset(Settings& s, int k) {
    if (k < 0 || k >= int(std::size(kTune))) return;
    s.hdTextures = kTune[k].hd; s.viewDistance = kTune[k].view; s.viewRange = kTune[k].detail;
}

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
extern "C" int launcher_main(int argc, char** argv);

// --tune FPS: every step as its own short benchmark (a fresh process: HD textures are loaded at the start), the finest whose
// average holds the target and whose slowest 1% holds three quarters of it is saved; tune.txt says which (the launcher shows it)
static int runTune(const Options& opt, const char* self) {
    std::string base = ".";
    if (char* b = appBasePath()) { base = b; SDL_free(b); }
    int chosen = -1; double chosenFps = 0, bestFps = 0; int best = int(std::size(kTune)) - 1;
    for (int k = 0; k < int(std::size(kTune)) && chosen < 0; k++) {
        const std::string out = base + "tune_step.txt";
        std::remove(out.c_str());
        std::string cmd = "\"" + std::string(self) + "\" --benchmark --bench-secs 8 --preset " + std::to_string(k) + " --game \"" + opt.game + "\"";
        SetEnvironmentVariableA("XA_BENCHOUT", out.c_str());
        STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
        std::vector<char> c(cmd.begin(), cmd.end()); c.push_back(0);
        if (!CreateProcessA(self, c.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) break;
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
        double avg = 0, low = 0;
        if (FILE* f = std::fopen(out.c_str(), "r")) { if (std::fscanf(f, "%lf %lf", &avg, &low) != 2) avg = 0; std::fclose(f); }
        std::remove(out.c_str());
        std::printf("tune step %d: %.1f FPS (1%% %.1f)\n", k, avg, low);
        if (avg >= opt.tuneFps && low >= opt.tuneFps * 0.75) { chosen = k; chosenFps = avg; }
        if (avg > bestFps) { bestFps = avg; best = k; }
    }
    SetEnvironmentVariableA("XA_BENCHOUT", nullptr);
    const int k = chosen >= 0 ? chosen : best;
    Settings st = profile::loadSettings();
    applyPreset(st, k);
    profile::saveSettings(st);
    if (char* b = appBasePath()) { lang::init(b); SDL_free(b); }
    lang::set(st.language.empty() ? "EN" : st.language);
    const char* detail[] = {"low", "medium", "high"};
    if (FILE* f = std::fopen((base + "tune.txt").c_str(), "w")) {
        std::fprintf(f, "%d %s %s, %s %d%%, %s (%.0f FPS)\n", chosen >= 0 ? 1 : 0, lang::trUtf8("HD textures").c_str(), kTune[k].hd ? "on" : "off",
                     lang::trUtf8("View distance").c_str(), kTune[k].view, detail[kTune[k].detail], chosen >= 0 ? chosenFps : bestFps);
        std::fclose(f);
    }
    return 0;
}
#endif

// "" in the settings: the system's language when the game has a translation for it, else English
static std::string systemLanguage() {
    std::string code = "EN";
    if (SDL_Locale* loc = SDL_GetPreferredLocales()) {
        if (loc[0].language) { code = loc[0].language; for (auto& c : code) c = char(std::toupper(static_cast<unsigned char>(c))); }
        SDL_free(loc);
    }
    const auto v = lang::available();
    return std::find(v.begin(), v.end(), code) != v.end() ? code : "EN";
}

int main(int argc, char** argv) {
#ifdef _WIN32
    // Started without arguments (or with --launcher): the launcher window. The exe is a window program; console output goes
    // to a pipe when one is given (tests), else to the console it was started from.
    if (argc == 1 || (argc >= 2 && std::strcmp(argv[1], "--launcher") == 0)) return launcher_main(argc, argv);
    {
        HANDLE so = GetStdHandle(STD_OUTPUT_HANDLE);
        if ((so == nullptr || so == INVALID_HANDLE_VALUE) && AttachConsole(ATTACH_PARENT_PROCESS)) {
            if (!std::freopen("CONOUT$", "w", stdout)) {}
            if (!std::freopen("CONOUT$", "w", stderr)) {}
        }
    }
#endif
    if (const char* lf = std::getenv("XA_LOG")) { if (!std::freopen(lf, "w", stdout)) {} }      // Android: the console output as a file
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    Options opt;
    if (!parseArgs(argc, argv, opt)) return 1;
#ifdef _WIN32
    if (opt.tuneFps > 0) {
        if (opt.game == ".") if (char* b = appBasePath()) { opt.game = b; SDL_free(b); }
        return runTune(opt, argv[0]);
    }
#endif
    if (std::getenv("XA_PROTOTEST")) {   // testing: a State packet survives the trip through a socket (milestone 3)
        net::UdpSocket a, b;
        if (!a.open(0) || !b.open(0)) { std::printf("open failed\n"); return 1; }
        net::Writer w; w.f32(-1234.5f); w.f32(77.25f); w.u16(9900); w.str("Viper");
        net::Header h; h.type = net::MsgType::State; h.slot = 2; h.seq = 4242;
        const auto pkt = net::encode(h, w.bytes());
        a.send({0x7f000001, b.localPort()}, pkt.data(), pkt.size());
        net::Address from; std::vector<uint8_t> got; bool gotIt = false;
        for (int i = 0; i < 200 && !gotIt; i++) { gotIt = b.receive(from, got); if (!gotIt) SDL_Delay(5); }
        net::Header rh; net::Reader rd(nullptr, 0);
        bool okDec = gotIt && net::decode(got.data(), got.size(), rh, rd);
        const float x = okDec ? rd.f32() : 0, z = okDec ? rd.f32() : 0; const uint16_t sh = okDec ? rd.u16() : 0; const std::string nm = okDec ? rd.str() : "";
        const bool same = okDec && rh.type == net::MsgType::State && rh.slot == 2 && rh.seq == 4242 && x == -1234.5f && z == 77.25f && sh == 9900 && nm == "Viper" && rd.ok();
        std::printf("PROTO test: %s (type %d, slot %u, seq %u, x %.1f, shield %u, name %s)\n", same ? "ok" : "FAIL", int(rh.type), rh.slot, rh.seq, x, sh, nm.c_str());
        return same ? 0 : 1;
    }
    if (std::getenv("XA_UDPTEST")) {   // testing: two sockets on this machine exchange one datagram (milestone 3)
        net::UdpSocket a, b;
        if (!a.open(0) || !b.open(0)) { std::printf("UDP open failed: %s\n", a.error().c_str()); return 1; }
        const char msg[] = "openassault-hello";
        net::Address to{0x7f000001, b.localPort()};
        bool sent = a.send(to, msg, sizeof msg);
        net::Address from; std::vector<uint8_t> got; bool gotIt = false;
        for (int i = 0; i < 200 && !gotIt; i++) { gotIt = b.receive(from, got); if (!gotIt) SDL_Delay(5); }
        const bool same = gotIt && got.size() == sizeof msg && std::memcmp(got.data(), msg, sizeof msg) == 0;
        std::printf("UDP test: sent %s from %s to %s, received %s from %s (%s)\n", sent ? "ok" : "FAIL", net::formatAddress({0x7f000001, a.localPort()}).c_str(),
                    net::formatAddress(to).c_str(), gotIt ? "ok" : "nothing", gotIt ? net::formatAddress(from).c_str() : "-", same ? "content matches" : "CONTENT DIFFERS");
        return same ? 0 : 1;
    }
    char lv[32]; std::snprintf(lv, sizeof lv, "DATA\\LEVEL%02d", opt.level);
    // Default: search the working directory and the executable's folder plus its parents.
    if (opt.game == "." && !GameFS(".").resolve(lv)) {
        if (char* base = appBasePath()) {
            std::string dir = base; SDL_free(base);
            for (int up = 0; up < 4; up++) {
                if (GameFS(dir).resolve(lv)) { opt.game = dir; break; }
                while (!dir.empty() && (dir.back() == '/' || dir.back() == '\\')) dir.pop_back();
                size_t cut = dir.find_last_of("/\\");
                if (cut == std::string::npos) break;
                dir = dir.substr(0, cut + 1);
            }
        }
    }
    GameFS fs(opt.game);
    if (!fs.resolve(lv)) return fatal("Game data not found: %s\\%s\nPut openassault.exe into the game folder or use --game <folder>.", opt.game.c_str(), lv);

    if (const char* dd = std::getenv("XA_DUMPDAT")) {          // testing: XA_DUMPDAT=DATA\MENU\GFX\X.DAT -> /tmp/dump.tga
        const char* out = std::getenv("XA_DUMPOUT") ? std::getenv("XA_DUMPOUT") : "/tmp/dump.tga";   // (tools/launcher_art.py: the title picture)
        Font f; if (f.load(fs, dd)) { writeTga(out, f.texW, f.texH, f.rgba); std::printf("%dx%d\n", f.texW, f.texH); }
        return 0;
    }
    if (!opt.exportLang.empty()) {
        std::string exeDir = ".";
        if (char* base = appBasePath()) { exeDir = base; SDL_free(base); lang::init(exeDir); }
        std::string msg;
        bool ok = lang::exportTemplate(opt.exportLang, exeDir, [&](const std::string& rel, std::string& text) {
            std::string p = rel;
            for (auto& c : p) if (c == '/') c = '\\';
            std::vector<uint8_t> raw;
            if (!fs.read(p, raw)) return false;
            text = decodeText(raw);
            return true;
        }, msg);
        std::printf("%s\n", msg.c_str());
        if (!std::getenv("XA_NOBOX"))                               // testing: XA_NOBOX=1 skips the message box
            SDL_ShowSimpleMessageBox(ok ? SDL_MESSAGEBOX_INFORMATION : SDL_MESSAGEBOX_ERROR, "OpenAssault", msg.c_str(), nullptr);
        return ok ? 0 : 1;
    }
    if (!opt.extract.empty()) {
        // every 256x256 page of the six levels as <hash>.png (the HDTEX name; pages shared by levels once),
        // transparent where the colour key is, plus INDEX.TXT: hash, levels, original page names
        std::error_code ec;
        std::filesystem::create_directories(opt.extract, ec);
        std::map<std::string, std::pair<std::string, std::string>> index;   // hash -> levels, names
        std::vector<uint8_t> rgba;
        int written = 0;
        for (int l = 1; l <= 6; l++) {
            char dir[32]; std::snprintf(dir, sizeof dir, "DATA\\LEVEL%02d", l);
            TextureLib tex;
            if (!tex.load(fs, dir)) continue;
            for (const auto& p : tex.pages()) {
                if (p.rgb565.empty() || p.width != 256 || p.height != 256) continue;
                std::string h = pageFileName(p);
                auto& e = index[h];
                if (e.first.empty()) {
                    rgb565ToRgba(p.rgb565, rgba, true);
                    written += writePng(opt.extract + "/" + h + ".png", p.width, p.height, rgba);
                }
                std::string ls = std::to_string(l);
                if (e.first.find(ls) == std::string::npos) e.first += (e.first.empty() ? "" : ",") + ls;
                if ((" " + e.second + " ").find(" " + p.name + " ") == std::string::npos) e.second += (e.second.empty() ? "" : " ") + p.name;
            }
        }
        if (FILE* f = std::fopen((opt.extract + "/INDEX.TXT").c_str(), "w")) {
            std::fprintf(f, "# OpenAssault textures: <hash>.png  levels  original page names\n"
                            "# Edit a picture (any size, alpha = transparency) and put it into HDTEX\\ in the game folder\n"
                            "# under the same name (.png .jpg .tga .bmp; a .png wins over the pack's .jpg). It is used in\n"
                            "# every level that has the page, only while Options > HD textures is on.\n");
            for (const auto& [h, e] : index) std::fprintf(f, "%s  %s  %s\n", h.c_str(), e.first.c_str(), e.second.c_str());
            std::fclose(f);
        }
        char msg[512];
        std::snprintf(msg, sizeof msg, "%d textures written to %s (see INDEX.TXT).\nEdited or upscaled copies go into HDTEX\\ (used with HD textures on).", written, opt.extract.c_str());
        std::printf("%s\n", msg);
        if (!std::getenv("XA_NOBOX")) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "OpenAssault", msg, nullptr);
        return 0;
    }
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return fatal("SDL init failed: %s", SDL_GetError());
    pad::init();
    { Settings st = profile::loadSettings(); pad::setRumbleScale(st.rumble * 0.5f); }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
#if defined(__ANDROID__)
    gl::es = true;
#else
    gl::es = std::getenv("XA_GLES") != nullptr;                      // testing: the phone version's renderer on a PC
#endif
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, gl::es ? 0 : 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, gl::es ? SDL_GL_CONTEXT_PROFILE_ES : SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    opt.settings = profile::loadSettings();
    if (char* base = appBasePath()) { lang::init(base); SDL_free(base); }
    if (const char* l = std::getenv("XA_LANG")) opt.settings.language = l;     // testing: XA_LANG=EN / HU
    lang::set(opt.settings.language.empty() ? systemLanguage() : opt.settings.language);
    if (opt.preset >= 0) applyPreset(opt.settings, opt.preset);       // --tune's steps; not saved (nothing is saved without the menu)
    opt.showFps = opt.showFps || opt.settings.fps;
    if (opt.netExtrasArg >= 0) opt.settings.netExtras = opt.netExtrasArg;
    if (opt.netBotVehArg >= 0) opt.settings.netBotVehicle = opt.netBotVehArg;
    if (opt.netCollideArg >= 0) opt.settings.netCollide = opt.netCollideArg != 0;
    Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
    if (!opt.sizeGiven) { opt.width = opt.settings.windowW; opt.height = opt.settings.windowH; }
    if (opt.fullscreen) opt.settings.fullscreen = true;
#ifdef __ANDROID__
    opt.settings.fullscreen = true; opt.settings.fullW = opt.settings.fullH = 0;   // always: hides the status and navigation bars
#endif
    if (opt.settings.fullscreen && opt.shot.empty()) flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    if (!opt.shot.empty() || std::getenv("XA_HIDDEN")) flags |= SDL_WINDOW_HIDDEN;   // (testing: XA_HIDDEN=1, e.g. the benchmark)
    SDL_Window* win = SDL_CreateWindow("OpenAssault", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, opt.width, opt.height, flags);
    if (!win) return fatal("Could not create window: %s", SDL_GetError());
    if (opt.settings.fullscreen && opt.settings.fullW > 0 && opt.shot.empty()) applyVideo(win, opt.settings);   // own fullscreen resolution
    SDL_GLContext ctx = SDL_GL_CreateContext(win);
    if (!ctx) return fatal("OpenGL 3.3 context failed: %s\nUpdate the graphics driver.", SDL_GetError());
    SDL_GL_SetSwapInterval(opt.benchmark ? 0 : 1);                 // the benchmark runs at full speed
    if (!gl::load(SDL_GL_GetProcAddress)) return fatal("Failed to load OpenGL 3.3 functions");
    {   // diagnostics: which GPU / depth buffer the driver really gave (written next to the game as gpu.txt)
        int depthBits = 0, samples = 0; SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &depthBits); SDL_GL_GetAttribute(SDL_GL_MULTISAMPLESAMPLES, &samples);
        typedef const unsigned char* (*GetStringFn)(unsigned);
        auto gs = (GetStringFn)SDL_GL_GetProcAddress("glGetString");
        std::string base = "."; if (char* b = appBasePath()) { base = b; SDL_free(b); }
        if (FILE* f = std::fopen((base + "gpu.txt").c_str(), "w")) {
            std::fprintf(f, "renderer: %s\nvendor: %s\nversion: %s\ndepth bits: %d\nmsaa samples: %d\n",
                         gs ? (const char*)gs(0x1F01) : "?", gs ? (const char*)gs(0x1F00) : "?", gs ? (const char*)gs(0x1F02) : "?", depthBits, samples);
            std::fclose(f);
        }
    }

    Audio audio;
    if (!opt.mute && (opt.shot.empty() || std::getenv("XA_AUDIOTEST"))) audio.init(fs);
    bool nextLevel = false;
    SaveGame loaded;
    opt.difficulty = opt.menu ? opt.settings.pilot : opt.difficulty;
    if (std::getenv("XA_SAVETEST")) opt.saving = true;               // testing: save in --level runs too
    if (const char* ls = std::getenv("XA_LOADSAVE")) {                 // testing: XA_LOADSAVE=pilot,level,mission
        int p = 0, l = 1, m = 1;
        if (std::sscanf(ls, "%d,%d,%d", &p, &l, &m) == 3 && profile::read(p, l, m, loaded)) {
            opt.difficulty = p; opt.level = l; opt.mission = loaded.missionFile; opt.carryScore = loaded.score; opt.carryTicks = loaded.playTicks;
            opt.carryArms = loaded.arms; opt.haveArms = true; if (loaded.hasWorld) opt.load = &loaded;
        }
    }
    if ((opt.netHost || !opt.netJoin.empty()) && !netLobby(opt, fs)) { gNet.close(); SDL_Quit(); return 1; }
    for (;;) {
        if (opt.menu && !nextLevel) {
            opt.load = nullptr;
            if (!runMenu(opt, fs, win, audio, loaded)) break;  // sets level/mission/pilot, arms and score (new or loaded game)
            opt.saving = opt.netMap.empty();             // free flight on a network map writes no savegames
        }
        nextLevel = false;
        int rc = runGame(opt, fs, win, audio);
        opt.load = nullptr;
        opt.played = true;
        if (rc == RunQuit) break;
        if (rc == RunNextLevel) {
            // the pilot (difficulty) decides how many operation areas can be played (0x35908)
            if (opt.level < 6 && (!opt.menu || opt.level < profile::areaLimit(opt.difficulty))) {
                opt.level++; opt.mission = "MISS_01.SCR"; nextLevel = true;
                if (opt.saving) {                   // 0x5a44c: the next area is saved as mission 1
                    SaveGame sv; sv.pilot = opt.difficulty; sv.level = opt.level; sv.mission = 1; sv.missionFile = opt.mission;
                    sv.score = opt.carryScore; sv.playTicks = opt.carryTicks; sv.arms = opt.carryArms;
                    profile::write(sv);
                }
                continue;
            }
            if (!opt.menu) break;
            continue;
        }
        if (!opt.menu) break;                       // RunMenu without a menu (test runs)
    }
    gNet.close();
    audio.shutdown();
    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
