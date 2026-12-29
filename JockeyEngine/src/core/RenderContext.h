//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include <memory>
#include "../resource/Shader.h"

#include "misc/Vector.h"
#include "scene/components/lighting/PointLight.h"

namespace JE {
    struct JE_API RenderContext {
        Matrix4x4 projectionMatrix{1};
        Matrix4x4 viewMatrix{1};
        Matrix4x4 modelMatrix{1};
        Matrix4x4 lightMatrix{1};
        Vector3 cameraPosition{0};
        Vector3 cameraRight{0};
        Vector3 cameraUp{0};

        Vector3 globalLightDirection{-0.5f, -1.0f, -0.3f};
        Vector3 globalLightColor{1};
        float globalLightIntensity = 1;
        Vector3 ambientColor{0.3843, 0.4118, 0.5961};

        PointLight::PointLightData pointLightData[8] {};

        std::shared_ptr<Shader> shader;
        float time = 0;
        bool shaderLock = false;
        unsigned int shadowmapId = 0;
        unsigned int cubemapId = 0;
    };
} // JE