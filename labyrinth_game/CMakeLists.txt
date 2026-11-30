cmake_minimum_required(VERSION 4.3)
project(labyrinth_game)

set(CMAKE_CXX_STANDARD 17)

add_executable(labyrinth_game main.cpp
        Entity.cpp
        Player.cpp
        Door.cpp
        Maze.cpp
        Game.cpp
        Position.h
        Entity.h
        Player.h
        Door.h
        Maze.h
        Game.h
)
