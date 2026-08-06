//
// Created by rostikq on 6/8/2026.
//
#include "GameState.h"

#include "../game/controllers/FPSController.h"
#include "core/Engine.h"
#include "core/ResourceManager.h"
#include "core/events/sysEvents/KeyChangedEvent.h"
#include <core/EventManager.h>

#include "core/events/sysEvents/CursorPosCallback.h"
#include "resource/Font.h"
#include "resource/Texture.h"
#include "resource/Model.h"
#include "ui/Sprite.h"
#include "ui/UIString.h"
#include "world/Entity.h"
#include "world/entities/MeshObject.h"

GameState::GameState(JE::Engine &engine) : State(engine),
                                           m_canvas(m_engine.GetEventManager()),
m_camera(Vector3(0,0,-5)),
m_eventManager(m_engine.GetEventManager()){
    std::cout << "Resurrection GameState has constructed\n";
    m_eventManager.AddListener(this);
}

void GameState::Initialize() {
    JE::ResourceManager& r_m = JE::ResourceManager::GetInstance();

    JE::ResourceManager::GetInstance().AddResource("default_color",
        JE::Shader::LoadFromFile(
            "resources/shaders/default_color_v.glsl",
            "resources/shaders/default_color_f.glsl"));


    JE::ResourceManager::GetInstance().AddResource("t_jockey_logo", JE::Texture::LoadFromFile("resources/textures/jockey_logo.png"));

    r_m.AddResource("t_mud", JE::Texture::LoadFromFile("resources/textures/mud.jpg"));
    r_m.AddResource("t_grave", JE::Texture::LoadFromFile("resources/textures/grave.jpg"));
    r_m.AddResource("t_rock", JE::Texture::LoadFromFile("resources/textures/rocks.jpg"));
    r_m.AddResource("t_wood", JE::Texture::LoadFromFile("resources/textures/wood.jpg"));
    r_m.AddResource("t_skybox", JE::Texture::LoadFromFile("resources/textures/skybox.jpg"));


    JE::ResourceManager::GetInstance().AddResource("m_grassdemo", JE::Model::LoadFromFile("resources/models/grass_demo.fbx"));
    auto junjurik = r_m.GetResource<JE::Model>("m_grassdemo");
    junjurik->SetTextureForAllMeshes(r_m.GetResource<JE::Texture>("t_mud"));

    JE::ResourceManager::GetInstance().AddResource("m_gravedemo", JE::Model::LoadFromFile("resources/models/grave_demo.fbx"));

    r_m.GetResource<JE::Model>("m_gravedemo")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_grave"));

    JE::ResourceManager::GetInstance().AddResource("m_treedemo", JE::Model::LoadFromFile("resources/models/tree_demo.fbx"));
    r_m.GetResource<JE::Model>("m_treedemo")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_wood"));

    JE::ResourceManager::GetInstance().AddResource("m_skybox", JE::Model::LoadFromFile("resources/models/skybox.fbx"));
    r_m.GetResource<JE::Model>("m_skybox")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_skybox"));

    JE::ResourceManager::GetInstance().AddResource("m_rockdemo", JE::Model::LoadFromFile("resources/models/rock_demo.fbx"));
    r_m.GetResource<JE::Model>("m_rockdemo")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_rock"));
    r_m.AddResource("f_galafera",std::make_shared<JE::Font>("resources/fonts/Galafera.ttf"));

   //m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world, nullptr, nullptr);
    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_grassdemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(1,-1.75,0.25), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_treedemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_rockdemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_gravedemo"), r_m.GetResource<JE::Shader>("default_lit"));

    m_controller = m_world.CreateEntity<FPSController>(Vector3(1,0.2,0), &m_world, &m_camera);
    m_world.GetEntity(4).lock()->SetRotation(Vector3(0,-90,0));

    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
       JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_skybox"), r_m.GetResource<JE::Shader>("default_unlit"));

    //m_world.GetEntity(5).lock()->SetRotation(Vector3(0,0,0));


    auto sprite = std::make_shared<JE::Sprite>(m_eventManager, Vector2(25, 455), Vector2(50,50),
        JE::ResourceManager::GetInstance().GetResource<JE::Texture>("t_jockey_logo"));
    m_canvas.AddElement(sprite);

    auto string = std::make_shared<JE::UIString>(m_eventManager, Vector2(50, 450), "je 0.0.04",
        r_m.GetResource<JE::Font>("f_galafera"), 0.5);
    string->SetColor(Vector4(1.0,1.0,1.0, 1));
    m_canvas.AddElement(string);
    m_canvas.AddElement(std::make_shared<JE::UIString>(m_eventManager, Vector2(0, 350), "controls:",
        r_m.GetResource<JE::Font>("f_galafera"), 0.5f));
    m_canvas.AddElement(std::make_shared<JE::UIString>(m_eventManager, Vector2(0, 330), "wasd to move",
        r_m.GetResource<JE::Font>("f_galafera"), 0.5f));
    m_canvas.AddElement(std::make_shared<JE::UIString>(m_eventManager, Vector2(0, 310), "mouse to look",
        r_m.GetResource<JE::Font>("f_galafera"), 0.5f));
    m_canvas.AddElement(std::make_shared<JE::UIString>(m_eventManager, Vector2(0, 290), "esc to lock mouse",
        r_m.GetResource<JE::Font>("f_galafera"), 0.5f));

    State::Initialize();
    JE::Logger::Log("Resurrection GameState has initialized");
}

void GameState::Update(double deltaTime) {
    m_controller.lock()->UpdateInput(m_input);
    m_input.mouseInput = Vector2(0);
    //m_world.GetEntity(1).lock()->Move(Vector3(-deltaTime* 0.5,0,0));
    m_world.Update(deltaTime);
}
void GameState::Render() {
    m_world.Render(m_camera);
    m_canvas.Render();
}

GameState::~GameState() {
    m_eventManager.RemoveListener(this);
}

void GameState::OnEvent(const JE::Event &event) {
    if (event.GetType() == JE::EventType::KEY_CHANGE_EVENT) {
        auto keyChanged = static_cast<const JE::KeyChangedEvent*>(&event);
        if (keyChanged->Action == GLFW_PRESS) {
            switch (keyChanged->Key) {
                case GLFW_KEY_W:
                    m_input.moveInput.y = 1; break;
                case GLFW_KEY_S:
                    m_input.moveInput.y = -1; break;
                case GLFW_KEY_A:
                    m_input.moveInput.x = -1; break;
                case GLFW_KEY_D:
                    m_input.moveInput.x = 1; break;
                    case GLFW_KEY_SPACE:
                    m_input.spacePressed = true; break;
            }
        }
        else if (keyChanged->Action == GLFW_RELEASE) {
            switch (keyChanged->Key) {
                case GLFW_KEY_W:
                    m_input.moveInput.y = 0; break;
                case GLFW_KEY_S:
                    m_input.moveInput.y = 0; break;
                case GLFW_KEY_A:
                    m_input.moveInput.x = 0; break;
                case GLFW_KEY_D:
                    m_input.moveInput.x = 0; break;
                case GLFW_KEY_SPACE:
                    m_input.spacePressed = false; break;
            }
        }
    }
    else if (event.GetType() == JE::EventType::CURSOR_POS_CHANGE_EVENT) {
        auto* mouseEvent = static_cast<const JE::CursorPosCallback*>(&event);
        m_input.mouseInput.x = mouseEvent->deltaX;
        m_input.mouseInput.y = mouseEvent->deltaY;
    }
}
