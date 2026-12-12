//
// Created by rostikq on 12/11/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TestMenu.h"

#include "core/Engine.h"
#include "scene/ui-components/renderable/UISpriteComponent.h"

void TestMenu::Initialize() {
    m_engine.GetWindowHandler().ToggleWindow(true);

    auto handle = m_ui.CreateEntity();
    m_ui.CreateComponent<JE::UISpriteComponent>(handle);
    auto transform = m_ui.CreateComponent<JE::UITransformComponent>(handle);
    transform->SetPosition(Vector2(320, 240));
    transform->SetSize(Vector2(128, 128));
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
