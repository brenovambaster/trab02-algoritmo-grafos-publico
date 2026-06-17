cmake_minimum_required(VERSION 3.14)
project(PuzzleSolver CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
    add_compile_options(/W4 /O2 /utf-8)
else()
    add_compile_options(-Wall -Wextra -O3)
endif()

set(SOURCES
    src/main.cpp
    src/puzzle/state.cpp
    src/algorithms/astar.cpp
    src/algorithms/idaStar.cpp
)

add_executable(puzzle_solver ${SOURCES})
target_include_directories(puzzle_solver PRIVATE src)

# Copy instances to build dir
file(COPY instances/ DESTINATION ${CMAKE_BINARY_DIR}/instances)
