#include "GuardianStateManager.h"

GuardianStateManager::GuardianStateManager(
    std::unique_ptr<GuardianRepository> repo)
    : repository(std::move(repo))
{
}
void GuardianStateManager::updateState(SafetyLevel level,
                                       double lat,
                                       double lon)
{
  std::lock_guard<std::mutex> lock(mtx);
  GuardianEntry entry{
      level,
      lat,
      lon,
      std::chrono::system_clock::now()};

  {
    std::lock_guard<std::mutex> lock(mtx);
    entries.push_back(entry);
  }

  if (repository)
  {
    repository->insert(entry);
  }
}

void GuardianStateManager::addEvent(const std::string& state, long timestamp)
{
  std::lock_guard<std::mutex> lock(mtx);
  events.push_back({state, timestamp});
}

std::vector<GuardianEntry> GuardianStateManager::history() const
{
  std::lock_guard<std::mutex> lock(mtx);
  return entries;
}

std::vector<GuardianEvent> GuardianStateManager::historyEvents() const
{
  std::lock_guard<std::mutex> lock(mtx);
  return events;
}
