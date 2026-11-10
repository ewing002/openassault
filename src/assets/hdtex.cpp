#include "hdtex.h"
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#include "../../third_party/stb_image.h"
#include <cstdio>
#include <algorithm>

namespace xa {

uint64_t pageHash(const TexturePage& p) {
    uint64_t h = 1469598103934665603ull;
    for (uint16_t v : p.rgb565) { h ^= v & 0xff; h *= 1099511628211ull; h ^= v >> 8; h *= 1099511628211ull; }
    return h;
}

bool hdPackPresent(const GameFS& fs) {
    std::vector<uint8_t> d;
    return fs.read("HDTEX\\HDTEX.TXT", d);
}

bool hdPage(const GameFS& fs, const TexturePage& p, int size, std::vector<uint8_t>& rgba, bool& fromPack) {
    fromPack = false;
    if (p.width != 256 || p.height != 256) return false;
    const int k = size / 256;
    rgba.assign(size_t(size) * size * 4, 0);
    char name[64]; std::snprintf(name, sizeof name, "HDTEX\\%016llx.jpg", (unsigned long long)pageHash(p));
    std::vector<uint8_t> file;
    if (fs.read(name, file)) {
        int w = 0, h = 0, n = 0;
        if (uint8_t* px = stbi_load_from_memory(file.data(), int(file.size()), &w, &h, &n, 4)) {
            if (w == size && h == size) { std::copy(px, px + rgba.size(), rgba.begin()); fromPack = true; }
            stbi_image_free(px);
        }
    }
    std::vector<uint8_t> src; rgb565ToRgba(p.rgb565, src, true);
    if (!fromPack) {                      // bilinear upscale of the original
        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++) {
                float fx = (x + 0.5f) / k - 0.5f, fy = (y + 0.5f) / k - 0.5f;
                int x0 = std::clamp(int(fx), 0, 255), y0 = std::clamp(int(fy), 0, 255);
                int x1 = std::min(x0 + 1, 255), y1 = std::min(y0 + 1, 255);
                float ax = std::clamp(fx - x0, 0.f, 1.f), ay = std::clamp(fy - y0, 0.f, 1.f);
                for (int c = 0; c < 3; c++) {
                    auto s = [&](int xx, int yy) { return float(src[(size_t(yy) * 256 + xx) * 4 + c]); };
                    float v = (s(x0, y0) * (1 - ax) + s(x1, y0) * ax) * (1 - ay) + (s(x0, y1) * (1 - ax) + s(x1, y1) * ax) * ay;
                    rgba[(size_t(y) * size + x) * 4 + c] = uint8_t(v + 0.5f);
                }
            }
    }
    for (int y = 0; y < size; y++)        // colour key from the original page
        for (int x = 0; x < size; x++)
            rgba[(size_t(y) * size + x) * 4 + 3] = src[(size_t(y / k) * 256 + x / k) * 4 + 3];
    return true;
}

} // namespace xa
