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
    m_camera->SetRotation(m_position);
}

void FPSController::OnEvent(const JE::Event &event) {

}

void FPSController::Update(double deltaTime) {
    UpdateCameraPosition();
}

void FPSController::UpdateInput(PlayerInput input) {

}
