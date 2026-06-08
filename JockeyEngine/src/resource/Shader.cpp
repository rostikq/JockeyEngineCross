//
// Created by user on 6/7/2026.
//

#include "Shader.h"

namespace JE {
    Shader::Shader(const std::string &vertexSrc, const std::string &fragmentSrc) {
        unsigned int vtx = glCreateShader(GL_VERTEX_SHADER);

        const char* vtxStr = vertexSrc.c_str();
        const char* fragStr = fragmentSrc.c_str();

        glShaderSource(vtx, 1, &vtxStr, nullptr);

        glCompileShader(vtx);

        int status;
        char infoLog[512];
        glGetShaderiv(vtx, GL_COMPILE_STATUS, &status);

        if (status == GL_FALSE) {
            glGetShaderInfoLog(vtx, 512, nullptr, infoLog);
            std::cout << "ERROR::VERTEX::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
        }



        unsigned int frag = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(frag, 1,&fragStr, nullptr);
        glCompileShader(frag);

        glGetShaderiv(frag, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE) {
            glGetShaderInfoLog(frag, 512, nullptr, infoLog);
            std::cout << "ERROR::FRAGMENT::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
        }

        m_id = glCreateProgram();
        glAttachShader(m_id, vtx);
        glAttachShader(m_id, frag);
        glLinkProgram(m_id);

        glDeleteShader(vtx);
        glDeleteShader(frag);

        std::cout << "[Shader] Shader " << m_id << " program created" << std::endl;

    }

    void Shader::Use() {
        glUseProgram(m_id);
    }
}
