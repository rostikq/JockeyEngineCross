//
// Created by rostikq on 7/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>

#include "UIElement.h"
#include "resource/Texture.h"
#include "world/IRenderable.h"

namespace JE {
    class JE_API Sprite : public UIElement, public IRenderable {
    private:
        Vector2 m_size;

        std::shared_ptr<Texture> m_texture;
        std::shared_ptr<Shader> m_shader;

        unsigned int m_vao = 0;

        Matrix4x4 m_modelMatrix{1};

    public:
        Sprite(EventManager& eventManager, const Vector2 position, Vector2 size = {100, 100},
            const std::shared_ptr<Texture>& texture = nullptr);

        ~Sprite() override = default;

        void SetTexture(const std::shared_ptr<Texture>& texture) { m_texture = texture; }

        void SetSize(Vector2 size) {
            m_size = size;
        }

        void Render(RenderContext &ctx) override;
    };

} // JE