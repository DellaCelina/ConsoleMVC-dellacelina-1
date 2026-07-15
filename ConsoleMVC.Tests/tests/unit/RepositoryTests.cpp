#include "domain/Sample.h"
#include "mvc/InMemoryRepository.h"

#include <gtest/gtest.h>

namespace {

using domain::Sample;
using SampleRepo = mvc::InMemoryRepository<Sample, std::string>;

TEST(InMemoryRepositoryTest, AddThenFindByIdReturnsSameEntity) {
    SampleRepo repo;
    repo.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));

    auto found = repo.FindById("S-001");

    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->GetName(), "실리콘 웨이퍼");
    EXPECT_EQ(found->GetStock(), 100);
}

TEST(InMemoryRepositoryTest, FindByIdReturnsNulloptWhenMissing) {
    SampleRepo repo;
    EXPECT_FALSE(repo.FindById("missing").has_value());
}

TEST(InMemoryRepositoryTest, GetAllReturnsEveryEntity) {
    SampleRepo repo;
    repo.Add(Sample("S-001", "A", 1, 1, 1));
    repo.Add(Sample("S-002", "B", 1, 1, 1));

    EXPECT_EQ(repo.GetAll().size(), 2u);
    EXPECT_EQ(repo.Count(), 2u);
}

TEST(InMemoryRepositoryTest, UpdateOverwritesExistingEntity) {
    SampleRepo repo;
    repo.Add(Sample("S-001", "A", 1, 1, 10));

    Sample updated("S-001", "A", 1, 1, 999);
    EXPECT_TRUE(repo.Update(updated));

    EXPECT_EQ(repo.FindById("S-001")->GetStock(), 999);
}

TEST(InMemoryRepositoryTest, UpdateReturnsFalseWhenEntityDoesNotExist) {
    SampleRepo repo;
    EXPECT_FALSE(repo.Update(Sample("missing", "A", 1, 1, 1)));
}

TEST(InMemoryRepositoryTest, RemoveDeletesEntity) {
    SampleRepo repo;
    repo.Add(Sample("S-001", "A", 1, 1, 1));

    EXPECT_TRUE(repo.Remove("S-001"));
    EXPECT_FALSE(repo.FindById("S-001").has_value());
    EXPECT_FALSE(repo.Remove("S-001"));
}

TEST(InMemoryRepositoryTest, FindFiltersByPredicate) {
    SampleRepo repo;
    repo.Add(Sample("S-001", "실리콘 웨이퍼", 1, 1, 1));
    repo.Add(Sample("S-002", "GaN 에피택셜", 1, 1, 1));

    auto matches = repo.Find([](const Sample& s) { return s.GetName().find("실리콘") != std::string::npos; });

    ASSERT_EQ(matches.size(), 1u);
    EXPECT_EQ(matches.front().GetId(), "S-001");
}

} // namespace
