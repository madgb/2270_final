cmake_minimum_required(VERSION 3.16)
project(bloom_filter_cli CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bloom_filter_cli
    src/main.cpp
    src/bloom_filter.cpp
    src/hash.cpp
    src/url_normalize.cpp
)

target_include_directories(bloom_filter_cli PRIVATE src)
