#pragma once
#include "../render/renderer.h"
#include <string>

namespace xa::osd {

// Text of the port over the game picture (FPS, short messages) in a real typeface, in window pixels: Segoe UI on Windows
// (GDI), Roboto on Android (the activity's renderText); elsewhere the texts are not drawn. The same look as the launchers.
bool render(const std::string& utf8, int px, std::vector<uint8_t>& rgba, int& w, int& h);   // white text with a dark rim (RGBA)
void show(const std::string& utf8, float seconds = 2.f);   // a short message in the middle at the top
// fps < 0: no counter. Draws the counter at the top right and the message; call once per frame after the game's HUD.
void draw(Renderer& r, int winW, int winH, float dt, float fps);

} // namespace xa::osd
