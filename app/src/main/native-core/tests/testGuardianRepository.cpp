#include <gtest/gtest.h>

#include <filesystem>

#include "GuardianRepository.h"

TEST(GuardianRepositoryTest, InsertAndLoad)
{
  std::string dbPath = "test.db";
  std::filesystem::remove(dbPath);

  GuardianRepository repo(dbPath);

  GuardianEntry entry{
      SafetyLevel::SAFE,
      1.23,
      4.56,
      std::chrono::system_clock::now()};

  repo.insert(entry);

  auto all = repo.loadAll();

  ASSERT_EQ(all.size(), 1);
  EXPECT_EQ(all[0].level, SafetyLevel::SAFE);
  EXPECT_NEAR(all[0].latitude, 1.23, 0.0001);

  std::filesystem::remove(dbPath);
}
