#include "mvc/Menu.h"

namespace mvc {

Menu::Menu(std::string title) : title_(std::move(title)) {}

void Menu::AddCommand(std::shared_ptr<ICommand> command) {
    commands_.push_back(std::move(command));
}

void Menu::PrintOptions(IConsoleIO& io) const {
    io.WriteLine("== " + title_ + " ==");
    for (const auto& command : commands_) {
        io.WriteLine("[" + command->GetKey() + "] " + command->GetLabel());
    }
    io.Write("선택 > ");
}

void Menu::Run(IConsoleIO& io) {
    std::string input;
    while (true) {
        PrintOptions(io);
        if (!io.ReadLine(input)) {
            return;
        }

        bool matched = false;
        for (const auto& command : commands_) {
            if (command->GetKey() == input) {
                matched = true;
                if (!command->Execute(io)) {
                    return;
                }
                break;
            }
        }

        if (!matched) {
            io.WriteLine("잘못된 입력입니다. 다시 선택해 주세요.");
        }
    }
}

} // namespace mvc
