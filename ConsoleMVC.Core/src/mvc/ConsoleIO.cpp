#include "mvc/ConsoleIO.h"

#include <iostream>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

namespace mvc {

namespace {
const char* AnsiCode(Color color) {
    switch (color) {
        case Color::Black: return "\x1b[30m";
        case Color::Red: return "\x1b[31m";
        case Color::Green: return "\x1b[32m";
        case Color::Yellow: return "\x1b[33m";
        case Color::Blue: return "\x1b[34m";
        case Color::Magenta: return "\x1b[35m";
        case Color::Cyan: return "\x1b[36m";
        case Color::White: return "\x1b[37m";
        case Color::BrightBlack: return "\x1b[90m";
        case Color::BrightRed: return "\x1b[91m";
        case Color::BrightGreen: return "\x1b[92m";
        case Color::BrightYellow: return "\x1b[93m";
        case Color::BrightBlue: return "\x1b[94m";
        case Color::BrightMagenta: return "\x1b[95m";
        case Color::BrightCyan: return "\x1b[96m";
        case Color::BrightWhite: return "\x1b[97m";
        case Color::Default:
        default:
            return "\x1b[0m";
    }
}
} // namespace

ConsoleIO::ConsoleIO() {
#if defined(_WIN32)
    // Make the console's code page match the UTF-8 the rest of the program
    // reads/writes; without this, non-ASCII output is silently mangled
    // because the console reinterprets the UTF-8 bytes using whatever the
    // system ANSI code page happens to be.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Enable ANSI/VT escape sequence processing so Clear()/SetColor() (and
    // anything else that writes "\x1b[...") render instead of printing as
    // literal garbage characters. Supported on Windows 10+ consoles.
    HANDLE stdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (stdOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(stdOut, &mode)) {
            SetConsoleMode(stdOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

void ConsoleIO::Write(const std::string& text) {
    std::cout << text;
}

void ConsoleIO::WriteLine(const std::string& text) {
    std::cout << text << std::endl;
}

bool ConsoleIO::ReadLine(std::string& out) {
    return static_cast<bool>(std::getline(std::cin, out));
}

void ConsoleIO::Clear() {
    // Clear entire screen + move cursor to home position.
    std::cout << "\x1b[2J\x1b[H" << std::flush;
}

void ConsoleIO::SetColor(Color color) {
    std::cout << AnsiCode(color);
}

void ConsoleIO::ResetColor() {
    std::cout << AnsiCode(Color::Default);
}

void WriteColoredLine(IConsoleIO& io, Color color, const std::string& text) {
    io.SetColor(color);
    io.WriteLine(text);
    io.ResetColor();
}

void Pause(IConsoleIO& io, const std::string& message) {
    io.WriteLine("");
    io.SetColor(Color::BrightBlack);
    io.Write(message);
    io.ResetColor();
    std::string discarded;
    io.ReadLine(discarded);
}

} // namespace mvc
