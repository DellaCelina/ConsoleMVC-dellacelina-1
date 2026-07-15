#pragma once

#include "mvc/AsciiArt.h"
#include "mvc/Command.h"
#include "mvc/ConsoleIO.h"
#include "mvc/Controller.h"
#include "mvc/Menu.h"

#include <memory>
#include <string>
#include <vector>

namespace mvc {

// Root entry point contract for a console MVC program.
class IApplication {
public:
    virtual ~IApplication() = default;
    virtual void Run(IConsoleIO& io) = 0;
};

// Reusable application host: wires a set of IControllers into one root
// Menu (each controller gets its own numbered entry plus an exit option),
// and drives the loop. A concrete `main.cpp` only needs to register its
// controllers and call Run().
//
// `asciiTitle` is rendered as a big block-letter banner (see AsciiArt.h)
// above every single screen for the lifetime of the app, and `subtitle` is
// shown as a normal line underneath it -- the "webpage header that never
// scrolls away" look. Keep `asciiTitle` to the characters RenderAsciiBanner
// supports (A-Z, 0-9, space, '-'); put anything else (including non-Latin
// text) in `subtitle`.
class ConsoleApplication final : public IApplication {
public:
    ConsoleApplication(std::string asciiTitle, std::string subtitle)
        : asciiTitle_(std::move(asciiTitle)), subtitle_(std::move(subtitle)) {}

    // key is what the user types at the root menu to enter this controller.
    void RegisterController(std::string key, std::shared_ptr<IController> controller) {
        controllers_.push_back({std::move(key), std::move(controller)});
    }

    void Run(IConsoleIO& io) override {
        Menu::SetHeaderRenderer([this](IConsoleIO& out) { RenderHeader(out); });
        Menu::SetContinuePrompt("계속하려면 Enter 키를 누르세요...");

        Menu rootMenu(subtitle_);

        for (auto& entry : controllers_) {
            auto controller = entry.controller;
            rootMenu.AddCommand(std::make_shared<FunctionCommand>(
                entry.key,
                controller->GetTitle(),
                [controller](IConsoleIO& innerIo) {
                    controller->Run(innerIo);
                    return true;
                },
                /*requiresPause=*/false));
        }

        rootMenu.AddCommand(std::make_shared<FunctionCommand>(
            "0", "종료",
            [](IConsoleIO& innerIo) {
                WriteColoredLine(innerIo, Color::BrightGreen, "프로그램을 종료합니다.");
                return false;
            },
            /*requiresPause=*/false));

        rootMenu.Run(io);
    }

private:
    void RenderHeader(IConsoleIO& io) const {
        io.SetColor(Color::BrightCyan);
        for (const auto& line : RenderAsciiBanner(asciiTitle_)) {
            io.WriteLine(line);
        }
        io.ResetColor();

        io.SetColor(Color::BrightBlack);
        io.WriteLine(subtitle_);
        io.WriteLine(std::string(64, '='));
        io.ResetColor();
        io.WriteLine("");
    }

    struct Entry {
        std::string key;
        std::shared_ptr<IController> controller;
    };

    std::string asciiTitle_;
    std::string subtitle_;
    std::vector<Entry> controllers_;
};

} // namespace mvc
