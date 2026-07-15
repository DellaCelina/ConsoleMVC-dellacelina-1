#pragma once

#include <string>
#include <vector>

namespace mvc {

// Renders `text` as 5-line block-letter ASCII art, the way a webpage would
// show a big logo/title above its content. Supports A-Z (case-insensitive),
// 0-9, space and '-'; any other character renders as a blank glyph rather
// than throwing, so callers never need to pre-validate input. General-
// purpose: any console project can use this for its own app title.
std::vector<std::string> RenderAsciiBanner(const std::string& text);

} // namespace mvc
