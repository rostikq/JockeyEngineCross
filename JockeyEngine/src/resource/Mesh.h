//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include "Shader.h"
#include <JEngineDLL.h>
#include "Texture.h"
#include "core/RenderContext.h"
#include "misc/Vector.h"

namespace JE {
    struct Vertex {
        Vector3 position;
        Vector3 normal;
        Vector2 uv;
    };

    class JE_API Mesh {
    private:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        unsigned int vao;

        std::shared_ptr<Texture> m_texture;
    public:
        Mesh(std::vector<Vertex> verticess, std::vector<unsigned int> indicess) :
        vertices(std::move(verticess)), indices(std::move(indicess)) {
        }

        void SetTexture(std::shared_ptr<Texture> texture) { m_texture = texture; }

        void Initialize();

        void Render(const RenderContext& context);
    };
}