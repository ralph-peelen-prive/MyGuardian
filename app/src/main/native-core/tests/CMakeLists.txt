include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0 # Gebruik een specifieke versie voor stabiliteit
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(GuardianCoreTests
    testGuardianStateManager.cpp
    testGuardianRepository.cpp
)

target_link_libraries(GuardianCoreTests
    GuardianCore
    gtest
    gtest_main    
)

add_test(
    NAME GuardianCoreTests
    COMMAND GuardianCoreTests
)
enable_sanitizers(GuardianCoreTests)