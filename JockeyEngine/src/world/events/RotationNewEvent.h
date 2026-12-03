//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"
#include <JEngineDLL.h>

#include "misc/Vector.h"
#include "world/ecs/EntityHandle.h"

namespace JE {
    struct JE_API RotationNewEvent : Event {
        EntityHandle author;
        Quaternion rotation;

        RotationNewEvent() : author(0) {}

        EventType GetType() const override {return EventType::ROTATION_NEW_EVENT; }
    };
} // JE