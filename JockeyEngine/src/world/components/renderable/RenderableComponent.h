//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "world/ecs/IComponent.h"

namespace JE {
    class RenderContext;

    class JE_API RenderableComponent: public IComponent {
    protected:

    public:
        static constexpr const char* NAME = "RenderableComponent";
        std::string GetName() const override { return NAME; }

        RenderableComponent(EntityHandle handle, World& world) : IComponent(handle, world) {
        }

        virtual void Render(RenderContext& context) = 0;
    };
} // JE