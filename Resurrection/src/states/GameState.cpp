//
// Created by rostikq on 6/8/2026.
//
#include "GameState.h"

#include "core/Engine.h"
#include "core/ResourceManager.h"
#include "core/events/sysEvents/KeyChangedEvent.h"
#include <core/EventManager.h>

#include "core/events/sysEvents/CursorPosCallback.h"
#include "core/events/sysEvents/MouseButtonChangedEvent.h"
#include "resource/AudioSample.h"
#include "resource/Font.h"
#include "resource/MeshCollider.h"
#include "resource/Texture.h"
#include "resource/Model.h"
#include "resource/SkinnedModel.h"
#include "scene/components/GlobalLightComponent.h"
#include "scene/components/Skybox.h"
#include "scene/components/TransformComponent.h"
#include "scene/components/lighting/PointLight.h"
#include "scene/components/renderable/BillboardRenderComponent.h"
#include "scene/components/renderable/ModelRenderComponent.h"
#include "scene/components/test/TestComponent.h"
#include "scene/ui-components/UITransformComponent.h"
#include "scene/ui-components/renderable/UITextComponent.h"


GameState::GameState(JE::Engine &engine) : State(engine),
                                           m_world(1024),
                                           m_eventManager(m_engine.GetEventManager()),
                                           m_worldRenderer(m_world),
                                           m_uiRenderer(m_ui, Vector2(640, 480)){
    std::cout << "Resurrection GameState has constructed\n";
    m_eventManager.AddListener(this);
}

void GameState::Initialize() {
    JE::ResourceManager& r_m = JE::ResourceManager::GetInstance();

    // JE::ResourceManager::GetInstance().AddResource("default_color",
    //     JE::Shader::LoadFromFile(
    //         "resources/shaders/default_color_v.glsl",
    //         "resources/shaders/default_color_f.glsl"));
    // JE::ResourceManager::GetInstance().AddResource("water",
    //     JE::Shader::LoadFromFile(
    //         "resources/shaders/water_vert.glsl",
    //         "resources/shaders/water_frag.glsl"));
    //
    //
    // JE::ResourceManager::GetInstance().AddResource("t_jockey_logo", JE::Texture::LoadFromFile("resources/textures/jockey_logo.png"));
    //
    // r_m.AddResource("t_mud", JE::Texture::LoadFromFile("resources/textures/mud.jpg"));
    // r_m.AddResource("t_grave", JE::Texture::LoadFromFile("resources/textures/grave.jpg"));
    // r_m.AddResource("t_rock", JE::Texture::LoadFromFile("resources/textures/rocks.jpg"));
    // r_m.AddResource("t_wood", JE::Texture::LoadFromFile("resources/textures/wood.jpg"));
    // r_m.AddResource("t_grass", JE::Texture::LoadFromFile("resources/textures/grass.png"));
    // r_m.AddResource("t_skybox", JE::Texture::LoadFromFile("resources/textures/skybox.jpg"));
    // r_m.AddResource("t_crate", JE::Texture::LoadFromFile("resources/textures/crate.jpg"));
    // r_m.AddResource("t_rem", JE::Texture::LoadFromFile("resources/textures/rem.png", false));
    // r_m.AddResource("t_tungtungsahur", JE::Texture::LoadFromFile("resources/textures/tungtungsahur.png"));
    // r_m.AddResource("t_water", JE::Texture::LoadFromFile("resources/textures/water.png"));
    // r_m.AddResource("t_beaconconcrete", JE::Texture::LoadFromFile("resources/textures/concrete_beacon.png"));
    // r_m.AddResource("t_cobblestone", JE::Texture::LoadFromFile("resources/textures/cobblestone.jpg"));
    // r_m.AddResource("t_black", JE::Texture::LoadFromFile("resources/textures/black.png"));
    // r_m.AddResource("t_car", JE::Texture::LoadFromFile("resources/textures/brokencar.png", false));
    // r_m.AddResource("t_water_normal", JE::Texture::LoadFromFile("resources/textures/water_normal.jpg", false));
    // r_m.AddResource("t_sand", JE::Texture::LoadFromFile("resources/textures/sand.png", false));
    //
    // r_m.AddResource("t_cubemap", JE::Texture::LoadCubemapFromFile({
    // "resources/textures/cubemaps/skybox/right.png",
    // "resources/textures/cubemaps/skybox/left.png",
    //     "resources/textures/cubemaps/skybox/up.png",
    // "resources/textures/cubemaps/skybox/bottom.png",
    //     "resources/textures/cubemaps/skybox/front.png",
    // "resources/textures/cubemaps/skybox/back.png",
    // }, false));
    //
    //
    // JE::ResourceManager::GetInstance().AddResource("m_planeTest", JE::Model::LoadFromFile("resources/models/planeTest.fbx"));
    // r_m.GetResource<JE::Model>("m_planeTest")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_dev"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_rem", JE::Model::LoadFromFile("resources/models/rem.fbx"));
    // r_m.GetResource<JE::Model>("m_rem")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_rem"));
    //
    //
    // JE::ResourceManager::GetInstance().AddResource("m_gravedemo", JE::Model::LoadFromFile("resources/models/grave_demo.fbx"));
    //
    // r_m.GetResource<JE::Model>("m_gravedemo")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_grave"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_treedemo", JE::Model::LoadFromFile("resources/models/tree_demo.fbx"));
    // r_m.GetResource<JE::Model>("m_treedemo")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_wood"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_skybox", JE::Model::LoadFromFile("resources/models/skybox.fbx"));
    // r_m.GetResource<JE::Model>("m_skybox")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_skybox"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_rockdemo", JE::Model::LoadFromFile("resources/models/rock_demo.fbx"));
    // r_m.GetResource<JE::Model>("m_rockdemo")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_rock"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_box", JE::Model::LoadFromFile("resources/models/cube.fbx"));
    // r_m.GetResource<JE::Model>("m_box")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_crate"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_car", JE::Model::LoadFromFile("resources/models/car.fbx"));
    // r_m.GetResource<JE::Model>("m_car")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_car"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_democanyon", JE::Model::LoadFromFile("resources/models/democanyon.fbx"));
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_water"), "water");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_grass"), "plains");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_rock"), "rock");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_wood"), "trees");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_wood"), "beacon_top");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_beaconconcrete"), "beacon");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_cobblestone"), "beacon_bottom");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_car"), "car");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_sand"), "sand");
    // r_m.GetResource<JE::Model>("m_democanyon")->SetTextureForMesh(
    //     r_m.GetResource<JE::Texture>("t_rock"), "stones ");
    //
    //
    // JE::ResourceManager::GetInstance().AddResource("m_democanyon_water", JE::Model::LoadFromFile("resources/models/democanyon_water.fbx"));
    // r_m.GetResource<JE::Model>("m_democanyon_water")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_water"));
    //
    // JE::ResourceManager::GetInstance().AddResource("m_democanyon_water", JE::Model::LoadFromFile("resources/models/democanyon_water.fbx"));
    // r_m.GetResource<JE::Model>("m_democanyon_water")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_water_normal"), "normalmap");
    //
    // r_m.AddResource("sm_shove", JE::SkinnedModel::LoadFromFile("resources/models/Shoved Reaction With Spin.fbx"));
    //
    // r_m.GetResource<JE::SkinnedModel>("sm_shove")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_black"));
    //
    // r_m.AddResource("sm_tungtungsahur", JE::SkinnedModel::LoadFromFile("resources/models/tungtungsahur.fbx"));
    //
    // r_m.GetResource<JE::SkinnedModel>("sm_tungtungsahur")->SetTextureForAllMeshes(
    //     r_m.GetResource<JE::Texture>("t_tungtungsahur"));
    //
    //
    // r_m.AddResource("f_galafera",std::make_shared<JE::Font>("resources/fonts/Galafera.ttf"));
    //
    // r_m.AddResource("sfx_chase", JE::AudioSample::LoadFromWav("resources/sounds/CHASE.wav"));
    // r_m.AddResource("sfx_imafraid", JE::AudioSample::LoadFromWav("resources/sounds/crickets.wav"));
    // r_m.AddResource("sfx_npc_step2", JE::AudioSample::LoadFromWav("resources/sounds/npc_step2.wav"));
    // r_m.AddResource("sfx_chime", JE::AudioSample::LoadFromWav("resources/sounds/windchime.wav"));
    // r_m.AddResource("sfx_wind", JE::AudioSample::LoadFromWav("resources/sounds/wind_loop.wav"));

    JE::EntityHandle cameraHandle = m_world.CreateEntity();

    m_engine.GetWindowHandler().ToggleWindow(true);

    auto transform = m_world.CreateComponent<JE::TransformComponent>(cameraHandle);
     transform->SetLocalPosition(Vector3(0, 0, 3));
    m_world.CreateComponent<JE::ProjectionCameraComponent>(cameraHandle);
    m_worldRenderer.SetCamera(cameraHandle);

    m_camera = cameraHandle;

    r_m.AddResource("f_galaferra", std::make_shared<JE::Font>("resources/fonts/DejaVuSans.ttf"));
    r_m.AddResource("t_background", JE::Texture::LoadFromFile("resources/textures/background.jpg"));
    r_m.AddResource("t_jockey_logo", JE::Texture::LoadFromFile("resources/textures/jockey_logo.png"));

    r_m.AddResource("m_rem", JE::Model::LoadFromFile("resources/models/monkey.fbx"));
    r_m.AddResource("m_room", JE::Model::LoadFromFile("resources/models/test_room.fbx"));


    r_m.AddResource("t_floor", JE::Texture::LoadFromFile("resources/textures/floor.png"));
    r_m.AddResource("t_walls", JE::Texture::LoadFromFile("resources/textures/conretewall01.png"));
    r_m.AddResource("t_door", JE::Texture::LoadFromFile("resources/textures/door.png"));

    r_m.AddResource("t_lamp", JE::Texture::LoadFromFile("resources/textures/lamp01.png"));

    r_m.AddResource("t_cycle", JE::Texture::LoadFromFile("resources/textures/cycle.png"));
r_m.AddResource("t_hajime", JE::Texture::LoadFromFile("resources/textures/hajime hiyata.png"));

    r_m.AddResource("t_skybox", JE::Texture::LoadCubemapFromFile(std::vector<std::string> {
    "resources/textures/cubemaps/skybox2/right.jpg",
    "resources/textures/cubemaps/skybox2/left.jpg",
    "resources/textures/cubemaps/skybox2/up.jpg",
    "resources/textures/cubemaps/skybox2/bottom.jpg",
    "resources/textures/cubemaps/skybox2/front.jpg",
    "resources/textures/cubemaps/skybox2/back.jpg"}, false));

    r_m.GetResource<JE::Model>("m_rem")->SetTextureForAllMeshes(r_m.GetResource<JE::Texture>("t_rem"));

    r_m.GetResource<JE::Model>("m_room")->SetTextureForAllMeshes(r_m.GetResource<JE::Texture>("t_floor"));
    r_m.GetResource<JE::Model>("m_room")->SetTextureForMesh(r_m.GetResource<JE::Texture>("t_walls"), "walls");
    r_m.GetResource<JE::Model>("m_room")->SetTextureForMesh(r_m.GetResource<JE::Texture>("t_door"), "doors");
    r_m.GetResource<JE::Model>("m_room")->SetTextureForMesh(r_m.GetResource<JE::Texture>("t_lamp"), "lamp");
    r_m.GetResource<JE::Model>("m_room")->SetTextureForMesh(r_m.GetResource<JE::Texture>("t_cycle"), "cycle");

    m_eventManager.AddListener(&m_worldRenderer);

    {
        JE::EntityHandle handle = m_world.CreateEntity();
        auto globalLightComponent = m_world.CreateComponent<JE::GlobalLightComponent>(handle);
        globalLightComponent->SetIntensity(0.2);
        globalLightComponent->SetColor(Vector3(1, 1, 1));
        globalLightComponent->SetAmbientColor(Vector3(0.01, 0.01, 0.01));

        globalLightComponent->SetDirection(Vector3(-1, -1, -1));
    }

    {
        JE::EntityHandle skyboxHandle = m_world.CreateEntity();
        auto skyboxComponent = m_world.CreateComponent<JE::Skybox>(skyboxHandle);
        skyboxComponent->SetTexture(r_m.GetResource<JE::Texture>("t_skybox"));
    }

    JE::EntityHandle handle = m_world.CreateEntity();
    auto transform2 = m_world.CreateComponent<JE::TransformComponent>(handle);
    auto modelRender = m_world.CreateComponent<JE::ModelRenderComponent>(handle);
    modelRender->SetShader(r_m.GetResource<JE::Shader>("default_lit"));
    modelRender->SetModel(r_m.GetResource<JE::Model>("m_room"));
    transform2->SetLocalScale(Vector3(0.01f));
    transform2->SetLocalRotation(Vector3(3.14f, 0, 0));
    transform2->SetLocalPosition(Vector3(0, 0, 0));


    {
        JE::EntityHandle handle2 = m_world.CreateEntity();
        auto transform3 = m_world.CreateComponent<JE::TransformComponent>(handle2);
        auto modelRender2 = m_world.CreateComponent<JE::BillboardRenderComponent>(handle2);
        modelRender2->SetTexture(r_m.GetResource<JE::Texture>("t_hajime"));
        transform3->SetLocalPosition(Vector3(0.f, 0.7f, 0.f));
        modelRender2->SetScale(Vector2(0.5f, 1.2f));

        objMoveTest = handle2;

    }

    {
        JE::EntityHandle lightHandle = m_world.CreateEntity();
        auto lightTransform = m_world.CreateComponent<JE::TransformComponent>(lightHandle);
        auto lightComponent = m_world.CreateComponent<JE::PointLight>(lightHandle);
        lightTransform->SetLocalPosition(Vector3(0, 1, 0));
        lightComponent->SetColor(Vector3(0.9804, 0.6784, 0.2549));
        lightComponent->SetRadius(3);
        lightComponent->SetIntensity(1);
    }

    {
        JE::EntityHandle lightHandle = m_world.CreateEntity();
        auto lightTransform = m_world.CreateComponent<JE::TransformComponent>(lightHandle);
        auto lightComponent = m_world.CreateComponent<JE::PointLight>(lightHandle);
        lightTransform->SetLocalPosition(Vector3(-3, 1, 0));
        lightComponent->SetColor(Vector3(1, 0, 0));
        lightComponent->SetRadius(3);
        lightComponent->SetIntensity(1);
    }

    {
        JE::EntityHandle lightHandle = m_world.CreateEntity();
        auto lightTransform = m_world.CreateComponent<JE::TransformComponent>(lightHandle);
        auto lightComponent = m_world.CreateComponent<JE::PointLight>(lightHandle);
        lightTransform->SetLocalPosition(Vector3(3, 1, 0));
        lightComponent->SetColor(Vector3(0, 0, 1));
        lightComponent->SetRadius(3);
        lightComponent->SetIntensity(1);
    }

    auto versionHandle = m_ui.CreateEntity();
    auto versionTransform = m_ui.CreateComponent<JE::UITransformComponent>(versionHandle);
    auto versionText = m_ui.CreateComponent<JE::UITextComponent>(versionHandle);
    versionText->SetText(U"Тестова сцена. Слава Україні! JE v0.0.18");
    versionTransform->SetVerticalAlignment(2);
    versionText->SetColor(Vector4(1.0f, 165.0f / 255.0f, 0.0f, 1.0f));
    versionText->SetFontScale(0.7f);


    State::Initialize();
    JE::Logger::Info("Resurrection GameState has initialized");
}

void GameState::Update(double deltaTime) {
    m_input.mouseInput = Vector2(0);
    //m_world.GetEntity(1).lock()->Move(Vector3(-deltaTime* 0.5,0,0));

    //m_world.GetComponent<JE::TransformComponent>(objRotation)->SetLocalRotation(Vector3(3.14f, m_elapsedTime, 0));

    m_world.GetComponent<JE::TransformComponent>(m_camera)->SetLocalPosition(
        Vector3(0, 3, 3));
    m_world.GetComponent<JE::TransformComponent>(m_camera)->LookAt(
        m_world.GetComponent<JE::TransformComponent>(objMoveTest)->GetPosition());
    m_world.GetComponent<JE::TransformComponent>(objMoveTest)->SetLocalPosition(
        Vector3(std::sin(m_elapsedTime) * 2, 0.7f, 0));
    m_world.Update(deltaTime);
    m_worldRenderer.Update(deltaTime);
    m_ui.Update(deltaTime);
    m_uiRenderer.Update(deltaTime);

    m_elapsedTime += deltaTime;
}
void GameState::Render() {
    m_worldRenderer.Render();
    m_uiRenderer.Render();
}

GameState::~GameState() {
    m_eventManager.RemoveListener(&m_worldRenderer);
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
    else if (event.GetType() == JE::EventType::MOUSE_BUTTON_CHANGE_EVENT) {
        auto* mouseEvent = static_cast<const JE::MouseButtonChangedEvent*>(&event);
        if (mouseEvent->action == GLFW_PRESS) {
            switch (mouseEvent->button) {
                case GLFW_MOUSE_BUTTON_LEFT:
                    m_input.primaryActionPressed = true;
                    break;
                    case GLFW_MOUSE_BUTTON_RIGHT:
                    m_input.primaryActionPressed = true;
                    break;
                default:
                    break;
            }
        }
        else {
            switch (mouseEvent->button) {
                case GLFW_MOUSE_BUTTON_LEFT:
                    m_input.primaryActionPressed = false;
                    break;
                    case GLFW_MOUSE_BUTTON_RIGHT:
                    m_input.primaryActionPressed = false;
                    break;
                default:
                    break;
            }
        }
    }
}
