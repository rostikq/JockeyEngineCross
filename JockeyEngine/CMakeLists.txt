cmake_minimum_required(VERSION 4.1)
project(JockeyEngine CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(GladGL STATIC src/misc/glad.c)
target_include_directories(GladGL PUBLIC ${CMAKE_SOURCE_DIR}/libs/include)


add_library(JockeyEngine SHARED src/JEngineDLL.h
src/core/Engine.h
src/core/Engine.cpp
        src/pch.h
        src/core/State.cpp
        src/core/State.h
        src/core/WindowHandler.cpp
        src/core/WindowHandler.h
        src/resource/IResource.h
        src/core/ResourceManager.cpp
        src/core/ResourceManager.h
        src/resource/Shader.h
        src/resource/Shader.cpp
        src/resource/DefaultShader.h
        src/world/World.cpp
        src/world/World.h
        src/world/Entity.cpp
        src/world/Entity.h
        src/misc/Vector.h
        src/core/Logger.cpp
        src/core/Logger.h
        src/resource/Texture.cpp
        src/resource/Texture.h
        src/misc/stb_image.cpp
        src/core/Timer.cpp
        src/core/Timer.h
        src/core/Event.h
        src/core/IListener.h
        src/core/InputHandler.cpp
        src/core/InputHandler.h
        src/core/EventManager.cpp
        src/core/EventManager.h
        src/core/events/sysEvents/ViewportChangedEvent.h
        src/world/Camera.cpp
        src/world/Camera.h
        src/core/RenderContext.h
        src/core/events/EventType.h
)

set_target_properties(
        JockeyEngine PROPERTIES
        OUTPUT_NAME "JockeyEngine"
        PREFIX ""
        DEBUG_POSTFIX "_d"
)
find_package(assimp CONFIG REQUIRED)
find_package(Stb REQUIRED)


target_include_directories(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/)
target_include_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/include)
target_include_directories(JockeyEngine PRIVATE ${Stb_INCLUDE_DIR})

target_link_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/libs)
target_link_libraries(JockeyEngine PUBLIC glfw3)
target_link_libraries(JockeyEngine PRIVATE GladGL)
target_link_libraries(JockeyEngine PUBLIC assimp::assimp)

target_compile_definitions(JockeyEngine PRIVATE JE_EXPORTS)

target_precompile_headers(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h)