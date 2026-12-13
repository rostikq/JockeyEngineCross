//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <iostream>

#include "scene/ecs/IComponent.h"

namespace JE {
    class JE_API TestComponent : public IComponent {

    public:
        static constexpr const char* NAME = "TestComponent";

        TestComponent(EntityHandle handle, Scene& world) : IComponent(handle, world) {

        }

        void Start() override {
            std::cout << "Hello scene from TestComponent!" << std::endl;

            IComponent::Start();
        }

        std::string GetName() const override { return "TestComponent"; }
    };
} // JE