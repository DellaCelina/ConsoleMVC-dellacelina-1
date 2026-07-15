#pragma once

namespace mvc {

// Portable set of terminal colors (mapped to ANSI SGR codes by ConsoleIO).
// Kept deliberately small/generic so any project's Views/Controllers can
// color their output without depending on a specific terminal library.
enum class Color {
    Default,
    Black,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White,
    BrightBlack,
    BrightRed,
    BrightGreen,
    BrightYellow,
    BrightBlue,
    BrightMagenta,
    BrightCyan,
    BrightWhite,
};

} // namespace mvc
