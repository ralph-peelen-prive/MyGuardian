#pragma once
#include <chrono>
#include <mutex>
#include <string>
#include <vector>

#include "GuardianRepository.h"

enum class SafetyLevel
{
  SAFE = 0,
  LESS_SAFE = 1,
  UNSAFE = 2
};

struct GuardianEvent
{
  std::string state;
  long timestamp;
};

struct GuardianEntry
{
  SafetyLevel level;
  double latitude;
  double longitude;
  std::chrono::system_clock::time_point timestamp;
};

class GuardianStateManager
{
 public:
  explicit GuardianStateManager(std::unique_ptr<GuardianRepository> repo);

  void updateState(SafetyLevel level, double lat, double lon);

  void addEvent(const std::string& state, long timestamp);
  std::vector<GuardianEntry> history() const;
  std::vector<GuardianEvent> historyEvents() const;

 private:
  mutable std::mutex mtx;
  std::vector<GuardianEvent> events;
  std::vector<GuardianEntry> entries;
  std::unique_ptr<GuardianRepository> repository;
};
