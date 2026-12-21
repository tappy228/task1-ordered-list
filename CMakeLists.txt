cmake_minimum_required(VERSION 3.14)
project(task1_ordered_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(linked_list linked_list.cpp)
target_include_directories(linked_list PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(task1 task1.cpp)
target_link_libraries(task1 PRIVATE linked_list)

enable_testing()
add_executable(task1_tests tests/task1_test.cpp)
target_link_libraries(task1_tests PRIVATE linked_list GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(task1_tests)
