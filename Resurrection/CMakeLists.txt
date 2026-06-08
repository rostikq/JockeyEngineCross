cmake_minimum_required(VERSION 4.1)
project(ProjectResurrection)

set(CMAKE_CXX_STANDARD 20)


add_executable(ProjectResurrection
        src/main.cpp
        src/states/GameState.cpp
        src/states/GameState.h)


target_link_libraries(ProjectResurrection PRIVATE JockeyEngine)