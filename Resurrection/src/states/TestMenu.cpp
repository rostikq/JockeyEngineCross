//
// Created by rostikq on 12/11/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TestMenu.h"

#include "core/Engine.h"
#include "resource/Font.h"
#include "scene/ui-components/renderable/UISpriteComponent.h"
#include "scene/ui-components/renderable/UITextComponent.h"

void TestMenu::Initialize() {
    m_engine.GetWindowHandler().ToggleWindow(true);

    auto& resManager = JE::ResourceManager::GetInstance();

    resManager.AddResource("f_galaferra", std::make_shared<JE::Font>("resources/fonts/DejaVuSans.ttf"));
    resManager.AddResource("t_background", JE::Texture::LoadFromFile("resources/textures/background.jpg"));
    resManager.AddResource("t_jockey_logo", JE::Texture::LoadFromFile("resources/textures/jockey_logo.png"));

    auto backgroundHandle = m_ui.CreateEntity();
    auto backgroundComponent = m_ui.CreateComponent<JE::UISpriteComponent>(backgroundHandle);
    backgroundComponent->SetTexture(resManager.GetResource<JE::Texture>("t_background"));
    auto backgroundTransform = m_ui.CreateComponent<JE::UITransformComponent>(backgroundHandle);
    backgroundTransform->SetPosition(Vector2(0, 0));
    backgroundTransform->SetSize(Vector2(640, 480));
    backgroundTransform->SetZIndex(-1);

    auto handle = m_ui.CreateEntity();
    auto spriteHandle = m_ui.CreateComponent<JE::UISpriteComponent>(handle);
    spriteHandle->SetTexture(resManager.GetResource<JE::Texture>("t_jockey_logo"));
    auto transform = m_ui.CreateComponent<JE::UITransformComponent>(handle);
    transform->SetPosition(Vector2(320, 240));
    transform->SetSize(Vector2(128, 128));
    transform->SetHorizontalAlignment(1);
    transform->SetVerticalAlignment(1);
    transform->SetZIndex(0);

    auto texthandle = m_ui.CreateEntity();
    auto textComponent = m_ui.CreateComponent<JE::UITextComponent>(texthandle);
    auto textTransform = m_ui.CreateComponent<JE::UITransformComponent>(texthandle);
    textTransform->SetPosition(Vector2(0, 0));
    textTransform->SetZIndex(0);
    textTransform->SetVerticalAlignment(2);

    textComponent->SetText(U"Привет Мир! Hello World! JE v0.0.16");
    textComponent->SetColor(Vector4(1.0f, 165.0f / 255.0f, 0.0f, 1.0f));
    JE::Logger::Info("TestMenu initialized");

    State::Initialize();
}

void TestMenu::Update(double deltaTime) {
    m_uiRenderer.Update(deltaTime);
    m_ui.Update(deltaTime);
}

void TestMenu::Render() {
    m_uiRenderer.Render();
}
