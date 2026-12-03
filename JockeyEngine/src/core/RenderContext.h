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

namespace JE {
    struct JE_API RenderContext {
        Matrix4x4 projectionMatrix;
        Matrix4x4 viewMatrix;
        Matrix4x4 modelMatrix;
        Matrix4x4 lightMatrix;
        Vector3 cameraPosition;
        Vector3 cameraRight;
        Vector3 cameraUp;
        std::shared_ptr<Shader> shader;
        float time;
        bool shaderLock = false;
        unsigned int shadowmapId;
        unsigned int cubemapId;
    };
} // JE