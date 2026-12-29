//
// Created by rostikq on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_DEFAULTSHADER_H
#define JOCKEYENGINECROSS_DEFAULTSHADER_H
#include "Shader.h"
#include "core/ResourceManager.h"

namespace JE::Default {
    inline std::shared_ptr<Shader> GetTest1Shader() {
        static auto Test1Shader = std::make_shared<Shader>(
        "#version 460 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec3 aColor;\n"
        "\n"
        "out vec3 color;\n"
        "\n"
        "void main(){\n"
        "gl_Position = vec4(aPos, 1.0);\n"
        "color = aColor;}\n"
        , "#version 460 core\n"
        "out vec4 FragColor;\n"
        "in vec3 color;\n"
        "void main()\n"
        "{\n"
            "FragColor = vec4(color, 1.0f);\n"
        "}");
        return Test1Shader;
    }

    inline void LoadDefaultShaders() {
        auto& r_m = ResourceManager::GetInstance();
        ResourceManager::GetInstance().AddResource("test1Shader",GetTest1Shader());
        ResourceManager::GetInstance().AddResource("default_lit",
            Shader::LoadFromFile("resources/shaders/default_lit_vert.glsl",
                "resources/shaders/default_lit_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_skinned_lit",
            Shader::LoadFromFile("resources/shaders/default_skinned_lit_vert.glsl",
                "resources/shaders/default_skinned_lit_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_shadowmap",
            Shader::LoadFromFile("resources/shaders/default_shadowmap_vert.glsl",
                "resources/shaders/default_shadowmap_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_unlit",
            Shader::LoadFromFile("resources/shaders/default_unlit_vert.glsl",
                "resources/shaders/default_unlit_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_skybox_shader",
            Shader::LoadFromFile("resources/shaders/default_skybox_vert.glsl",
                "resources/shaders/default_skybox_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_billboard",
            Shader::LoadFromFile("resources/shaders/default_billboard_vert.glsl",
                "resources/shaders/default_billboard_frag.glsl"));
        ResourceManager::GetInstance().AddResource("none_shader",
            Shader::LoadFromFile("resources/shaders/none_vert.glsl",
                "resources/shaders/none_frag.glsl"));
        ResourceManager::GetInstance().AddResource("default_sprite", Shader::LoadFromFile("resources/shaders/default_sprite_vert.glsl",
            "resources/shaders/default_sprite_frag.glsl"));
        ResourceManager::GetInstance().AddResource("s_string", Shader::LoadFromFile("resources/shaders/default_string_vert.glsl",
            "resources/shaders/default_string_frag.glsl"));
    }
} // JE::Default

#endif //JOCKEYENGINECROSS_DEFAULTSHADER_H