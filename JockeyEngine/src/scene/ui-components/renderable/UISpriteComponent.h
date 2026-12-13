//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "resource/DefaultModel.h"
#include "scene/Scene.h"
#include "scene/components/renderable/RenderableComponent.h"
#include "scene/ui-components/UITransformComponent.h"

namespace JE {
    class TransformComponent;

    class JE_API UISpriteComponent : public RenderableComponent {
    private:
        std::shared_ptr<Shader> m_shader;
        std::shared_ptr<Texture> m_texture;
        std::weak_ptr<UITransformComponent> m_transform;

        unsigned int m_vao = 0;
    public:

        UISpriteComponent(EntityHandle handle, Scene& world) : RenderableComponent(handle, world) {
            m_shader = ResourceManager::GetInstance().GetResource<Shader>("default_sprite");
            m_texture = ResourceManager::GetInstance().GetResource<Texture>("t_placeholder_sprite");
            m_vao = Default::GetSpriteVAO();
        }

        void Start() override {
            m_transform = m_world.GetComponent<UITransformComponent>(m_entityHandle);
        }

        void SetTexture(const std::shared_ptr<Texture>& texture) { m_texture = texture; }

        void Render(RenderContext& context) override;
    };
} // JE