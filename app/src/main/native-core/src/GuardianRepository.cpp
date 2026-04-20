#include "GuardianRepository.h"

#include <sqlite3.h>

#include <stdexcept>

GuardianRepository::GuardianRepository(const std::string& dbPath)
    : m_dbPath(dbPath)
{
  open();
  createSchema();
}

GuardianRepository::~GuardianRepository()
{
  if (m_db)
  {
    sqlite3_close(m_db);
  }
}

void GuardianRepository::open()
{
  if (sqlite3_open(m_dbPath.c_str(), &m_db) != SQLITE_OK)
  {
    throw std::runtime_error("Failed to open database");
  }
}

void GuardianRepository::createSchema()
{
  const char* sql =
      "CREATE TABLE IF NOT EXISTS guardian_history_entry ("
      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "level INTEGER NOT NULL,"
      "latitude REAL NOT NULL,"
      "longitude REAL NOT NULL,"
      "timestamp_ms INTEGER NOT NULL);";

  char* err = nullptr;
  if (sqlite3_exec(m_db, sql, nullptr, nullptr, &err) != SQLITE_OK)
  {
    std::string msg = err;
    sqlite3_free(err);
    throw std::runtime_error(msg);
  }
}

void GuardianRepository::insert(const GuardianEntry& entry)
{
  std::lock_guard<std::mutex> lock(mtx);

  const char* sql =
      "INSERT INTO guardian_history_entry "
      "(level, latitude, longitude, timestamp_ms) "
      "VALUES (?, ?, ?, ?);";

  sqlite3_stmt* stmt;
  sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);

  sqlite3_bind_int(stmt, 1, static_cast<int>(entry.level));
  sqlite3_bind_double(stmt, 2, entry.latitude);
  sqlite3_bind_double(stmt, 3, entry.longitude);
  sqlite3_bind_int64(
      stmt,
      4,
      std::chrono::duration_cast<std::chrono::milliseconds>(
          entry.timestamp.time_since_epoch())
          .count());

  sqlite3_step(stmt);
  sqlite3_finalize(stmt);
}

std::vector<GuardianEntry> GuardianRepository::loadAll() const
{
  std::lock_guard<std::mutex> lock(mtx);

  const char* sql =
      "SELECT level, latitude, longitude, timestamp_ms "
      "FROM guardian_history_entry ORDER BY timestamp_ms ASC;";

  sqlite3_stmt* stmt;
  sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);

  std::vector<SafetyEntry> result;

  while (sqlite3_step(stmt) == SQLITE_ROW)
  {
    SafetyEntry entry;
    entry.level =
        static_cast<SafetyLevel>(sqlite3_column_int(stmt, 0));
    entry.latitude = sqlite3_column_double(stmt, 1);
    entry.longitude = sqlite3_column_double(stmt, 2);

    entry.timestamp =
        std::chrono::system_clock::time_point(
            std::chrono::milliseconds(
                sqlite3_column_int64(stmt, 3)));

    result.push_back(entry);
  }

  sqlite3_finalize(stmt);
  return result;
}
