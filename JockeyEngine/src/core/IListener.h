#pragma once
//
// Created by rostikq on 7/5/2026.
//
#include <JEngineDLL.h>

#include "Event.h"

namespace JE {

    class JE_API IListener{
    public:
        virtual ~IListener() = default;

        virtual void OnEvent(const Event& event) = 0;
    };
} // JE