#pragma once
#include <string>
#include <vector>
#include <utility>

namespace xa::lang {

// Text language of the port (OpenAssault addition; the original shipped one language per release).
// "EN" uses the original text files only. Any other code overlays each original [n]{text} table with
// lang/<code>/<the same relative path> (UTF-8; entries present there replace the original ones) and translates
// the port's own strings through lang/<code>/PORT.TXT ("English text = translation" lines, '#' comments,
// "@name = <language name>" for the menu).
void init(const std::string& exeDir);              // finds the lang folder: <exe dir>/lang, then <exe dir>/../lang
void set(const std::string& code);
const std::string& code();
std::vector<std::string> available();              // "EN" first, then every folder of lang/
std::string displayName(const std::string& code);  // font-coded
std::string nextLanguage(const std::string& code);

// Replaces / adds entries of an original text table (relPath as the game opens it, e.g. DATA\MENU\TEXT\GFX.CHR).
void overlay(const std::string& relPath, std::vector<std::pair<int, std::string>>& entries);
// The port's own UI strings (English in the code); returns the translation, font-coded, or the input.
const std::string& tr(const std::string& english);

// UTF-8 -> font cell codes: code page 850 plus the Hungarian cells Font::addHungarian builds
// (É 0x91, Á 0x92, Ó 0x98, Ő 0x9b, Ű 0x9c, ő 0x9d, ű 0x9e). Unknown characters become '?'.
std::string toFont(const std::string& utf8);

// [n]{text} parser shared with TextDB (text may span lines; lines starting with ';' are comments)
void parseTable(const std::string& text, std::vector<std::pair<int, std::string>>& out);

} // namespace xa::lang
