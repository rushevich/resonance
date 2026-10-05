cmake_minimum_required(VERSION 4.4)
project(resonance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(common_flags INTERFACE)
target_compile_options(common_flags INTERFACE -Werror -Wall -freflection)
add_executable(research_examples examples/research.cpp)
target_link_libraries(research_examples PRIVATE common_flags)
