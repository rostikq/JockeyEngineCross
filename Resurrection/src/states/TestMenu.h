//
// Created by rostikq on 12/11/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/State.h"
#include "scene/UIRenderer.h"


class TestMenu : public JE::State{
private:
    JE::UIRenderer m_uiRenderer;
    JE::Scene m_ui;
public:
    TestMenu(JE::Engine& engine) : State(engine), m_uiRenderer(m_ui, Vector2(640, 480)) {
    }

    void Render() override;
    void Update(double deltaTime) override;
    void Initialize() override;
    ~TestMenu() override = default;
};
