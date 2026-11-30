//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Mesh.h"

namespace JE {
    void Mesh::Initialize() {
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);

        unsigned int vbo, ebo;

        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));


        glBindVertexArray(0);

        Logger::Info("Mesh ", vao, " initialized with ", vertices.size(), " vertices");
    }

    void Mesh::Render(const RenderContext& context) {
        auto m_shader = context.shader;
        if (m_shader == nullptr) return;


        glBindVertexArray(vao);
        m_shader->Use();
        m_shader->SetUniformInt("uTexture", 0);
        m_shader->SetUniformInt("uNormalMap", 1);
        m_shader->SetUniformInt("uShadowMap", 16);
        m_shader->SetUniformInt("uCubemap", 3);

        m_shader->SetUniformFloat("uTime", context.time);

        m_shader->SetUniformMat4x4("uProjectionMtx", context.projectionMatrix);
        m_shader->SetUniformMat4x4("uViewMtx", context.viewMatrix);
        m_shader->SetUniformMat4x4("uModelMtx", context.modelMatrix);
        m_shader->SetUniformMat4x4("uLightSpaceMtx", context.lightMatrix);
        m_shader->SetUniformVec3("uCameraPosition", context.cameraPosition);

        if (m_texture.contains("diffuse")) m_texture["diffuse"]->Use(0);
        if (m_texture.contains("normalmap")) {
            m_texture["normalmap"]->Use(1);
            m_shader->SetUniformInt("uUseNormalMap", 1);
        }
        else {
            m_shader->SetUniformInt("uUseNormalMap", 0);
        }

        glActiveTexture(GL_TEXTURE16);
        glBindTexture(GL_TEXTURE_2D, context.shadowmapId);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_CUBE_MAP, context.cubemapId);




        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);

        glBindVertexArray(0);
    }
}
