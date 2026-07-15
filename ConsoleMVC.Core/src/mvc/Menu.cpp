#include "mvc/Menu.h"

namespace mvc {

namespace {

std::function<void(IConsoleIO&)>& HeaderRendererSlot() {
    static std::function<void(IConsoleIO&)> renderer;
    return renderer;
}

std::string& ContinuePromptSlot() {
    static std::string prompt = "Press Enter to continue...";
    return prompt;
}

} // namespace

Menu::Menu(std::string title) : title_(std::move(title)) {}

void Menu::SetHeaderRenderer(std::function<void(IConsoleIO&)> renderer) {
    HeaderRendererSlot() = std::move(renderer);
}

void Menu::SetContinuePrompt(std::string prompt) {
    ContinuePromptSlot() = std::move(prompt);
}

const std::string& Menu::GetContinuePrompt() {
    return ContinuePromptSlot();
}

void Menu::RenderHeader(IConsoleIO& io) {
    const auto& renderer = HeaderRendererSlot();
    if (renderer) {
        renderer(io);
    }
}

void Menu::AddCommand(std::shared_ptr<ICommand> command) {
    commands_.push_back(std::move(command));
}

void Menu::RenderScreen(IConsoleIO& io) const {
    io.Clear();
    RenderHeader(io);

    io.SetColor(Color::BrightYellow);
    io.WriteLine("== " + title_ + " ==");
    io.ResetColor();
    io.WriteLine("");

    for (const auto& command : commands_) {
        io.SetColor(Color::BrightGreen);
        io.Write("[" + command->GetKey() + "] ");
        io.ResetColor();
        io.WriteLine(command->GetLabel());
    }
    io.WriteLine("");
    io.SetColor(Color::BrightWhite);
    io.Write("선택 > ");
    io.ResetColor();
}

void Menu::Run(IConsoleIO& io) {
    std::string input;
    while (true) {
        RenderScreen(io);
        if (!io.ReadLine(input)) {
            return;
        }

        std::shared_ptr<ICommand> matched;
        for (const auto& command : commands_) {
            if (command->GetKey() == input) {
                matched = command;
                break;
            }
        }

        if (!matched) {
            io.Clear();
            RenderHeader(io);
            WriteColoredLine(io, Color::Red, "잘못된 입력입니다. 다시 선택해 주세요.");
            Pause(io, ContinuePromptSlot());
            continue;
        }

        io.Clear();
        RenderHeader(io);
        io.SetColor(Color::BrightYellow);
        io.WriteLine("== " + title_ + " ==");
        io.ResetColor();
        io.WriteLine("");

        const bool stayOnThisMenu = matched->Execute(io);
        if (!stayOnThisMenu) {
            return;
        }
        if (matched->RequiresPause()) {
            Pause(io, ContinuePromptSlot());
        }
    }
}

} // namespace mvc
