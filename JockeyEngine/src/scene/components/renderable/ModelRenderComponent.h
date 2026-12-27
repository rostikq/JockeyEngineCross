//
// Created by rostikq on 12/20/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "RenderableComponent.h"
#include "resource/Model.h"
#include "scene/ecs/IComponent.h"

namespace JE {
    class JE_API ModelRenderComponent : public JE::RenderableComponent {
    private:
        std::shared_ptr<Model> m_model;
        std::shared_ptr<Shader> m_shader;
        Vector3 m_color{1, 1, 1};
    public:
        DEFINE_COMPONENT_NAME("ModelRendererComponent");

        ModelRenderComponent(JE::EntityHandle handle, JE::Scene& world) : RenderableComponent(handle, world) {
            m_model = ResourceManager::GetInstance().GetResource<Model>("none_model");
            m_shader = ResourceManager::GetInstance().GetResource<Shader>("none_shader");
        }

        void SetModel(const std::shared_ptr<Model>& model) { m_model = model; }
        void SetShader(const std::shared_ptr<Shader>& shader) { m_shader = shader; }
        void SetColor(Vector3 color) { m_color = color; }

        Vector3 GetColor() const { return m_color; }
        std::shared_ptr<Model> GetModel() const { return m_model; }
        std::shared_ptr<Shader> GetShader() const { return m_shader; }

        void Render(JE::RenderContext& ctx) override;
    };
}