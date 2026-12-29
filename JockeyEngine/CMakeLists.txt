cmake_minimum_required(VERSION 4.1)
project(JockeyEngine CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(GladGL STATIC src/misc/glad.c
        src/core/events/sysEvents/CursorPosCallback.h
        src/resource/anim/Bone.cpp
        src/networking/misc/DisconnectionReason.h)
target_include_directories(GladGL PUBLIC ${CMAKE_SOURCE_DIR}/libs/include)


add_library(JockeyEngine SHARED src/JEngineDLL.h
src/core/Engine.h
src/core/Engine.cpp
        src/pch.h
        src/core/State.cpp
        src/core/State.h
        src/core/OpenGLContext.cpp
        src/core/OpenGLContext.h
        src/resource/IResource.h
        src/core/ResourceManager.cpp
        src/core/ResourceManager.h
        src/resource/Shader.h
        src/resource/Shader.cpp
        src/resource/DefaultShader.h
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
        src/core/RenderContext.h
        src/core/events/EventType.h
        src/resource/Model.cpp
        src/resource/Model.h
        src/resource/Mesh.cpp
        src/resource/Mesh.h
        src/resource/DefaultModel.h
        src/resource/Font.cpp
        src/resource/Font.h
        src/misc/stb_truetype.cpp
        src/resource/DefaultTexture.h
        src/core/events/sysEvents/KeyChangedEvent.h
        src/core/AudioSystem.cpp
        src/core/AudioSystem.h
        src/resource/AudioSample.cpp
        src/resource/AudioSample.h
        src/misc/dr_wav.cpp
        src/core/physics/PhysicsSystem.cpp
        src/core/physics/PhysicsSystem.h
        src/core/physics/PhysicsTrace.h
        src/core/physics/AssertFailed.h
        src/core/physics/PhysicsLayers.h
        src/core/physics/PhysicsContactListener.cpp
        src/core/physics/PhysicsContactListener.h
        src/core/physics/CollisionInfo.h
        src/resource/MeshCollider.cpp
        src/resource/SkinnedMesh.cpp
        src/resource/SkinnedModel.cpp
        src/resource/anim/Animation.cpp
        src/scene/Scene.cpp
        src/scene/Scene.h
        src/scene/ecs/EntityHandle.cpp
        src/scene/ecs/EntityHandle.h
        src/scene/ecs/IComponent.h
        src/scene/components/test/TestComponent.cpp
        src/scene/components/test/TestComponent.h
        src/scene/components/TransformComponent.cpp
        src/scene/components/TransformComponent.h
        src/misc/Serialisation.h
        src/scene/components/renderer/ProjectionCameraComponent.cpp
        src/scene/components/renderer/ProjectionCameraComponent.h
        src/scene/events/PositionNewEvent.h
        src/scene/events/RotationNewEvent.h
        src/scene/events/ScaleNewEvent.h
        src/scene/WorldRenderer.cpp
        src/scene/WorldRenderer.h
        src/scene/components/renderable/RenderableComponent.h
        src/scene/components/renderable/RenderableComponent.h
        src/scene/components/renderable/BillboardRenderComponent.h
        src/scene/components/renderable/BillboardRenderComponent.cpp
        src/networking/ServerImpl.cpp
        src/networking/ServerImpl.h
        src/networking/ClientImpl.cpp
        src/networking/ClientImpl.h
        src/scene/UIRenderer.cpp
        src/scene/UIRenderer.h
        src/scene/ui-components/renderable/UISpriteComponent.cpp
        src/scene/ui-components/renderable/UISpriteComponent.h
        src/scene/ui-components/UITransformComponent.cpp
        src/scene/ui-components/UITransformComponent.h
        src/scene/ui-components/renderable/UITextComponent.cpp
        src/scene/ui-components/renderable/UITextComponent.h
        src/networking/packets/PacketHeader.h
        src/networking/packets/PacketType.h
        src/core/ByteBuffer.cpp
        src/core/ByteBuffer.h
        src/scene/ComponentStorage.cpp
        src/scene/ComponentStorage.h
        src/scene/IComponentStorage.h
        src/scene/components/renderable/ModelRenderComponent.cpp
        src/scene/components/renderable/ModelRenderComponent.h
        src/scene/components/GlobalLightComponent.cpp
        src/scene/components/GlobalLightComponent.h
        src/scene/components/lighting/PointLight.cpp
        src/scene/components/lighting/PointLight.h
        src/scene/events/TransformMatrixChangeEvent.h
        src/scene/events/TransformMatrixChangeEvent.h
        src/scene/components/Skybox.cpp
        src/scene/components/Skybox.h
)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")

if(MSVC)
    add_compile_options(/utf-8)
endif()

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
find_package(GameNetworkingSockets CONFIG REQUIRED)


target_include_directories(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/)
target_include_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/include)
target_include_directories(JockeyEngine PRIVATE ${Stb_INCLUDE_DIR})

target_link_directories(JockeyEngine PUBLIC ${CMAKE_SOURCE_DIR}/libs/libs)
target_link_libraries(JockeyEngine PUBLIC glfw3)
target_link_libraries(JockeyEngine PRIVATE GladGL)
target_link_libraries(JockeyEngine PUBLIC assimp::assimp)
target_link_libraries(JockeyEngine PRIVATE OpenAL::OpenAL)
target_link_libraries(JockeyEngine PRIVATE Jolt::Jolt)
target_link_libraries(JockeyEngine PUBLIC GameNetworkingSockets::GameNetworkingSockets)
target_compile_definitions(JockeyEngine PRIVATE JE_EXPORTS)

target_compile_definitions(JockeyEngine PRIVATE GLAD_GLAPI_EXPORT GLAD_GLAPI_EXPORT_BUILD)

target_compile_definitions(JockeyEngine INTERFACE GLAD_GLAPI_EXPORT)

target_precompile_headers(JockeyEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h)

add_custom_command(
        TARGET JockeyEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:JockeyEngine> "C:/Projects/Game Engines/JockeyEngineCross/cmake-build-debug/Resurrection"
)