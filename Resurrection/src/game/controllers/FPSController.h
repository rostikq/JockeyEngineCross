//
// Created by rostikq on 7/24/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "../input/IControllable.h"
#include "core/IListener.h"
#include "world/Camera.h"
#include "world/Entity.h"
#include "world/IUpdatable.h"
#include "../input/PlayerInput.h"


class FPSController final :
public JE::Entity, public JE::IUpdatable, public JE::IListener,
public IControllable{
private:
    JE::Camera* m_camera = nullptr;

    PlayerInput m_input{};

    void inline UpdateCameraPosition();

    void inline UpdatePosition(double deltaTime);
    void inline UpdateRotation(double deltaTime);
    void inline UpdatePhysics(double deltaTime);

    float ySpeed = 0.0f;
public:
    FPSController(Vector3 position, JE::World* world, JE::Camera* camera);

    ~FPSController() = default;


    void Update(double deltaTime) override;

    void UpdateInput(const PlayerInput& input) override;

    void OnEvent(const JE::Event &event) override;
};
