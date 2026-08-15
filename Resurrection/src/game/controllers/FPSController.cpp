//
// Created by rostikq on 7/24/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "FPSController.h"

#include "core/ResourceManager.h"
#include "resource/AudioSample.h"
#include "world/components/BoxCollider.h"
#include "world/components/Rigidbody.h"

FPSController::FPSController(Vector3 position, JE::World *world, JE::Camera *camera) : Entity(position, world),
                                                                                       m_camera(camera){
    UpdateCameraPosition();
    m_stepSound = std::make_shared<JE::AudioSource>(
        JE::ResourceManager::GetInstance().GetResource<JE::AudioSample>("sfx_npc_step2")->GetBuffer(), m_position);
    m_stepSound2 = std::make_shared<JE::AudioSource>(
        JE::ResourceManager::GetInstance().GetResource<JE::AudioSample>("sfx_npc_step2")->GetBuffer(), m_position);
    m_stepSound->SetSpatial(false);
    m_stepSound2->SetSpatial(false);

    CreateComponent<JE::BoxCollider>(Vector3(0.5, 1, 0.5));
    CreateComponent<JE::Rigidbody>(JE::PhysicsLayers::DYNAMIC, true, true);
    GetComponent<JE::Rigidbody>().lock()->FreezeRotation(true);
    GetComponent<JE::Rigidbody>().lock()->SetFriction(10.0f);
}

void FPSController::UpdateCameraPosition() {
    if (m_camera == nullptr) return;
    m_camera->SetPosition(m_position + m_cameraOffset);
    m_camera->SetRotation(Vector3(m_rotation.x, m_rotation.y, 0));
}

void FPSController::UpdatePhysics(double deltaTime) {
}

void FPSController::UpdatePosition(double deltaTime) {
    Vector3 cameraForward;
    cameraForward.y = 0;
    cameraForward.z = glm::cos(glm::radians(m_rotation.y));
    cameraForward.x = glm::sin(glm::radians(m_rotation.y));
    Vector3 cameraRight = glm::cross(cameraForward, Vector3(0, 1, 0));
    //Vector3 cameraUp = glm::cross(cameraForward, cameraRight);

    Vector3 forwardVelocity = cameraForward * m_input.moveInput.y * 5.0f;
    Vector3 rightVelocity = cameraRight * m_input.moveInput.x * 5.0f;

    if (length2(m_input.moveInput) >= 0.1f) { //To perserve inertia in air
        GetComponent<JE::Rigidbody>().lock()->SetVelocity(forwardVelocity + rightVelocity +
            Vector3(0, GetComponent<JE::Rigidbody>().lock()->GetVelocity().y, 0));
    }
    if (m_input.spacePressed && m_isGrounded == true && m_jumpCooldown <= 0) {
        GetComponent<JE::Rigidbody>().lock()->AddImpulse(Vector3(0, 10000, 0));
        m_isGrounded = false;
        m_jumpCooldown = 0.6f;
        m_stepSound->Play();
        m_stepSound2->Stop();
    }

    m_jumpCooldown -= deltaTime;
    m_stepTimer -= deltaTime;


    if (m_isGrounded == true && glm::length2(m_input.moveInput) > 0) {
        if (m_stepTimer < 0) {
            m_stepSound2->Play();
            //float randNum = (float)(rand() % 10) / 100.0f;
            //m_stepSound->SetPitch(1 + randNum);
            m_stepTimer = 0.3;
        }
    }
    else {
        m_stepSound2->Stop();
    }
}

void FPSController::UpdateRotation(double deltaTime) {
    Rotate(Vector3(-m_input.mouseInput.y, -m_input.mouseInput.x, 0) * 20.0f);
}

void FPSController::OnEvent(const JE::Event &event) {

}

void FPSController::Update(double deltaTime) {
    UpdatePosition(deltaTime);
    UpdateRotation(deltaTime);
    UpdatePhysics(deltaTime);
    UpdateAudioListener(deltaTime);
    UpdateCameraPosition();

}

void FPSController::UpdateAudioListener(double deltaTime) {
    if (m_audioListener) {
        m_audioListener->SetPosition(m_position);
        m_audioListener->SetRotation(Vector2(m_rotation.x, m_rotation.y));
    }
}

void FPSController::OnCollisionPersistent(JE::CollisionInfo& info) {
    for (auto& contactPoint : info.contactPoints) {
        if (glm::length2 (contactPoint - (m_position + m_groundCheckerPos)) < 0.5) {
            m_isGrounded = true;
            //m_stepSound->Play();
            break;
        }
        else {
            m_isGrounded = false;
        }
    }

    Entity::OnCollisionPersistent(info);
}

void FPSController::UpdateInput(const PlayerInput& input) {
    m_input = input;
}
