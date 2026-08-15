//
// Created by rostikq on 7/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>
#include "resource/Model.h"
#include "world/Entity.h"
#include "world/IRenderable.h"

namespace JE {
    class JE_API MeshObject : public Entity, public IRenderable {
    private:
        std::shared_ptr<Model> m_model;
        std::shared_ptr<Shader> m_shader;

        Matrix4x4 m_modelMatrix{1};

        void RecalculateModelMatrix();
    public:
        MeshObject(Vector3 pos, World* world,
            std::shared_ptr<Model> model,
            std::shared_ptr<Shader> shader);

        void Render(RenderContext &ctx) override;

        void Move(Vector3 offset) override;
        void Rotate(Vector3 rotation) override;
        void SetSize(Vector3 size) override;

        void SetShader(const std::shared_ptr<Shader> &shader) {
            m_shader = shader;
        }
    };
} // JE