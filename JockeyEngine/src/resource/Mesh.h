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
        Vector3 tangent;
    };

    class JE_API Mesh {
    private:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        unsigned int vao;

        std::map<std::string, std::shared_ptr<Texture>> m_texture;
    public:
        Mesh(std::vector<Vertex> verticess, std::vector<unsigned int> indicess) :
        vertices(std::move(verticess)), indices(std::move(indicess)) {
        }

        void SetTexture(std::shared_ptr<Texture> texture, const std::string& type = "diffuse") { m_texture[type] = texture; }

        void Initialize();

        std::vector<Vertex>& GetVertices() {
            return vertices;
        }

        std::vector<unsigned int>& GetIndices() {
            return indices;
        }

        void Render(const RenderContext& context);
    };
}