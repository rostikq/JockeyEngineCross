//
// Created by rostikq on 6/7/2026.
//

#include "Shader.h"

#include "core/Logger.h"

namespace JE {
    Shader::Shader(const std::string &vertexSrc, const std::string &fragmentSrc) {
        const char* vtxStr = vertexSrc.c_str();
        const char* fragStr = fragmentSrc.c_str();

        const int vtx = CompileVertexShader(vtxStr);
        const int frag = CompileFragmentShader(fragStr);

        if (bool compilationSuccess = CompileProgram(vtx, frag)) {
            Logger::Info("[Shader] ", m_id, " program created");
        }
        else {
            Logger::Error("[Shader] ", m_id, " program creation failed");
        }
    }

    Shader::~Shader() {
        glDeleteProgram(m_id);
    }

    void Shader::Use() const {
        glUseProgram(m_id);
    }


    int Shader::GetUniformLocation(const std::string &name) {
        if (!m_precachedUniformPtrs.contains(name))
        m_precachedUniformPtrs[name] = glGetUniformLocation(m_id, name.c_str());

        return m_precachedUniformPtrs[name];
    }

    int Shader::CompileFragmentShader(const char* shaderSrc) {
        int status;
        char infoLog[512];

        unsigned int frag = glCreateShader(GL_FRAGMENT_SHADER);

        glShaderSource(frag, 1, &shaderSrc, nullptr);

        glCompileShader(frag);
        glGetShaderiv(frag, GL_COMPILE_STATUS, &status);

        if (status == GL_FALSE) {
            glGetShaderInfoLog(frag, 512, nullptr, infoLog);
            Logger::Error("ERROR::FRAGMENT::SHADER::COMPILATION_FAILED\n", std::string (infoLog), '\n');
        }

        return frag;
    }

    int Shader::CompileVertexShader(const char* shaderSrc) {
        int status;
        char infoLog[512];

        unsigned int vtx = glCreateShader(GL_VERTEX_SHADER);

        glShaderSource(vtx, 1, &shaderSrc, nullptr);

        glCompileShader(vtx);
        glGetShaderiv(vtx, GL_COMPILE_STATUS, &status);

        if (status == GL_FALSE) {
            glGetShaderInfoLog(vtx, 512, nullptr, infoLog);
            Logger::Error("ERROR::VERTEX::SHADER::COMPILATION_FAILED\n", std::string(infoLog), '\n');
        }

        return vtx;
    }

    bool Shader::CompileProgram(const int vertexId, const int fragmentId) {
        int status;
        char infoLog[512];

        m_id = glCreateProgram();
        glAttachShader(m_id, vertexId);
        glAttachShader(m_id, fragmentId);
        glLinkProgram(m_id);

        glGetProgramiv(m_id, GL_LINK_STATUS, &status);

        if (status == GL_FALSE) {
            glGetProgramInfoLog(m_id, 512, nullptr, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
            return false;
        }

        glDeleteShader(vertexId);
        glDeleteShader(fragmentId);

        return true;
    }
}
