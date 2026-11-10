#include "font.h"
#include <algorithm>
#include <sstream>

namespace xa {

bool Font::load(const GameFS& fs, const std::string& path) {
    std::vector<uint8_t> f;
    if (!fs.read(path, f) || f.size() < 18 || f[2] != 2) return false;
    texW = f[12] | (f[13] << 8); texH = f[14] | (f[15] << 8);
    int bpp = f[16] / 8;
    size_t off = 18 + f[0];
    if ((bpp != 2 && bpp != 3) || f.size() < off + size_t(texW) * texH * bpp) return false;
    bool topDown = (f[17] & 0x20) != 0;
    rgba.assign(size_t(texW) * texH * 4, 0);
    for (int y = 0; y < texH; y++) {
        int sy = topDown ? y : texH - 1 - y;
        for (int xx = 0; xx < texW; xx++) {
            const uint8_t* s = &f[off + (size_t(sy) * texW + xx) * bpp];
            int r, g, b;
            if (bpp == 3) { b = s[0]; g = s[1]; r = s[2]; }
            else { int v = s[0] | (s[1] << 8); r = ((v >> 10) & 31) * 255 / 31; g = ((v >> 5) & 31) * 255 / 31; b = (v & 31) * 255 / 31; }
            uint8_t* d = &rgba[(size_t(y) * texW + xx) * 4];
            bool key = r > 240 && g < 16 && b > 240;
            d[0] = uint8_t(r); d[1] = uint8_t(g); d[2] = uint8_t(b); d[3] = key ? 0 : 255;
        }
    }
    cellW = texW / 256;
    // unused character cells are filled with yellow; clear them so that linear filtering at the
    // edge of a neighbouring glyph (e.g. 'a' next to the yellow '`' cell) does not show a line
    for (int c = 0; c < 256 && cellW > 0; c++) {
        int yellow = 0, opaque = 0;
        for (int y = 0; y < texH; y++)
            for (int xx = 0; xx < cellW; xx++) {
                const uint8_t* d = &rgba[(size_t(y) * texW + size_t(c * cellW + xx)) * 4];
                if (!d[3]) continue;
                opaque++;
                if (d[0] > 150 && d[1] > 150 && d[2] < 100) yellow++;
            }
        if (opaque > 0 && yellow * 2 > opaque)
            for (int y = 0; y < texH; y++)
                for (int xx = 0; xx < cellW; xx++) rgba[(size_t(y) * texW + size_t(c * cellW + xx)) * 4 + 3] = 0;
    }
    for (int c = 0; c < 256; c++) {
        x[c] = c * cellW;
        int last = -1;
        for (int xx = 0; xx < cellW; xx++)
            for (int y = 0; y < texH; y++)
                if (rgba[(size_t(y) * texW + x[c] + xx) * 4 + 3]) { last = xx; break; }
        w[c] = last + 1;
    }
    w[' '] = std::max(2, cellW / 2);
    return true;
}

int Font::textWidth(const std::string& s, int spacing) const {
    int t = 0;
    for (unsigned char c : s) t += w[c] + spacing;
    return t;
}

bool TextDB::load(const GameFS& fs, const std::string& path) {
    std::vector<uint8_t> raw;
    if (!fs.read(path, raw)) return false;
    std::string t = decodeText(raw);
    // drop commented lines
    std::string clean; std::istringstream in(t); std::string line;
    while (std::getline(in, line)) {
        size_t p = line.find_first_not_of(" \t");
        if (p != std::string::npos && line[p] == ';') continue;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        clean += line + "\n";
    }
    size_t i = 0;
    while ((i = clean.find('[', i)) != std::string::npos) {
        size_t e = clean.find(']', i);
        if (e == std::string::npos) break;
        std::string num = clean.substr(i + 1, e - i - 1);
        bool digits = !num.empty() && std::all_of(num.begin(), num.end(), ::isdigit);
        size_t ob = e + 1;
        if (!digits || ob >= clean.size() || clean[ob] != '{') { i = e; continue; }
        size_t cb = clean.find('}', ob);
        if (cb == std::string::npos) break;
        std::string text = clean.substr(ob + 1, cb - ob - 1);
        for (auto& c : text) if (c == '\n' || c == '\r' || c == '\t') c = ' ';
        entries_.push_back({std::stoi(num), text});
        i = cb;
    }
    return !entries_.empty();
}

const std::string& TextDB::get(int id) const {
    static const std::string empty;
    for (const auto& e : entries_) if (e.first == id) return e.second;
    return empty;
}

} // namespace xa
