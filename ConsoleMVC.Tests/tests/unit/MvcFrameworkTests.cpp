#include "mvc/Command.h"
#include "mvc/Menu.h"
#include "mvc/ScriptedConsoleIO.h"

#include <gtest/gtest.h>

namespace {

TEST(MenuTest, DispatchesToCommandMatchingTypedKey) {
    mvc::Menu menu("테스트 메뉴");
    int executedCount = 0;
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "실행", [&](mvc::IConsoleIO&) { executedCount++; return true; }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "종료", [](mvc::IConsoleIO&) { return false; }));

    // Leaf commands (default RequiresPause() == true) make Menu wait for an
    // "Enter" acknowledgment after each run, hence the blank lines.
    mvc::ScriptedConsoleIO io({"1", "", "1", "", "0"});
    menu.Run(io);

    EXPECT_EQ(executedCount, 2);
}

TEST(MenuTest, UnknownKeyDoesNotStopTheLoop) {
    mvc::Menu menu("테스트 메뉴");
    bool exited = false;
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "종료", [&](mvc::IConsoleIO&) { exited = true; return false; }));

    // The invalid-key notice also pauses for acknowledgment before redrawing.
    mvc::ScriptedConsoleIO io({"9", "", "0"});
    menu.Run(io);

    EXPECT_TRUE(exited);
    EXPECT_NE(io.Output().find("잘못된 입력"), std::string::npos);
}

TEST(MenuTest, NavigationCommandsWithRequiresPauseFalseDoNotWaitForAcknowledgment) {
    mvc::Menu menu("테스트 메뉴");
    int executedCount = 0;
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "이동", [&](mvc::IConsoleIO&) { executedCount++; return true; },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "종료", [](mvc::IConsoleIO&) { return false; }));

    // No blank "Enter" lines needed between selections.
    mvc::ScriptedConsoleIO io({"1", "1", "0"});
    menu.Run(io);

    EXPECT_EQ(executedCount, 2);
}

TEST(MenuTest, RunsUntilInputIsExhaustedWithoutExplicitExit) {
    mvc::Menu menu("테스트 메뉴");
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "실행", [](mvc::IConsoleIO&) { return true; }));

    mvc::ScriptedConsoleIO io({"1", "1"});
    menu.Run(io); // should return once ReadLine() runs out instead of looping forever

    EXPECT_FALSE(io.HasPendingInput());
}

TEST(ScriptedConsoleIOTest, CapturesWrittenOutputAndConsumesQueuedInputInOrder) {
    mvc::ScriptedConsoleIO io;
    io.QueueInput("first");
    io.QueueInput("second");

    std::string line;
    io.WriteLine("hello");
    ASSERT_TRUE(io.ReadLine(line));
    EXPECT_EQ(line, "first");
    ASSERT_TRUE(io.ReadLine(line));
    EXPECT_EQ(line, "second");
    EXPECT_FALSE(io.ReadLine(line));

    EXPECT_EQ(io.Output(), "hello\n");
}

} // namespace
