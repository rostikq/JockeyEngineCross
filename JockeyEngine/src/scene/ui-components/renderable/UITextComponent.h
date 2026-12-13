//
// Created by rostikq on 12/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/ResourceManager.h"
#include "resource/Font.h"
#include "resource/Shader.h"
#include "scene/Scene.h"
#include "scene/components/renderable/RenderableComponent.h"
#include "scene/ecs/IComponent.h"
#include "scene/ui-components/UITransformComponent.h"

namespace JE {
    class JE_API UITextComponent : public RenderableComponent {
    private:
        std::u32string m_text;
        unsigned int m_vao = 0;
        unsigned int m_vbo = 0;
        std::shared_ptr<Font> m_font;
        std::shared_ptr<Shader> m_shader;

        std::weak_ptr<UITransformComponent> m_transform;

        struct TextVertex {
            float x, y, u, v;
        };

        Vector4 m_color = Vector4{1};

        Vector2 m_textBounds{0};

        int m_verticesSize = 0;
        float m_fontScale = 1.0f;

        void RecalculateVao();
    public:
        UITextComponent(EntityHandle handle, Scene& world) : RenderableComponent(handle, world) {
            m_font = ResourceManager::GetInstance().GetResource<Font>("f_galaferra");
            m_shader = ResourceManager::GetInstance().GetResource<Shader>("s_string");
        };

        void Start() override {
            m_transform = m_world.GetComponent<UITransformComponent>(m_entityHandle);
        }


        void SetText(const std::u32string& text) {
            m_text = text;
            RecalculateVao();
        }

        void SetFontScale(float scale) { m_fontScale = scale; }
        float GetFontScale() const { return m_fontScale; }

        void SetFont(std::shared_ptr<Font> font) { m_font = font; RecalculateVao(); }
        std::shared_ptr<Font> GetFont() const { return m_font; }



        void Render(RenderContext& context) override;

        void SetColor(Vector4 color) { m_color = color; }
        Vector4 GetColor() const { return m_color; }
    };
} // JE