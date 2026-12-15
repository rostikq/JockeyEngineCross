cmake_minimum_required(VERSION 4.1)
project(ProjectResurrection)

set(CMAKE_CXX_STANDARD 20)

if(MSVC)
    add_compile_options(/utf-8)
endif()


add_executable(ProjectResurrection
        src/main.cpp
        src/states/GameState.cpp
        src/states/GameState.h
        src/game/input/IControllable.h
        src/game/input/PlayerInput.h
        src/states/server/TestServerState.cpp
        src/states/server/TestServerState.h
        src/states/server/TestServerState.h
        src/states/client/TestClientState.cpp
        src/states/client/TestClientState.h
        src/states/TestMenu.cpp
        src/states/TestMenu.h
)




target_link_libraries(ProjectResurrection PRIVATE JockeyEngine)

if(WIN32)
    add_custom_command(TARGET ProjectResurrection POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ProjectResurrection>
            $<TARGET_FILE_DIR:ProjectResurrection>
            COMMAND_EXPAND_LISTS
    )
endif()