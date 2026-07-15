#pragma once

#include "mvc/ConsoleIO.h"
#include "mvc/Menu.h"

#include <string>

namespace mvc {

// A Controller owns one screen's worth of behaviour: it builds a Menu out of
// its ICommands and knows how to run that screen. Concrete controllers wire
// Models (via IRepository) to Views (via IView) inside their commands.
class IController {
public:
    virtual ~IController() = default;

    virtual std::string GetTitle() const = 0;
    virtual Menu BuildMenu() = 0;

    // Convenience default: build the menu and run it once.
    virtual void Run(IConsoleIO& io) {
        Menu menu = BuildMenu();
        menu.Run(io);
    }
};

} // namespace mvc
