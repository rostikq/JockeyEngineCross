//
// Created by rostikq on 8/15/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "SkinnedMesh.h"

#include <array>

namespace JE {
    SkinnedMesh::SkinnedMesh(std::vector<SkinnedVertex> &vertices, std::vector<uint32_t> &indices):
    m_vertices(std::move(vertices)), m_indices(std::move(indices)){
        glGenVertexArrays(1, &m_VAO);
        glBindVertexArray(m_VAO);

        glGenBuffers(1, &m_VBO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glGenBuffers(1, &m_EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

        glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(SkinnedVertex), &m_vertices[0], GL_STATIC_DRAW);

        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(uint32_t), &m_indices[0], GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*)(offsetof(SkinnedVertex, Normal)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*)(offsetof(SkinnedVertex, TexCoord)));
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(SkinnedVertex), (void*)(offsetof(SkinnedVertex, BoneWeight)));
        glEnableVertexAttribArray(4);
        glVertexAttribIPointer(4, 4, GL_INT, sizeof(SkinnedVertex), (void*)(offsetof(SkinnedVertex, BoneIndex)));

        glBindVertexArray(0);
    }

    SkinnedMesh::~SkinnedMesh() {
    }

    void SkinnedMesh::Render(RenderContext &ctx, std::array<Matrix4x4, 100>& matrices) {
        if (ctx.shader == nullptr) return;

        ctx.shader->Use();
        ctx.shader->SetUniformMat4x4("uProjectionMtx",ctx.projectionMatrix);
        ctx.shader->SetUniformMat4x4("uViewMtx",ctx.viewMatrix);
        ctx.shader->SetUniformMat4x4("uModelMtx",ctx.modelMatrix);
        ctx.shader->SetUniformMat4x4("uLightSpaceMtx", ctx.lightMatrix);

        if (m_texture)
            m_texture->Use();

        glActiveTexture(GL_TEXTURE16);
        glBindTexture(GL_TEXTURE_2D, ctx.shadowmapId);


        ctx.shader->SetUniformInt("uTexture", 0);
        ctx.shader->SetUniformInt("uShadowMap", 16);

        for (int matrixIndex = 0; matrixIndex < matrices.size(); matrixIndex++) {
            ctx.shader->SetUniformMat4x4("uFinalBonesMtxs[" + std::to_string(matrixIndex) + "]", matrices[matrixIndex]);
        }

        GLenum error;

        while ((error = glGetError()) != GL_NO_ERROR)
        {
            std::cout
                << "OpenGL error before draw: 0x"
                << std::hex
                << error
                << std::dec
                << '\n';
        }

        glBindVertexArray(m_VAO);
        glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }
} // JE