#include "lang.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

namespace fs = std::filesystem;

namespace xa::lang {

namespace {
std::string g_code = "EN";
fs::path g_root;                                  // the lang folder
std::map<std::string, std::string> g_port;        // English -> font-coded translation

std::string readFile(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    std::ostringstream s; s << f.rdbuf();
    std::string t = s.str();
    if (t.size() >= 3 && (unsigned char)t[0] == 0xEF && (unsigned char)t[1] == 0xBB && (unsigned char)t[2] == 0xBF) t.erase(0, 3);
    return t;
}

std::string trim(std::string s) {
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.pop_back();
    size_t p = s.find_first_not_of(" \t");
    return p == std::string::npos ? std::string() : s.substr(p);
}

std::string upperAscii(std::string s) { for (auto& c : s) c = char(std::toupper(static_cast<unsigned char>(c))); return s; }

fs::path langDir(const std::string& code) {
    if (g_root.empty()) return {};
    std::error_code ec;
    for (const auto& e : fs::directory_iterator(g_root, ec))
        if (e.is_directory() && upperAscii(e.path().filename().string()) == upperAscii(code)) return e.path();
    return {};
}

// finds a file below dir whatever the case of each component (the game opens DATA\LEVEL01\... paths)
fs::path findCaseless(const fs::path& dir, const std::string& rel) {
    fs::path cur = dir;
    std::string part;
    std::istringstream in(rel);
    std::vector<std::string> parts;
    for (char c : rel) { if (c == '\\' || c == '/') { if (!part.empty()) parts.push_back(part); part.clear(); } else part += c; }
    if (!part.empty()) parts.push_back(part);
    for (const auto& p : parts) {
        std::error_code ec;
        fs::path found;
        for (const auto& e : fs::directory_iterator(cur, ec))
            if (upperAscii(e.path().filename().string()) == upperAscii(p)) { found = e.path(); break; }
        if (found.empty()) return {};
        cur = found;
    }
    return cur;
}

void loadPort() {
    g_port.clear();
    fs::path d = langDir(g_code);
    if (d.empty()) return;
    std::istringstream in(readFile(d / "PORT.TXT"));
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        size_t eq = line.find(" = ");
        if (eq == std::string::npos) continue;
        g_port[trim(line.substr(0, eq))] = toFont(trim(line.substr(eq + 3)));
    }
}
} // namespace

void init(const std::string& exeDir) {
    g_root.clear();
    fs::path base(exeDir);
    for (fs::path p : {base / "lang", base.parent_path() / "lang", base.parent_path().parent_path() / "lang"}) {
        std::error_code ec;
        if (fs::is_directory(p, ec)) { g_root = p; break; }
    }
    loadPort();
}

void set(const std::string& code) {
    g_code = code.empty() ? "EN" : upperAscii(code);
    if (g_code != "EN" && langDir(g_code).empty()) g_code = "EN";
    loadPort();
}

const std::string& code() { return g_code; }

std::vector<std::string> available() {
    std::vector<std::string> v{"EN"};
    std::error_code ec;
    if (!g_root.empty())
        for (const auto& e : fs::directory_iterator(g_root, ec))
            if (e.is_directory() && upperAscii(e.path().filename().string()) != "EN") v.push_back(upperAscii(e.path().filename().string()));
    std::sort(v.begin() + 1, v.end());
    return v;
}

std::string displayName(const std::string& code) {
    if (upperAscii(code) == "EN") return "English";
    fs::path d = langDir(code);
    std::istringstream in(readFile(d / "PORT.TXT"));
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.rfind("@name = ", 0) == 0) return toFont(trim(line.substr(8)));
    }
    return code;
}

std::string nextLanguage(const std::string& code) {
    auto v = available();
    auto it = std::find(v.begin(), v.end(), upperAscii(code));
    if (it == v.end() || ++it == v.end()) return v.front();
    return *it;
}

void overlay(const std::string& relPath, std::vector<std::pair<int, std::string>>& entries) {
    if (g_code == "EN") return;
    fs::path d = langDir(g_code);
    if (d.empty()) return;
    fs::path f = findCaseless(d, relPath);
    if (f.empty()) return;
    std::vector<std::pair<int, std::string>> tr;
    parseTable(toFont(readFile(f)), tr);
    for (auto& [id, text] : tr) {
        auto it = std::find_if(entries.begin(), entries.end(), [&](const auto& e) { return e.first == id; });
        if (it != entries.end()) it->second = text; else entries.push_back({id, text});
    }
}

const std::string& tr(const std::string& english) {
    auto it = g_port.find(english);
    return it != g_port.end() ? it->second : english;
}

std::string toFont(const std::string& s) {
    static const std::map<unsigned, char> table = {
        {0xE1, char(0xA0)}, {0xE9, char(0x82)}, {0xED, char(0xA1)}, {0xF3, char(0xA2)}, {0xF6, char(0x94)}, {0x151, char(0x9D)},
        {0xFA, char(0xA3)}, {0xFC, char(0x81)}, {0x171, char(0x9E)},
        {0xC1, char(0x92)}, {0xC9, char(0x91)}, {0xCD, char(0xD6)}, {0xD3, char(0x98)}, {0xD6, char(0x99)}, {0x150, char(0x9B)},
        {0xDA, char(0xE9)}, {0xDC, char(0x9A)}, {0x170, char(0x9C)},
        {0xE4, char(0x84)}, {0xC4, char(0x8E)}, {0xDF, char(0xE1)}, {0xE8, char(0x8A)}, {0xC8, char(0x90)}, {0xAE, char(0xA8)},
        {0x201E, '"'}, {0x201D, '"'}, {0x201C, '"'}, {0x2019, '\''}, {0x2018, '\''}, {0x2013, '-'}, {0x2014, '-'}, {0xA0, ' '}};
    std::string out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        unsigned cp; size_t n;
        if (c < 0x80) { cp = c; n = 1; }
        else if ((c & 0xE0) == 0xC0 && i + 1 < s.size()) { cp = ((c & 0x1F) << 6) | (s[i + 1] & 0x3F); n = 2; }
        else if ((c & 0xF0) == 0xE0 && i + 2 < s.size()) { cp = ((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F); n = 3; }
        else { cp = '?'; n = 1; }
        i += n;
        if (cp < 0x80) { out += char(cp); continue; }
        if (cp == 0x2026) { out += "..."; continue; }
        auto it = table.find(cp);
        out += it != table.end() ? it->second : '?';
    }
    return out;
}

void parseTable(const std::string& t, std::vector<std::pair<int, std::string>>& out) {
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
        bool digits = !num.empty() && std::all_of(num.begin(), num.end(), [](unsigned char c) { return std::isdigit(c) != 0; });
        size_t ob = e + 1;
        if (!digits || ob >= clean.size() || clean[ob] != '{') { i = e; continue; }
        size_t cb = clean.find('}', ob);
        if (cb == std::string::npos) break;
        std::string text = clean.substr(ob + 1, cb - ob - 1);
        for (auto& c : text) if (c == '\n' || c == '\r' || c == '\t') c = ' ';
        out.push_back({std::stoi(num), text});
        i = cb;
    }
}

} // namespace xa::lang
