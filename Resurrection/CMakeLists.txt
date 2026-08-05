cmake_minimum_required(VERSION 4.1)
project(ProjectResurrection)

set(CMAKE_CXX_STANDARD 20)


add_executable(ProjectResurrection
        src/main.cpp
        src/states/GameState.cpp
        src/states/GameState.h
        src/game/controllers/FPSController.cpp
        src/game/controllers/FPSController.h
        src/game/input/IControllable.h
        src/game/input/PlayerInput.h)


target_link_libraries(ProjectResurrection PRIVATE JockeyEngine)