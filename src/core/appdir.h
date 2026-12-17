#pragma once
#include <SDL.h>
#include <cstdlib>

namespace xa {

// The folder the program's own files live in (lang/, SAVEGAME/, screenshots/), like SDL_GetBasePath (SDL_free the
// result). An Android app has no folder next to its executable: the activity names one in XA_BASE.
inline char* appBasePath() {
    if (const char* e = std::getenv("XA_BASE")) return SDL_strdup(e);
    return SDL_GetBasePath();
}

} // namespace xa
