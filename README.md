# OpenAssault

A native rewrite of Blue Byte's **Extreme Assault** (1997) for modern Windows and Linux, using OpenGL 3.3.
It does not use DOSBox and does not emulate anything. The program reads the original game data (DATA\LEVELxx) and draws it with its own engine.

## Requirements
The program does not include any game data; you need your own copy of Extreme Assault. These files are needed in the game folder:
- `DATA` – required (levels, models, textures, texts).
- `DATA.SFX` – required (sound effects and speech).
- `MUSIC` – optional. Without it the game runs without music. If present, the game expects the CD tracks of the GOG release as OGG files
  named `track_NN.ogg` (two-digit numbers: `track_02.ogg` … `track_20.ogg`, case does not matter).
  Which track plays on which level is set by the `CDAUDIOTRACKS` line in the game's `INIT.CFG`.
- `HDTEX` – optional, the HD texture pack.

## Status
The 13-step plan and the extras are done. The detailed list, the translation, the testing and the reverse-engineering method are in `CLAUDE.md`; formats and rules are in `docs/FORMATS.md`.

## Running
Put `openassault.exe` in the game folder or in a subfolder (e.g. `D:\ai\visszaforditasok\Extreme Assault\openassault\bin\`).
```
openassault.exe [--level 1..6] [--mission 1..98] [--fullscreen] [--size 1920x1080] [--game <game folder>] [--nomenu]
```
The easiest way on Windows is `OpenAssaultLauncher.exe`: it starts the game with buttons, and there you can set the language, HD textures, fullscreen, window size and fullscreen resolution (Desktop = the desktop resolution).
If you do not touch it, it starts the game by itself after a set delay (10 s by default; the Play button shows the countdown). The Automatic start option can turn this off.
In the game the same settings are under Options → Graphic detail (`OPENASSAULT.CFG`: `WINDOWSIZE=1280x720`, `FULLSCREENSIZE=0x0`); the `--size` switch overrides the window size once. The launcher also creates a new translation template and a texture export, without a command line.
Without parameters the main menu starts (arrows/mouse + Enter); `--level`/`--mission` starts a mission directly.
Texts are shown in English by default (the `lang` folder next to the exe); switch to Hungarian with the Options → Language line.
To make a new translation, `openassault.exe --export-lang DE` writes the original English texts to `lang\DE\` (from the game data); the steps are in `lang\README.TXT`.
Custom HD textures: `openassault.exe --extract <folder>` writes the level textures as PNG (`<hash>.png`, list in `INDEX.TXT`). Put your edited or upscaled picture into the game's `HDTEX\` folder under the same name; it is only loaded when HD textures are on. Any PNG/JPG/TGA/BMP size works; the alpha channel is the transparency.

## Controls
These are the default bindings. Keys, mouse buttons and controller buttons can be changed under Options → Controls (including stick layout and inversion).

| Action | Keyboard | Mouse | Controller |
|---|---|---|---|
| Forward / back | W, Up / S, Down | | left stick up/down, D-pad up/down |
| Turn | Left, Right | horizontal mouse movement | right stick left/right, D-pad left/right |
| Strafe | A / D | | left stick left/right |
| Climb / descend | Space, E / Ctrl, Q | | right stick up/down, RB / LB |
| Boost | Shift | | left stick press (L3) |
| Fire (weapons fire forward) | F | left button | RT |
| Switch weapon | Tab, 1 / 2 / 3 | mouse wheel | Y |
| Guided missile (to the selected target) | R | right button | LT |
| Smart bomb / thunderbolt | B / T | | B / X |
| Select target (two buttons) | G / H | middle button | R3 / L3 (stick press) |
| Cockpit / external view | F2, V | | Back |
| HUD on / off | F4 | | |

- **Mouse:** horizontal movement turns the helicopter, accelerating and slowing down like the controller stick. It does not aim vertically: free aiming is not in the original either; weapons aim at the selected target by themselves within ±13°.
- **External view:** look around: hold Alt (A on the controller) + mouse (right stick); it returns to normal when released. Fixed sides: F3 cycles through them (behind, right, front, left); Alt (or A) + arrow (or D-pad) selects one directly.
- **Menus:** arrows / mouse + Enter, Esc to go back; on the controller the left stick or D-pad moves, A = Enter, B = back. For questions, I or Y (yes), N (no); on the controller A / B.
- **In game:** Esc = abort the mission (asks first); on the controller Start. Space, Esc, Enter or a mouse click (A on the controller) skips the briefing.
- **Other keys:** F1 free camera (WASD, Q/E, right mouse button to look around), F6 view range, F7 / F8 decrease / increase the view distance multiplier, F12 screenshot, Alt+Enter fullscreen / window.

## Building
Windows, one click: `build.bat` (checks the tools, offers to install the missing ones, and puts the finished programs under `dist\OpenAssault\`).
Windows (Visual Studio 2022 or MinGW): `cmake -B build && cmake --build build --config Release`
(SDL2 is downloaded automatically by CMake if it is not installed).
Linux: `sudo apt install libsdl2-dev cmake g++`, then the same commands.
Windows exe on Linux: `cmake -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake -DCMAKE_PREFIX_PATH=<SDL2-mingw>/x86_64-w64-mingw32`.

File format descriptions: `docs/FORMATS.md`.

## Android
An Android build (arm64, Android 8+, OpenGL ES 3.0) lives in `android/`; `py android/tools/build.py` makes the APK with the NDK and the SDK's own tools (no gradle). The APK contains no game data: in the launcher, import your own Extreme Assault folder or a ZIP of it (`DATA`, `DATA.SFX`, `MUSIC`, `HDTEX`, `INIT.CFG`). Touch controls: two floating sticks, a fire button you can drag to aim, rocket, smart bomb, Thunderbolt, next gun, lock target, view and pause; a Bluetooth controller works too. It is a first version, tested on one phone.
