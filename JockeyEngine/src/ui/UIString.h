//
// Created by rostikq on 8/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "UIElement.h"
#include <JEngineDLL.h>

#include "core/ResourceManager.h"
#include "resource/Font.h"
#include "world/IRenderable.h"

namespace JE {
    class JE_API UIString : public UIElement,
    public IRenderable {

    private:
        std::shared_ptr<Font> m_font;
        std::shared_ptr<Shader> m_shader;

        std::string m_text;
        float m_scale;

        unsigned int m_vertexCount = 0;
        int m_horizontalAlignment = -1;

        Vector2 m_boundingBox{};

        unsigned int m_vao{}, m_vbo{};

        Vector4 m_color{1.0f, 1.0f, 1.0f, 1.0f};

        void InitVAO();

        void UpdateVAO();

    public:
        UIString(EventManager& eventManager, const Vector2& position,
            const std::string& text, std::shared_ptr<Font> font = nullptr,
            float scale = 1.0f) :
        UIElement(eventManager, position), m_font(font), m_text(text), m_scale(scale){
            if (font == nullptr) {
                m_font = JE::ResourceManager::GetInstance().GetResource<Font>("f_galafera");
            }
            m_shader = JE::ResourceManager::GetInstance().GetResource<Shader>("s_string");
            InitVAO();
            UpdateVAO();
        }

        ~UIString() override;

        void SetColor(Vector4 color) { m_color = color; }
        void SetColor(float r, float g, float b, float a) { m_color = {r, g, b, a}; }

        void SetScale(float scale) { m_scale = scale; }
        void SetText(const std::string& text) { m_text = text; UpdateVAO(); }

        void Render(RenderContext &ctx) override;
    };
} // JE