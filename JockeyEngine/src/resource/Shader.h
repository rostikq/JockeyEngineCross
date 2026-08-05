//
// Created by rostikq on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_SHADER_H
#define JOCKEYENGINECROSS_SHADER_H

#include <JEngineDLL.h>
#include <map>
#include <string>
#include <fstream>
#include <sstream>

#include "IResource.h"
#include "misc/Vector.h"

namespace JE {

    class JE_API Shader : public IResource {
    private:
        unsigned int m_id = 0;

        std::map<std::string, int> m_precachedUniformPtrs;

        int GetUniformLocation(const std::string& name);

        int CompileFragmentShader(const char* shaderSrc);
        int CompileVertexShader(const char* shaderSrc);
        bool CompileProgram(const int vertexId, const int fragmentId);

    public:
        Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
        ~Shader();

        void SetUniformInt(const std::string& name, int value) {
            glUniform1i(GetUniformLocation(name), value);
        }

        void SetUniformFloat(const std::string& name, float value) {
            glUniform1f(GetUniformLocation(name), value);
        }

        void SetUniformVec2(const std::string& name, Vector2 value) {
            glUniform2f(GetUniformLocation(name), value.x, value.y);
        }

        void SetUniformVec3(const std::string& name, Vector3 value) {
            glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
        }

        void SetUniformVec4(const std::string& name, Vector4 value) {
            glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
        }

        void SetUniformMat4x4(const std::string& name, Matrix4x4 value) {
            glUniformMatrix4fv(GetUniformLocation(name), 1, false, &value[0][0]);
        }


        void Use() const;

        static std::shared_ptr<JE::Shader> LoadFromFile(const std::string& vertexDir, const std::string& fragmentDir) {
            std::ifstream vertexFile(vertexDir);
            std::ifstream fragmentFile(fragmentDir);

            auto vertexSrc = vertexFile.rdbuf();
            std::stringstream vertexStream;
            vertexStream << vertexSrc;

            auto fragmentSrc = fragmentFile.rdbuf();
            std::stringstream fragmentStream;
            fragmentStream << fragmentSrc;

            return std::make_shared<JE::Shader>(vertexStream.str(), fragmentStream.str());

        }
    };
}


#endif //JOCKEYENGINECROSS_SHADER_H