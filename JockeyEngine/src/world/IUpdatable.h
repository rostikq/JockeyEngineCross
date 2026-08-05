//
// Created by rostikq on 8/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>

namespace JE {
    class IUpdatable {
    public:
        virtual ~IUpdatable() = default;

        virtual void Update(double deltaTime) = 0;
    };
} // JE