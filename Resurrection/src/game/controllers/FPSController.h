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
#include "world/AudioListener.h"
#include "world/AudioSource.h"


class FPSController final :
public JE::Entity, public JE::IUpdatable, public JE::IListener,
public IControllable{
private:
    JE::Camera* m_camera = nullptr;

    std::shared_ptr<JE::AudioListener> m_audioListener = nullptr;
    std::shared_ptr<JE::AudioSource> m_stepSound = nullptr;

    std::shared_ptr<JE::AudioSource> m_stepSound2 = nullptr;
    float m_stepTimer = 0.0f;

    bool m_isGrounded = false;

    float m_walkSpeed = 0.5f;

    float m_jumpCooldown = 0.2f;


    Vector3 m_groundCheckerPos = Vector3(0.0f, -1.0f, 0.0f);
    Vector3 m_cameraOffset = Vector3(0.0f, 0.85f, 0.0f);

    PlayerInput m_input{};

    void UpdateCameraPosition();

    void UpdatePosition(double deltaTime);
    void UpdateRotation(double deltaTime);
    void UpdatePhysics(double deltaTime);
    void UpdateAudioListener(double deltaTime);

    float ySpeed = 0.0f;
public:
    FPSController(Vector3 position, JE::World* world, JE::Camera* camera);

    ~FPSController() = default;


    void Update(double deltaTime) override;

    void SetAudioListener(std::shared_ptr<JE::AudioListener> audioListener){ m_audioListener = audioListener; }

    void UpdateInput(const PlayerInput& input) override;

    void OnEvent(const JE::Event &event) override;

    void OnCollisionPersistent(JE::CollisionInfo& info) override;
};
