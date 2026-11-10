#include "textures.h"
#include "visn.h"
#include <sstream>

namespace xa {

bool TextureLib::load(const GameFS& fs, const std::string& levelDir) {
    std::vector<uint8_t> dirRaw, lib;
    if (!fs.read(levelDir + "\\TEXTURES\\TEXTURE.DIR", dirRaw) || !fs.read(levelDir + "\\TEXTURES\\TEXTURE.LIB", lib)) {
        error = "missing TEXTURE.DIR/LIB in " + levelDir; return false;
    }
    std::istringstream in(decodeText(dirRaw));
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ls(line);
        std::string name; int kind, index; long off, size; long stamp;
        if (!(ls >> name >> kind >> index >> off >> size >> stamp)) continue;
        if (index < 0 || off < 0 || size <= 0 || size_t(off + size) > lib.size()) continue;
        if (size_t(index) >= pages_.size()) pages_.resize(size_t(index) + 1);
        TexturePage& p = pages_[size_t(index)];
        p.name = name;
        const uint8_t* d = lib.data() + off;
        if (isVisn(d, size_t(size))) {
            if (!visnDecode(d, size_t(size), p.rgb565, p.width, p.height)) { error = "bad VISN " + name; continue; }
        } else if (size == 256 * 256 * 2) {
            p.width = p.height = 256;
            p.rgb565.resize(256 * 256);
            for (size_t i = 0; i < p.rgb565.size(); i++) p.rgb565[i] = uint16_t(d[2 * i] | (d[2 * i + 1] << 8));
        }
    }
    return !pages_.empty();
}

void rgb565ToRgba(const std::vector<uint16_t>& src, std::vector<uint8_t>& dst, bool colorKey) {
    dst.resize(src.size() * 4);
    for (size_t i = 0; i < src.size(); i++) {
        uint16_t c = src[i];
        int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
        dst[4 * i + 0] = uint8_t((r * 527 + 23) >> 6);
        dst[4 * i + 1] = uint8_t((g * 259 + 33) >> 6);
        dst[4 * i + 2] = uint8_t((b * 527 + 23) >> 6);
        dst[4 * i + 3] = (colorKey && c == 0) ? 0 : 255;
    }
}

bool writeTga(const std::string& path, int w, int h, const std::vector<uint8_t>& rgba) {
    std::vector<uint8_t> f(18 + size_t(w) * h * 4);
    f[2] = 2; f[12] = uint8_t(w); f[13] = uint8_t(w >> 8); f[14] = uint8_t(h); f[15] = uint8_t(h >> 8);
    f[16] = 32; f[17] = 0x28; // top-left origin, 8 alpha bits
    for (size_t i = 0; i < size_t(w) * h; i++) {
        f[18 + 4 * i + 0] = rgba[4 * i + 2]; f[18 + 4 * i + 1] = rgba[4 * i + 1];
        f[18 + 4 * i + 2] = rgba[4 * i + 0]; f[18 + 4 * i + 3] = rgba[4 * i + 3];
    }
    return writeFile(path, f.data(), f.size());
}

} // namespace xa
