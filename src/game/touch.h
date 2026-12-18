#pragma once
#include <SDL.h>
#include "profile.h"

namespace xa {

// Touch screen controls (the Android version). The controls are drawn and tracked by the activity's overlay
// (android/app/java/.../TouchPad.java); it reports sticks and buttons here, and the game tells it which set to show.
// Without an overlay (PC) everything reads as released. XA_TOUCH=f,t,d,h (tests) holds the sticks.
namespace touch {
// What is on the screen now: the menus take taps as mouse clicks, a briefing or a result page goes on with a tap.
enum Mode { Menu = 0, Game = 1, Tap = 2, Ask = 3, Tank = 16, Weapon3 = 32 };   // Tank / Weapon3: flags added to Game

void show(int mode);                         // cheap: only a change reaches the overlay
float axis(StickFn f);                       // -1..1, positive = forward, turn left, drift right, up
bool held(Control c);
bool pressed(Control c, const SDL_Event& e); // the button went down in this event
void rumble(float strength, int ms);         // the phone's own vibrator
// The drop-down menu of the activity (PlayMenu.java) changes settings while the game stands: "menu" 1 / 0 opens / closes it,
// the others are the keys of OPENASSAULT.CFG (FPS, MUSICVOLUME, VIEWDISTANCE, ENH_WATER ...). Taken one by one by the game loop.
bool nextSetting(std::string& key, int& value);
bool menuOpen();
}

} // namespace xa
