//
// Created by rostikq on 6/8/2026.
//
#include "GameState.h"

#include "core/ResourceManager.h"
#include "resource/Texture.h"
#include "world/Entity.h"

GameState::GameState(JE::Engine &engine) : JE::State(engine) {
    std::cout << "Resurrection GameState has constructed\n";
}

void GameState::Initialize() {

    m_camera = new JE::Camera(Vector3(0,0,-5));

    JE::ResourceManager::GetInstance().AddResource("default_color",
        JE::Shader::LoadFromFile(
            "resources/shaders/default_color_v.glsl",
            "resources/shaders/default_color_f.glsl"));

    JE::ResourceManager::GetInstance().AddResource("birbear",
        JE::Texture::LoadFromFile("resources/textures/birbear.png"));


    m_world.CreateEntity<JE::Entity>(Vector3(0,0,0), &m_world);
    auto entity = m_world.GetEntity(0);


    State::Initialize();
    JE::Logger::Log("Resurrection GameState has initialized");
}

void GameState::Update() {
    // TODO implement game update
}
void GameState::Render() {
    // TODO implement game render
}

GameState::~GameState() {
    delete m_camera;
}
