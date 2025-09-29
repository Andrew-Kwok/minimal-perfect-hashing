cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 23)
project(perfect_hashing)

include(FetchContent)

FetchContent_Declare(
  xxhash_proj
  GIT_REPOSITORY https://github.com/Cyan4973/xxHash.git
  GIT_TAG        v0.8.3
)

FetchContent_GetProperties(xxhash_proj)
if(NOT xxhash_proj_POPULATED)
  FetchContent_Populate(xxhash_proj)
  add_library(xxhash INTERFACE)
  target_include_directories(xxhash INTERFACE ${xxhash_proj_SOURCE_DIR})
  target_compile_definitions(xxhash INTERFACE XXH_INLINE_ALL)
  add_library(xxhash::xxhash ALIAS xxhash)
endif()

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  google_benchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG        v1.9.4
)
FetchContent_MakeAvailable(google_benchmark)

add_library(static_hash INTERFACE)
target_include_directories(static_hash INTERFACE static_hash.h)
target_link_libraries(static_hash INTERFACE xxhash::xxhash)

add_executable(perfect_hashing main.cpp)
target_link_libraries(perfect_hashing PRIVATE static_hash)

add_executable(my_bench main_bench.cpp)
target_link_libraries(my_bench PRIVATE static_hash benchmark::benchmark benchmark::benchmark_main)
