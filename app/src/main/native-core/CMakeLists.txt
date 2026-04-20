cmake_minimum_required(VERSION 3.16)
project(guardian_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include("./.cmakecommon/helpers.cmake")
#set(ENABLE_ASAN ON)
#set(ENABLE_TSAN ON)
#set(ENABLE_UBSAN ON)

add_subdirectory(src)
add_subdirectory(tests)
