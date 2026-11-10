#pragma once
#include "textures.h"
#include <cstdint>
#include <vector>

namespace xa {

// HD texture pack (OpenAssault addition): HDTEX\<hash>.jpg next to DATA, 512x512 per 256x256 texture page,
// made with Real-ESRGAN (realesr-general-x4v3, 4x, then Lanczos down to 2x). <hash> = FNV-1a 64 of the page's
// RGB565 data (lower case hex), so identical pages of different levels share one file. The colour key
// (0x0000, transparent) always comes from the original page.
uint64_t pageHash(const TexturePage& p);
bool hdPackPresent(const GameFS& fs);
// RGBA of one page at `size` (2x = 512): the HD file if there is one, else a smooth upscale of the original
bool hdPage(const GameFS& fs, const TexturePage& p, int size, std::vector<uint8_t>& rgba, bool& fromPack);

} // namespace xa
