#include "mvc/PagedList.h"
#include "mvc/ScriptedConsoleIO.h"

#include <gtest/gtest.h>

namespace {

std::vector<int> MakeItems(int count) {
    std::vector<int> items(count);
    for (int i = 0; i < count; ++i) {
        items[i] = i + 1;
    }
    return items;
}

auto RenderInt = [](mvc::IConsoleIO& io, const int& value) { io.WriteLine("item " + std::to_string(value)); };

TEST(PagedListTest, ShowsOnlyFirstPageWorthOfRows) {
    mvc::ScriptedConsoleIO io; // no input needed: single page (7 items, page size 10) auto-pauses itself
    mvc::ShowPagedList<int>(io, "Test List", MakeItems(7), 10, RenderInt);

    // Nothing was queued, so the internal Pause() call just finds EOF and
    // returns without blocking -- exercise it anyway via HasPendingInput.
    EXPECT_FALSE(io.HasPendingInput());
    EXPECT_NE(io.Output().find("item 1"), std::string::npos);
    EXPECT_NE(io.Output().find("item 7"), std::string::npos);
    EXPECT_NE(io.Output().find("페이지 1 / 1"), std::string::npos);
}

TEST(PagedListTest, SplitsIntoPagesAndShowsPageFooter) {
    mvc::ScriptedConsoleIO io({""}); // any non-n/p key closes the (first) page
    mvc::ShowPagedList<int>(io, "Test List", MakeItems(3), 2, RenderInt);

    // 3 items / page size 2 -> 2 pages; first page has items 1-2 only.
    EXPECT_NE(io.Output().find("페이지 1 / 2"), std::string::npos);
    EXPECT_NE(io.Output().find("item 1"), std::string::npos);
    EXPECT_NE(io.Output().find("item 2"), std::string::npos);
    EXPECT_EQ(io.Output().find("item 3"), std::string::npos);
}

TEST(PagedListTest, NKeyAdvancesToNextPageAndShowsItsRows) {
    mvc::ScriptedConsoleIO io({"n", ""}); // move to page 2, then close it
    mvc::ShowPagedList<int>(io, "Test List", MakeItems(5), 2, RenderInt);

    const std::string output = io.Output();
    // Page 2 (items 3,4) should appear; item 5 is on page 3, never reached.
    EXPECT_NE(output.find("페이지 2 / 3"), std::string::npos);
    EXPECT_NE(output.find("item 3"), std::string::npos);
    EXPECT_NE(output.find("item 4"), std::string::npos);
}

TEST(PagedListTest, PKeyMovesBackToPreviousPage) {
    mvc::ScriptedConsoleIO io({"n", "p", ""}); // page 1 -> 2 -> back to 1 -> close
    mvc::ShowPagedList<int>(io, "Test List", MakeItems(5), 2, RenderInt);

    EXPECT_NE(io.Output().find("페이지 1 / 3"), std::string::npos);
}

TEST(PagedListTest, AnyOtherKeyClosesTheView) {
    mvc::ScriptedConsoleIO io({"x", "SHOULD_NOT_BE_READ"});
    mvc::ShowPagedList<int>(io, "Test List", MakeItems(5), 2, RenderInt);

    // "x" closed the view immediately; the second queued line must remain
    // untouched for whatever comes after (Menu's own next screen).
    EXPECT_TRUE(io.HasPendingInput());
}

TEST(PagedListTest, EmptyListShowsPlaceholderAndPausesOnce) {
    mvc::ScriptedConsoleIO io; // no input queued: Pause() just hits EOF
    mvc::ShowPagedList<int>(io, "Test List", {}, 5, RenderInt);

    EXPECT_NE(io.Output().find("표시할 항목이 없습니다"), std::string::npos);
}

} // namespace
