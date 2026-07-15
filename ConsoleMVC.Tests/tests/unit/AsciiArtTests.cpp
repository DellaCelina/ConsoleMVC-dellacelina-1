#include "mvc/AsciiArt.h"

#include <gtest/gtest.h>

namespace {

TEST(AsciiArtTest, RendersExactlyFiveLines) {
    auto banner = mvc::RenderAsciiBanner("S-SEMI");
    EXPECT_EQ(banner.size(), 5u);
}

TEST(AsciiArtTest, EveryLineHasTheSameWidth) {
    auto banner = mvc::RenderAsciiBanner("HELLO");
    ASSERT_FALSE(banner.empty());
    const std::size_t width = banner.front().size();
    for (const auto& line : banner) {
        EXPECT_EQ(line.size(), width);
    }
}

TEST(AsciiArtTest, IsCaseInsensitive) {
    EXPECT_EQ(mvc::RenderAsciiBanner("ab"), mvc::RenderAsciiBanner("AB"));
}

TEST(AsciiArtTest, UnsupportedCharactersRenderAsBlankInsteadOfCrashing) {
    // '!' isn't in the font table; this should degrade to a blank glyph of
    // the same shape rather than throwing or shortening the banner.
    auto withSymbol = mvc::RenderAsciiBanner("A!B");
    auto withSpace = mvc::RenderAsciiBanner("A B");
    EXPECT_EQ(withSymbol, withSpace);
}

TEST(AsciiArtTest, EmptyInputProducesEmptyLines) {
    auto banner = mvc::RenderAsciiBanner("");
    ASSERT_EQ(banner.size(), 5u);
    for (const auto& line : banner) {
        EXPECT_TRUE(line.empty());
    }
}

} // namespace
