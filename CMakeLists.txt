cmake_minimum_required(VERSION 4.4)
project(resonance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(common_flags INTERFACE)
target_compile_options(common_flags INTERFACE -Werror -Wall -Wextra -freflection)

add_library(resonance INTERFACE)
target_include_directories(resonance INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(research_examples examples/research.cpp)
target_link_libraries(research_examples PRIVATE common_flags)

find_package(GTest REQUIRED)
enable_testing()
include(GoogleTest)
add_executable(resonance_tests
  tests/main.cpp
)
target_link_libraries(resonance_tests
  PRIVATE resonance common_flags GTest::gtest_main)
target_compile_definitions(resonance_tests PRIVATE
  ITCH_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")
gtest_discover_tests(resonance_tests DISCOVERY_MODE PRE_TEST)

add_executable(app
  app/main.cpp
)
target_link_libraries(app PRIVATE resonance common_flags)
