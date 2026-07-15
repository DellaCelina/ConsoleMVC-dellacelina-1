#include "mvc/AsciiArt.h"

#include <array>
#include <cctype>
#include <unordered_map>

namespace mvc {

namespace {

using Glyph = std::array<std::string, 5>;

const Glyph& BlankGlyph() {
    static const Glyph blank = {"     ", "     ", "     ", "     ", "     "};
    return blank;
}

const std::unordered_map<char, Glyph>& Font() {
    static const std::unordered_map<char, Glyph> font = {
        {' ', {"     ", "     ", "     ", "     ", "     "}},
        {'-', {"     ", "     ", "#####", "     ", "     "}},
        {'0', {" ### ", "#   #", "#   #", "#   #", " ### "}},
        {'1', {"  #  ", " ##  ", "  #  ", "  #  ", " ### "}},
        {'2', {" ### ", "#   #", "   # ", "  #  ", "#####"}},
        {'3', {"#### ", "    #", "  ## ", "    #", "#### "}},
        {'4', {"   # ", "  ## ", " # # ", "#####", "   # "}},
        {'5', {"#####", "#    ", "#### ", "    #", "#### "}},
        {'6', {" ### ", "#    ", "#### ", "#   #", " ### "}},
        {'7', {"#####", "    #", "   # ", "  #  ", "  #  "}},
        {'8', {" ### ", "#   #", " ### ", "#   #", " ### "}},
        {'9', {" ### ", "#   #", " ####", "    #", " ### "}},
        {'A', {" ### ", "#   #", "#####", "#   #", "#   #"}},
        {'B', {"#### ", "#   #", "#### ", "#   #", "#### "}},
        {'C', {" ### ", "#    ", "#    ", "#    ", " ### "}},
        {'D', {"#### ", "#   #", "#   #", "#   #", "#### "}},
        {'E', {"#####", "#    ", "#### ", "#    ", "#####"}},
        {'F', {"#####", "#    ", "#### ", "#    ", "#    "}},
        {'G', {" ### ", "#    ", "#  ##", "#   #", " ### "}},
        {'H', {"#   #", "#   #", "#####", "#   #", "#   #"}},
        {'I', {"#####", "  #  ", "  #  ", "  #  ", "#####"}},
        {'J', {"    #", "    #", "    #", "#   #", " ### "}},
        {'K', {"#   #", "#  # ", "###  ", "#  # ", "#   #"}},
        {'L', {"#    ", "#    ", "#    ", "#    ", "#####"}},
        {'M', {"#   #", "## ##", "# # #", "#   #", "#   #"}},
        {'N', {"#   #", "##  #", "# # #", "#  ##", "#   #"}},
        {'O', {" ### ", "#   #", "#   #", "#   #", " ### "}},
        {'P', {"#### ", "#   #", "#### ", "#    ", "#    "}},
        {'Q', {" ### ", "#   #", "#   #", "#  # ", " ## #"}},
        {'R', {"#### ", "#   #", "#### ", "#  # ", "#   #"}},
        {'S', {" ####", "#    ", " ### ", "    #", "#### "}},
        {'T', {"#####", "  #  ", "  #  ", "  #  ", "  #  "}},
        {'U', {"#   #", "#   #", "#   #", "#   #", " ### "}},
        {'V', {"#   #", "#   #", "#   #", " # # ", "  #  "}},
        {'W', {"#   #", "#   #", "# # #", "## ##", "#   #"}},
        {'X', {"#   #", " # # ", "  #  ", " # # ", "#   #"}},
        {'Y', {"#   #", " # # ", "  #  ", "  #  ", "  #  "}},
        {'Z', {"#####", "   # ", "  #  ", " #   ", "#####"}},
    };
    return font;
}

const Glyph& GlyphFor(char c) {
    const auto& font = Font();
    auto it = font.find(c);
    return it != font.end() ? it->second : BlankGlyph();
}

} // namespace

std::vector<std::string> RenderAsciiBanner(const std::string& text) {
    std::vector<std::string> lines(5);

    bool firstGlyph = true;
    for (char raw : text) {
        const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
        const Glyph& glyph = GlyphFor(upper);

        for (std::size_t row = 0; row < glyph.size(); ++row) {
            if (!firstGlyph) {
                lines[row] += ' ';
            }
            lines[row] += glyph[row];
        }
        firstGlyph = false;
    }

    return lines;
}

} // namespace mvc
