//
// Created by rostikq on 8/15/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "Texture.h"
#include "misc/Vector.h"
#include <JEngineDLL.h>

#include "core/RenderContext.h"

namespace JE {
    struct SkinnedVertex {
        Vector3 Position;
        Vector3 Normal;
        Vector2 TexCoord;
        float BoneWeight[4] { 0, 0, 0 ,0};
        int32_t BoneIndex[4] {-1, -1, -1, -1};
    };

    class JE_API SkinnedMesh {
    private:
        std::vector<SkinnedVertex> m_vertices;
        std::vector<uint32_t> m_indices;

        std::shared_ptr<Texture> m_texture;

        unsigned int m_VAO = 0, m_VBO = 0, m_EBO = 0;
    public:
        SkinnedMesh(std::vector<SkinnedVertex>& vertices, std::vector<uint32_t>& indices);
        ~SkinnedMesh();

        void SetTextureForAllMeshes(std::shared_ptr<Texture> texture) {
            m_texture = texture;
        }

        void Render(RenderContext &ctx, std::array<Matrix4x4, 100>& matrices);
    };
} // JE