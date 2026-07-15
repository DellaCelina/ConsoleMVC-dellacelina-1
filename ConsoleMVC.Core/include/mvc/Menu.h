#pragma once

#include "mvc/Command.h"
#include "mvc/ConsoleIO.h"

#include <memory>
#include <string>
#include <vector>

namespace mvc {

// General-purpose console menu loop, reusable by any Controller. Register
// ICommands, then Run() prints "key) label" lines, reads the user's choice
// and dispatches to the matching command until a command returns false.
class Menu {
public:
    explicit Menu(std::string title);

    void AddCommand(std::shared_ptr<ICommand> command);
    void Run(IConsoleIO& io);

private:
    std::string title_;
    std::vector<std::shared_ptr<ICommand>> commands_;

    void PrintOptions(IConsoleIO& io) const;
};

} // namespace mvc
