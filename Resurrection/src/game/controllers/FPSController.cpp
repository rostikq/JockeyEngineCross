//
// Created by rostikq on 7/24/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "FPSController.h"

FPSController::FPSController(Vector3 position, JE::World *world, JE::Camera *camera) : Entity(position, world),
m_camera(camera){
    UpdateCameraPosition();
}

void FPSController::UpdateCameraPosition() {
    if (m_camera == nullptr) return;
    m_camera->SetPosition(m_position);
    m_camera->SetRotation(Vector3(m_rotation.x, m_rotation.y, 0));
}

void FPSController::UpdatePhysics(double deltaTime) {
    //Ik it's really lame but i'm too lazy to do physics rn
    if (m_position.y <= 0.15) {
        m_position.y = 0.15;
        if (m_input.spacePressed == true) {
            ySpeed = 1;
        }
        else
        ySpeed = 0;
    }
    else {
        ySpeed -= 0.001f;
        m_position.y += ySpeed * deltaTime;
    }
}

void FPSController::UpdatePosition(double deltaTime) {
    Vector3 cameraForward;
    cameraForward.z = glm::cos(glm::radians(m_rotation.y));
    cameraForward.x = glm::sin(glm::radians(m_rotation.y));
    Vector3 cameraRight = glm::cross(cameraForward, Vector3(0, 1, 0));
    Vector3 cameraUp = glm::cross(cameraForward, cameraRight);

    Move(cameraForward * (float)deltaTime * m_input.moveInput.y );
    Move(cameraRight * (float)deltaTime * m_input.moveInput.x );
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
    UpdateCameraPosition();

}

void FPSController::UpdateInput(const PlayerInput& input) {
    m_input = input;
}
