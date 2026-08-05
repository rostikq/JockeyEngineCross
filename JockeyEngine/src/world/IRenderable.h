//
// Created by rostikq on 7/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>
#include "core/RenderContext.h"

namespace JE {
    class JE_API IRenderable {
    public:
        virtual ~IRenderable() = default;

        virtual void Render(RenderContext& ctx) = 0;
    };
} // JE