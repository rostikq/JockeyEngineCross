//
// Created by rostikq on 12/29/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Skybox.h"

namespace JE {
    void Skybox::Render(RenderContext &context) {
        if (!m_shader) return;

        m_shader->Use();
        m_shader->SetUniformMat4x4("uViewMtx",context.viewMatrix);
        m_shader->SetUniformMat4x4("uProjectionMtx",context.projectionMatrix);
        m_shader->SetUniformVec3("uCameraPosition", context.cameraPosition);

        m_shader->SetUniformInt("uSkyboxTexture", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture->GetId());
        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
    }
} // JE