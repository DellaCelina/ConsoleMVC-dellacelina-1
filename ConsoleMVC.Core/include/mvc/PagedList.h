#pragma once

#include "mvc/ConsoleIO.h"
#include "mvc/Menu.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>

namespace mvc {

// Displays `items` as a table capped at `pageSize` rows per screen, with
// "n"(다음)/"p"(이전) to move between pages and a "페이지 X / Y" footer --
// so a long result set never makes a single screen unreadable. Any input
// other than "n"/"p" closes the view. `renderRow` draws exactly one row
// (via Write/WriteLine); everything else (clearing, the shared app header,
// the title, the page footer) is handled here. `renderPrefix`, if given, is
// repainted above the table on every page turn -- e.g. a short fixed-size
// summary that should stay visible no matter which page of a longer table
// is showing. General-purpose: works for any item type, so any console
// project with a table too long for one screen can reuse it as-is.
//
// Always consumes exactly one "closing" input line before returning (either
// the final non-n/p keypress, or an explicit pause when there's only one
// page / no rows at all) -- callers can therefore register the command that
// shows a paged list with ICommand::RequiresPause() == false and not get a
// second, redundant "press enter to continue" prompt from Menu.
template <typename T>
void ShowPagedList(IConsoleIO& io, const std::string& title, const std::vector<T>& items,
                    std::size_t pageSize, const std::function<void(IConsoleIO&, const T&)>& renderRow,
                    const std::function<void(IConsoleIO&)>& renderPrefix = nullptr) {
    auto renderChrome = [&](std::size_t page, std::size_t pageCount) {
        io.Clear();
        Menu::RenderHeader(io);
        io.SetColor(Color::BrightYellow);
        io.WriteLine("== " + title + " ==");
        io.ResetColor();
        io.WriteLine("");

        if (renderPrefix) {
            renderPrefix(io);
            io.WriteLine("");
        }

        if (items.empty()) {
            io.WriteLine("  (표시할 항목이 없습니다)");
            return;
        }

        const std::size_t start = page * pageSize;
        const std::size_t end = std::min(start + pageSize, items.size());
        for (std::size_t i = start; i < end; ++i) {
            renderRow(io, items[i]);
        }

        io.WriteLine("");
        WriteColoredLine(io, Color::BrightBlack,
                         "페이지 " + std::to_string(page + 1) + " / " + std::to_string(pageCount));
    };

    if (items.empty()) {
        renderChrome(0, 1);
        Pause(io, Menu::GetContinuePrompt());
        return;
    }

    const std::size_t pageCount = (items.size() + pageSize - 1) / pageSize;
    std::size_t page = 0;

    while (true) {
        renderChrome(page, pageCount);

        if (pageCount <= 1) {
            Pause(io, Menu::GetContinuePrompt());
            return;
        }

        io.SetColor(Color::BrightBlack);
        io.Write("[");
        if (page > 0) {
            io.Write("p: 이전  ");
        }
        if (page + 1 < pageCount) {
            io.Write("n: 다음  ");
        }
        io.Write("그 외: 닫기] ");
        io.ResetColor();

        std::string input;
        if (!io.ReadLine(input)) {
            return;
        }

        if (input == "n" && page + 1 < pageCount) {
            ++page;
        } else if (input == "p" && page > 0) {
            --page;
        } else {
            return;
        }
    }
}

} // namespace mvc
