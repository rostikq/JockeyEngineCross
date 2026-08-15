cmake_minimum_required(VERSION 4.1)
project(JockeyEngine CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(GladGL STATIC src/misc/glad.c
        src/core/events/sysEvents/CursorPosCallback.h)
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
        src/resource/Model.cpp
        src/resource/Model.h
        src/resource/Mesh.cpp
        src/resource/Mesh.h
        src/world/entities/MeshObject.cpp
        src/world/entities/MeshObject.h
        src/world/IRenderable.h
        src/resource/DefaultModel.h
        src/resource/Font.cpp
        src/resource/Font.h
        src/ui/Canvas.cpp
        src/ui/Canvas.h
        src/ui/UIElement.cpp
        src/ui/UIElement.h
        src/misc/stb_truetype.cpp
        src/ui/Sprite.cpp
        src/ui/Sprite.h
        src/resource/DefaultTexture.h
        src/world/IUpdatable.h
        src/ui/UIString.cpp
        src/ui/UIString.h
        src/core/events/sysEvents/KeyChangedEvent.h
        src/core/AudioSystem.cpp
        src/core/AudioSystem.h
        src/resource/AudioSample.cpp
        src/resource/AudioSample.h
        src/misc/dr_wav.cpp
        src/world/AudioListener.cpp
        src/world/AudioListener.h
        src/world/AudioSource.cpp
        src/world/AudioSource.h
        src/core/physics/PhysicsSystem.cpp
        src/core/physics/PhysicsSystem.h
        src/core/physics/PhysicsTrace.h
        src/core/physics/AssertFailed.h
        src/core/physics/PhysicsLayers.h
        src/world/Component.h
        src/world/components/Rigidbody.cpp
        src/world/components/Rigidbody.h
        src/world/components/BoxCollider.cpp
        src/world/components/BoxCollider.h
        src/world/components/Collider.h
        src/core/physics/PhysicsContactListener.cpp
        src/core/physics/PhysicsContactListener.h
        src/core/physics/CollisionInfo.h
        src/world/DirectionalLight.cpp
        src/world/DirectionalLight.h
)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")

set_target_properties(
        JockeyEngine PROPERTIES
        OUTPUT_NAME "JockeyEngine"
        PREFIX ""
        DEBUG_POSTFIX "_d"
)
find_package(Stb REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(OpenAL CONFIG REQUIRED)
find_package(Jolt CONFIG REQUIRED)


target_include_directories(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/)
target_include_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/include)
target_include_directories(JockeyEngine PRIVATE ${Stb_INCLUDE_DIR})

target_link_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/libs)
target_link_libraries(JockeyEngine PUBLIC glfw3)
target_link_libraries(JockeyEngine PRIVATE GladGL)
target_link_libraries(JockeyEngine PUBLIC assimp::assimp)
target_link_libraries(JockeyEngine PRIVATE OpenAL::OpenAL)
target_link_libraries(JockeyEngine PRIVATE Jolt::Jolt)
target_compile_definitions(JockeyEngine PRIVATE JE_EXPORTS)

target_compile_definitions(JockeyEngine PRIVATE GLAD_GLAPI_EXPORT GLAD_GLAPI_EXPORT_BUILD)

target_compile_definitions(JockeyEngine INTERFACE GLAD_GLAPI_EXPORT)

target_precompile_headers(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h)

add_custom_command(
        TARGET JockeyEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:JockeyEngine> "C:/Projects/Game Engines/JockeyEngineCross/cmake-build-debug/Resurrection"
)