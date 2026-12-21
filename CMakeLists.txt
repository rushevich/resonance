cmake_minimum_required(VERSION 4.4)
project(resonance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(RESONANCE_BUILD_RESEARCH "Build research examples" OFF)
option(RESONANCE_BUILD_TESTS "Build tests (gtest)" ON)
option(RESONANCE_BUILD_BENCHMARKS "Build benchmarks (gbenchmark)" ON)
option(RESONANCE_BUILD_APP "Build app (for other types of testing)" OFF)

add_library(common_flags INTERFACE)
target_compile_options(common_flags INTERFACE -Werror -Wall -Wextra
                                              -freflection)

add_library(resonance INTERFACE)
target_include_directories(
  resonance INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
                      $<INSTALL_INTERFACE:include>)

if(RESONANCE_BUILD_RESEARCH)
  add_executable(research_examples examples/research.cpp)
  target_link_libraries(research_examples PRIVATE common_flags)
endif()

if(RESONANCE_BUILD_TESTS)
  find_package(GTest REQUIRED)
  enable_testing()
  include(GoogleTest)
  add_executable(resonance_tests tests/enum.cpp tests/structs.cpp)
  target_link_libraries(resonance_tests PRIVATE resonance common_flags
                                                GTest::gtest_main)
  target_compile_definitions(
    resonance_tests PRIVATE ITCH_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")
  gtest_discover_tests(resonance_tests DISCOVERY_MODE PRE_TEST)
endif()

if(RESONANCE_BUILD_APP)
  add_executable(app app/main.cpp)
  target_link_libraries(app PRIVATE resonance common_flags)
endif()

if(RESONANCE_BUILD_BENCHMARKS)
  find_package(benchmark REQUIRED)

  add_executable(resonance_bench benchmarks/enum.cpp benchmarks/format.cpp)
  target_link_libraries(resonance_bench PRIVATE resonance common_flags
                                                benchmark::benchmark_main)
endif()
