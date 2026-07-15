#include "mvc/ConsoleIO.h"

#include <iostream>

namespace mvc {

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
