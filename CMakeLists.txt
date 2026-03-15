cmake_minimum_required(VERSION 3.10)
project(titan-kv)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -mavx2 -Wall -fPIC")

include_directories(include)

# Find threads
find_package(Threads REQUIRED)

# Source files
set(SOURCES
    src/db_impl.cc
    src/status.cc
    src/vlog.cc
    src/env_posix.cc
    util/arena.cc
)

# Main Library
add_library(titan SHARED ${SOURCES})
target_link_libraries(titan Threads::Threads)

# Benchmark Tool
add_executable(titan_benchmark tests/benchmark.cc)
target_link_libraries(titan_benchmark titan)
