#pragma once

#include "mvc/Command.h"
#include "mvc/ConsoleIO.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace mvc {

// General-purpose console menu loop, reusable by any Controller. Register
// ICommands, then Run() renders "key) label" lines, reads the user's
// choice and dispatches to the matching command until a command returns
// false.
//
// Every redraw clears the screen first (via IConsoleIO::Clear()) and, if
// one is configured, repaints a persistent header (e.g. an ASCII art app
// title) above the menu/command output. That is what gives the whole
// application a "single page that re-renders" feel instead of an
// ever-scrolling transcript.
class Menu {
public:
    explicit Menu(std::string title);

    // Persistent "layout" shown above every Menu's title/options across the
    // whole application (e.g. an ASCII banner). Applies process-wide since
    // every screen in a console app should share the same header.
    static void SetHeaderRenderer(std::function<void(IConsoleIO&)> renderer);

    // Text shown by the automatic "press enter to continue" pause (see
    // ICommand::RequiresPause).
    static void SetContinuePrompt(std::string prompt);
    static const std::string& GetContinuePrompt();

    // Repaints just the persistent header (see SetHeaderRenderer), with no
    // title/menu of its own. Exposed so components that redraw mid-Execute
    // -- e.g. a paginated table flipping pages -- can keep the same
    // "webpage header" look without depending on a specific Menu instance.
    static void RenderHeader(IConsoleIO& io);

    void AddCommand(std::shared_ptr<ICommand> command);
    void Run(IConsoleIO& io);

private:
    std::string title_;
    std::vector<std::shared_ptr<ICommand>> commands_;

    void RenderScreen(IConsoleIO& io) const;
};

} // namespace mvc
