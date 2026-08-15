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
#include "resource/AudioSample.h"
#include "resource/Font.h"
#include "resource/Texture.h"
#include "resource/Model.h"
#include "ui/Sprite.h"
#include "ui/UIString.h"
#include "world/Entity.h"
#include "world/components/BoxCollider.h"
#include "world/components/Rigidbody.h"
#include "world/entities/MeshObject.h"

GameState::GameState(JE::Engine &engine) : State(engine),
                                           m_canvas(m_engine.GetEventManager()), m_physicsSystem(100),
m_camera(Vector3(0,0,-5)),
m_eventManager(m_engine.GetEventManager()), m_world(m_physicsSystem){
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
    r_m.AddResource("t_crate", JE::Texture::LoadFromFile("resources/textures/crate.jpg"));
    r_m.AddResource("t_rem", JE::Texture::LoadFromFile("resources/textures/rem.png", false));


    JE::ResourceManager::GetInstance().AddResource("m_grassdemo", JE::Model::LoadFromFile("resources/models/grass_demo.fbx"));
    auto junjurik = r_m.GetResource<JE::Model>("m_grassdemo");
    junjurik->SetTextureForAllMeshes(r_m.GetResource<JE::Texture>("t_mud"));

    JE::ResourceManager::GetInstance().AddResource("m_planeTest", JE::Model::LoadFromFile("resources/models/planeTest.fbx"));
    r_m.GetResource<JE::Model>("m_planeTest")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_mud"));

    JE::ResourceManager::GetInstance().AddResource("m_rem", JE::Model::LoadFromFile("resources/models/rem.fbx"));
    r_m.GetResource<JE::Model>("m_rem")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_rem"));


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

    JE::ResourceManager::GetInstance().AddResource("m_box", JE::Model::LoadFromFile("resources/models/cube.fbx"));
    r_m.GetResource<JE::Model>("m_box")->SetTextureForAllMeshes(
        r_m.GetResource<JE::Texture>("t_crate"));

    r_m.AddResource("f_galafera",std::make_shared<JE::Font>("resources/fonts/Galafera.ttf"));

    r_m.AddResource("sfx_chase", JE::AudioSample::LoadFromWav("resources/sounds/CHASE.wav"));
    r_m.AddResource("sfx_imafraid", JE::AudioSample::LoadFromWav("resources/sounds/crickets.wav"));
    r_m.AddResource("sfx_npc_step2", JE::AudioSample::LoadFromWav("resources/sounds/npc_step2.wav"));

    m_physicsSystem.Init();


   //m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world, nullptr, nullptr);
    m_world.CreateEntity<JE::MeshObject>(Vector3(1000,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_grassdemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(1000,-1.75,0.25), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_treedemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(1000,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_rockdemo"), r_m.GetResource<JE::Shader>("default_lit"));
    m_world.CreateEntity<JE::MeshObject>(Vector3(1000,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_gravedemo"), r_m.GetResource<JE::Shader>("default_lit"));

    m_world.CreateEntity<JE::MeshObject>(Vector3(0,-10,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_planeTest"), r_m.GetResource<JE::Shader>("default_lit")).lock().get()->SetSize(
            Vector3(20,20,20));


    m_controller = m_world.CreateEntity<FPSController>(Vector3(0,10,0), &m_world, &m_camera);
    m_world.GetEntity(5).lock()->SetRotation(Vector3(0,-90,0));

    m_box = m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_box"), r_m.GetResource<JE::Shader>("default_lit"));

    m_box2 = m_world.CreateEntity<JE::MeshObject>(Vector3(1,15,0), &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_box"), r_m.GetResource<JE::Shader>("default_lit"));



    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,0), &m_world,
       JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_skybox"), r_m.GetResource<JE::Shader>("default_unlit")).lock()->SetSize(
           Vector3(5,5,5));
    m_world.GetEntity(8).lock()->SetDropsShadow(false);

    m_audioListener = std::make_shared<JE::AudioListener>(&m_world,Vector3(0,0,0));
    static_cast<FPSController*>(m_controller.lock().get())->SetAudioListener(m_audioListener);
    m_audioSource = std::make_shared<JE::AudioSource>(r_m.GetResource<JE::AudioSample>("sfx_imafraid")->GetBuffer());
    m_audioSource->Play();
    m_audioSource->SetLoop(true);

    //m_world.GetEntity(5).lock()->SetRotation(Vector3(0,0,0));




    auto sprite = std::make_shared<JE::Sprite>(m_eventManager, Vector2(25, 455), Vector2(50,50),
        JE::ResourceManager::GetInstance().GetResource<JE::Texture>("t_jockey_logo"));
    m_canvas.AddElement(sprite);

    auto string = std::make_shared<JE::UIString>(m_eventManager, Vector2(50, 450), "je 0.0.07: shadow update!",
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

    m_box.lock()->CreateComponent<JE::BoxCollider>(Vector3(1,1,1));
    auto rigidbody = m_box.lock()->CreateComponent<JE::Rigidbody>(JE::PhysicsLayers::DYNAMIC, true, true);

    m_box2.lock()->CreateComponent<JE::BoxCollider>(Vector3(1,1,1));
    auto rigidbody2 = m_box2.lock()->CreateComponent<JE::Rigidbody>(JE::PhysicsLayers::DYNAMIC, true, true);

    for (int testCubesCount = 100; testCubesCount > 0; testCubesCount--) {

        Vector3 randomPosition = Vector3(
            -(float)(rand() % 100)/1.0f+50.0f,
            -(float)(rand() % 100)/20.0f+10.0f
        ,-(float)(rand() % 100)/1.0f+50.0f);


        auto box = m_world.CreateEntity<JE::MeshObject>(randomPosition, &m_world,
        JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_box"), r_m.GetResource<JE::Shader>("default_lit"));

        box.lock()->CreateComponent<JE::BoxCollider>(Vector3(1,1,1));
        box.lock()->CreateComponent<JE::Rigidbody>(JE::PhysicsLayers::DYNAMIC, true, true);
    }

    m_physicsSystem.SetGravity(Vector3(0,-1,0));

    m_physicsSystem.CreateBoxBody(Vector3(0,-10,0), Vector3(200, 0.01, 200), false, 0);

    m_world.CreateEntity<JE::MeshObject>(Vector3(0,0,50), &m_world,
       JE::ResourceManager::GetInstance().GetResource<JE::Model>("m_rem"), r_m.GetResource<JE::Shader>("default_lit")).lock()->SetSize(
           Vector3(0.1,0.1,0.1));
    m_world.GetEntity(8).lock()->SetDropsShadow(false);


    m_world.Initialize();
    State::Initialize();
    JE::Logger::Log("Resurrection GameState has initialized");
}

void GameState::Update(double deltaTime) {
    m_controller.lock()->UpdateInput(m_input);
    m_input.mouseInput = Vector2(0);
    //m_world.GetEntity(1).lock()->Move(Vector3(-deltaTime* 0.5,0,0));

    m_elapsedTime += deltaTime;

    if (m_elapsedTime > 6) {
        m_physicsSystem.SetGravity(Vector3(0,-18,0));
    }

    m_world.Update(deltaTime);
    m_physicsSystem.Update(deltaTime);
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
