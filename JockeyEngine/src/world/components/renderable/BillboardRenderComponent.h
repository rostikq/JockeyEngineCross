//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "RenderableComponent.h"
#include "resource/DefaultModel.h"
#include "world/World.h"
#include "world/components/TransformComponent.h"
#include "world/ecs/IComponent.h"
#include <glad/glad.h>

namespace JE {
    class JE_API BillboardRenderComponent: public RenderableComponent{
    private:
        unsigned int m_vao = 0;

        std::weak_ptr<TransformComponent> m_transform;

        std::shared_ptr<Shader> m_shader = ResourceManager::GetInstance().GetResource<Shader>("default_billboard");
        std::shared_ptr<Texture> m_texture = ResourceManager::GetInstance().GetResource<Texture>("t_placeholder_sprite");
    public:
        BillboardRenderComponent(EntityHandle handle, World& world) : RenderableComponent(handle, world) {
            m_vao = Default::GetBillboardVAO();
            m_transform = m_world.GetComponent<TransformComponent>(m_entityHandle);
        }

        ~BillboardRenderComponent() override = default;

        void SetTexture(const std::shared_ptr<Texture>& texture) { m_texture = texture; }

        void Render(RenderContext &context) override;
    };
} // JE