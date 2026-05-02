cmake_minimum_required(VERSION 3.10)
project(pathfinder_wasm)

set(CMAKE_CXX_STANDARD 11)

if (DEFINED ENV{EMSCRIPTEN})
    message(STATUS "Building for Emscripten")
    set(CMAKE_EXECUTABLE_SUFFIX ".js")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")
endif()

add_library(pathfinder STATIC
    src/common.h
    src/astar.h
    src/astar.cpp
    src/dijkstra.h
    src/dijkstra.cpp
    src/bfs.h
    src/bfs.cpp
    src/bindings.cpp
)

target_include_directories(pathfinder PUBLIC src)
