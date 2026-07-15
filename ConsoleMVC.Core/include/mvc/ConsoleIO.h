#pragma once

#include <string>

namespace mvc {

// Abstraction over console input/output so that Views and demo/unit tests
// can run without a real terminal attached.
class IConsoleIO {
public:
    virtual ~IConsoleIO() = default;

    virtual void Write(const std::string& text) = 0;
    virtual void WriteLine(const std::string& text = "") = 0;

    // Reads one line of input. Returns false if no more input is available
    // (e.g. EOF while replaying a scripted input queue).
    virtual bool ReadLine(std::string& out) = 0;
};

// Real console implementation backed by std::cin / std::cout.
class ConsoleIO final : public IConsoleIO {
public:
    void Write(const std::string& text) override;
    void WriteLine(const std::string& text = "") override;
    bool ReadLine(std::string& out) override;
};

} // namespace mvc
