cmake_minimum_required(VERSION 3.20...4.3)

project(wordcount_four_ways LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build optimized by default, so that benchmarks are meaningful.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(wordcount_serial serial/main.cpp)
target_compile_options(wordcount_serial PRIVATE -Wall -Wextra -Wpedantic)
