#pragma once

#include "mvc/Color.h"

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

    // Wipes the screen and homes the cursor. This is what lets Menu redraw
    // each "page" fresh instead of the transcript scrolling forever.
    virtual void Clear() = 0;

    // Sets/resets the color used by subsequent Write/WriteLine calls.
    virtual void SetColor(Color color) = 0;
    virtual void ResetColor() = 0;
};

// Real console implementation backed by std::cin / std::cout.
//
// Source files in this project are UTF-8. On Windows, the console itself
// still defaults to the system ANSI code page (e.g. CP949 on Korean
// Windows) unless told otherwise, which corrupts any non-ASCII text this
// class writes/reads even though the bytes themselves are correct UTF-8.
// The constructor switches the console's input/output code pages to UTF-8
// (CP_UTF8) so what the terminal displays matches what the source encodes,
// and enables ANSI/VT escape processing so Clear()/SetColor() work.
class ConsoleIO final : public IConsoleIO {
public:
    ConsoleIO();

    void Write(const std::string& text) override;
    void WriteLine(const std::string& text = "") override;
    bool ReadLine(std::string& out) override;
    void Clear() override;
    void SetColor(Color color) override;
    void ResetColor() override;
};

// Convenience: writes one line in the given color, then resets.
void WriteColoredLine(IConsoleIO& io, Color color, const std::string& text);

// Blocks until the user presses Enter. Used as a light "page break" so a
// command's output has a chance to be read before the next screen redraw
// clears it away.
void Pause(IConsoleIO& io, const std::string& message = "Press Enter to continue...");

} // namespace mvc
