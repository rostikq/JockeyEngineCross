//
// Created by user on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_SHADER_H
#define JOCKEYENGINECROSS_SHADER_H

#include <JEngineDLL.h>
#include <string>

#include "IResource.h"

namespace JE {

    class JE_API Shader : public IResource {
    private:
        unsigned int m_id;
    public:
        Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
        ~Shader() = default;

        void Use();

        void Precache() {
            std::cout << "[Shader] " << m_id << " Precache" << std::endl;
        }
    };
}


#endif //JOCKEYENGINECROSS_SHADER_H