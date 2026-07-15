#pragma once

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
class ConsoleApplication final : public IApplication {
public:
    explicit ConsoleApplication(std::string title) : title_(std::move(title)) {}

    // key is what the user types at the root menu to enter this controller.
    void RegisterController(std::string key, std::shared_ptr<IController> controller) {
        controllers_.push_back({std::move(key), std::move(controller)});
    }

    void Run(IConsoleIO& io) override {
        Menu rootMenu(title_);

        for (auto& entry : controllers_) {
            auto controller = entry.controller;
            rootMenu.AddCommand(std::make_shared<FunctionCommand>(
                entry.key,
                controller->GetTitle(),
                [controller](IConsoleIO& innerIo) {
                    controller->Run(innerIo);
                    return true;
                }));
        }

        rootMenu.AddCommand(std::make_shared<FunctionCommand>(
            "0", "종료", [](IConsoleIO& innerIo) {
                innerIo.WriteLine("프로그램을 종료합니다.");
                return false;
            }));

        rootMenu.Run(io);
    }

private:
    struct Entry {
        std::string key;
        std::shared_ptr<IController> controller;
    };

    std::string title_;
    std::vector<Entry> controllers_;
};

} // namespace mvc
