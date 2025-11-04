cmake_minimum_required(VERSION 4.0)
project(geom)

set(CMAKE_CXX_STANDARD 26)

add_executable(geom
        QuickHull.cpp
        structs/vec2.cpp
        structs/vec2.h
        generators/Vec2RandGenerator.cpp
        generators/Vec2RandGenerator.h
        logger/Logger.cpp
        logger/Logger.h
        fileWriter/FIleWriter.cpp
)
