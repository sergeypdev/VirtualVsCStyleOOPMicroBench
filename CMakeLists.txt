cmake_minimum_required(VERSION 3.15)
project(VirtualBench LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(benchmark REQUIRED)

add_executable(Main main.cpp)

target_link_libraries(Main benchmark::benchmark)
