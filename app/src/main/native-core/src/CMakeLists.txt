cmake_minimum_required(VERSION 3.22)
project(myguardian)

add_library(GuardianCore SHARED
  GuardianStateManager.cpp
  GuardianCore.cpp
  GuardianRepository.cpp
)

target_include_directories(GuardianCore PUBLIC .)
# Zoek de log library alleen als we de Android NDK gebruiken
if(ANDROID)
    find_library(log-lib log)
    message(STATUS "Android Log library pad: ${log-lib}")
else()
    message(STATUS "Building for Host (Linux) - Skipping Android log library")
endif()

# Link de library alleen als hij gevonden is
if(log-lib)
  target_link_libraries(GuardianCore
    ${log-lib}
  )
endif()

find_package(SQLite3 REQUIRED)

target_link_libraries(GuardianCore
    SQLite::SQLite3
)

enable_sanitizers(GuardianCore)
