//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include "misc/Vector.h"

namespace JE {
    struct JE_API RenderContext {
        Matrix4x4 projectionMatrix;
        Matrix4x4 viewMatrix;
    };
} // JE