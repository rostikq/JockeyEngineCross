//
// Created by rostikq on 7/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "MeshObject.h"

#include "glm/ext/matrix_transform.hpp"

namespace JE {
    MeshObject::MeshObject(Vector3 pos, World* world, std::shared_ptr<Model> model, std::shared_ptr<Shader> shader):
    Entity(pos, world){
        if (model == nullptr) model = ResourceManager::GetInstance().GetResource<Model>("none_model");
        m_model = model;
        if (shader == nullptr) shader = ResourceManager::GetInstance().GetResource<Shader>("none_shader");
        m_shader = shader;

        RecalculateModelMatrix();
    }

    void MeshObject::Move(Vector3 offset) {
        Entity::Move(offset);
        RecalculateModelMatrix();
    }

    void MeshObject::Rotate(Vector3 rotation) {
        Entity::Rotate(rotation);
        RecalculateModelMatrix();
    }

    void MeshObject::SetSize(Vector3 size) {
        Entity::SetSize(size);
        RecalculateModelMatrix();
    }

    void MeshObject::RecalculateModelMatrix() {
        m_modelMatrix = glm::identity<Matrix4x4>();

        m_modelMatrix = glm::translate(m_modelMatrix, m_position);
        m_modelMatrix = rotate(m_modelMatrix, glm::radians(m_rotation.y), Vector3(0, 1, 0));
        m_modelMatrix = rotate(m_modelMatrix, glm::radians(m_rotation.x), Vector3(1, 0, 0));
        m_modelMatrix = rotate(m_modelMatrix, glm::radians(m_rotation.z), Vector3(0, 0, 1));
        m_modelMatrix = glm::scale(m_modelMatrix, m_size);
    }

    void MeshObject::Render(RenderContext &ctx) {

        ctx.modelMatrix = m_modelMatrix;
        if (!ctx.shaderLock) // In case if we need to override shader (ex. Shadow map building)
        ctx.shader = m_shader;

        if (m_model != nullptr) {m_model->Render(ctx);}
    }
} // JE