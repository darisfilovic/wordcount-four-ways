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
target_include_directories(wordcount_serial PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common)
target_compile_options(wordcount_serial PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()

add_test(
  NAME serial_small
  COMMAND ${CMAKE_COMMAND}
    -DPROGRAM=$<TARGET_FILE:wordcount_serial>
    -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/small.txt
    -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/small_expected.txt
    -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_test.cmake
)

# Find the compiler's OpenMP support. REQUIRED = stop with an error if there is none.
find_package(OpenMP REQUIRED)

# Build the program `wordcount_openmp` from this source file.
add_executable(wordcount_openmp openmp/main.cpp)

# Where to search for our header wordcount.hpp (same as -Icommon).
target_include_directories(wordcount_openmp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common)

# Ask the compiler for more warnings.
target_compile_options(wordcount_openmp PRIVATE -Wall -Wextra -Wpedantic)

# Turn on OpenMP for this program (same as -fopenmp).
target_link_libraries(wordcount_openmp PRIVATE OpenMP::OpenMP_CXX)

# Run the same small test with 1, 2, 3 and 8 threads.
# 3 is there on purpose: the text does not divide evenly into 3 parts.
foreach(threads 1 2 3 8)
  add_test(
    NAME openmp_small_${threads}
    COMMAND ${CMAKE_COMMAND}
      -DPROGRAM=$<TARGET_FILE:wordcount_openmp>
      -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/small.txt
      -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/small_expected.txt
      -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_test.cmake
  )
  # Set the environment variable only for this test.
  set_tests_properties(openmp_small_${threads} PROPERTIES ENVIRONMENT OMP_NUM_THREADS=${threads})
endforeach()
