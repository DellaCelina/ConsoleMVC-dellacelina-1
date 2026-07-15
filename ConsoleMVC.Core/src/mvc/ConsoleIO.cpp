#include "mvc/ConsoleIO.h"

#include <iostream>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

namespace mvc {

ConsoleIO::ConsoleIO() {
#if defined(_WIN32)
    // Make the console's code page match the UTF-8 the rest of the program
    // reads/writes; without this, non-ASCII output is silently mangled
    // because the console reinterprets the UTF-8 bytes using whatever the
    // system ANSI code page happens to be.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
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

} // namespace mvc
