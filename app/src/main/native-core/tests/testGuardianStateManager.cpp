#include <gtest/gtest.h>

#include <thread>

#include "GuardianStateManager.h"

TEST(GuardianStateManagerTest, StoresHistory)
{
  GuardianStateManager mgr;

  mgr.updateState(SafetyLevel::SAFE, 1.0, 2.0);
  mgr.updateState(SafetyLevel::UNSAFE, 3.0, 4.0);

  auto history = mgr.history();

  ASSERT_EQ(history.size(), 2);
  EXPECT_EQ(history[0].level, SafetyLevel::SAFE);
  EXPECT_EQ(history[1].level, SafetyLevel::UNSAFE);
}

TEST(GuardianStateManagerTest, ThreadSafeUpdates)
{
  GuardianStateManager mgr;

  auto worker = [&mgr]()
  {
    for (int i = 0; i < 1000; ++i)
    {
      mgr.updateState(SafetyLevel::SAFE, 0.0, 0.0);
    }
  };

  std::thread t1(worker);
  std::thread t2(worker);

  t1.join();
  t2.join();

  auto history = mgr.history();
  EXPECT_EQ(history.size(), 2000);
}