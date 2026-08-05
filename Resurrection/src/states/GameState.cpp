//
// Created by rostikq on 6/8/2026.
//
#include "GameState.h"

#include "../game/controllers/FPSController.h"
#include "core/Engine.h"
#include "core/ResourceManager.h"
#include "resource/Texture.h"
#include "ui/Sprite.h"
#include "world/Entity.h"
#include "world/entities/MeshObject.h"

GameState::GameState(JE::Engine &engine) : State(engine),
                                           m_canvas(m_engine.GetEventManager()),
m_camera(Vector3(0,0,-5)),
m_eventManager(m_engine.GetEventManager()){
    std::cout << "Resurrection GameState has constructed\n";
}

void GameState::Initialize() {


    JE::ResourceManager::GetInstance().AddResource("default_color",
        JE::Shader::LoadFromFile(
            "resources/shaders/default_color_v.glsl",
            "resources/shaders/default_color_f.glsl"));

    JE::ResourceManager::GetInstance().AddResource("t_jockey_logo", JE::Texture::LoadFromFile("resources/textures/jockey_logo.png"));


    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world, nullptr, nullptr);
    m_controller = m_world.CreateEntity<FPSController>(Vector3(0,0,-5), &m_world, &m_camera);

    m_world.GetEntity(0).lock()->Rotate(Vector3(0,180,0));

    auto sprite = std::make_shared<JE::Sprite>(m_eventManager, Vector2(50, 430), Vector2(100,100),
        JE::ResourceManager::GetInstance().GetResource<JE::Texture>("t_jockey_logo"));
    m_canvas.AddElement(sprite);

    State::Initialize();
    JE::Logger::Log("Resurrection GameState has initialized");
}

void GameState::Update(double deltaTime) {
    m_world.Update(deltaTime);
}
void GameState::Render() {
    m_world.Render(m_camera);
    m_canvas.Render();
}

GameState::~GameState() {
}
