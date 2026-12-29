//
// Created by rostikq on 12/29/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "renderable/RenderableComponent.h"
#include "resource/DefaultModel.h"
#include "scene/ecs/IComponent.h"

namespace JE {
    class Skybox : public RenderableComponent {
    private:
        unsigned int m_vao = 0;
        std::shared_ptr<Shader> m_shader;
        std::shared_ptr<Texture> m_texture;
    public:
        DEFINE_COMPONENT_NAME("SkyboxComponent");

        Skybox(EntityHandle handle, Scene& world) : RenderableComponent(handle, world) {
            m_vao = Default::GetSkyboxVAO();
            m_shader = ResourceManager::GetInstance().GetResource<Shader>("default_skybox_shader");
        }

        void SetTexture(const std::shared_ptr<Texture>& texture) { m_texture = texture; }
        void SetShader(const std::shared_ptr<Shader>& shader) { m_shader = shader; }

        void Render(RenderContext& context) override;
    };
} // JE