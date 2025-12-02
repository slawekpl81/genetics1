cmake_minimum_required(VERSION 3.30)
project(genetics1)

set(CMAKE_CXX_STANDARD 23)

add_executable(genetics1 src/main.cpp
        include/maze_generator.cpp
        include/maze_generator.h
        include/slk_defs.h
        include/genetic.cpp
        include/genetic.h)
