#pragma once

#include <mutex>
#include <string>
#include <vector>

#include "GuardianStateManager.h"

struct sqlite3;

class GuardianRepository
{
 public:
  explicit GuardianRepository(const std::string& dbPath);
  ~GuardianRepository();

  void insert(const GuardianEntry& entry);
  std::vector<GuardianEntry> loadAll() const;

 private:
  void open();
  void createSchema();

  std::string dbPath;
  sqlite3* db{nullptr};
  mutable std::mutex mtx;
};
