//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"
#include "misc/Vector.h"
#include <JEngineDLL.h>

#include "world/ecs/EntityHandle.h"

namespace JE {
    struct JE_API PositionNewEvent : Event {
        EntityHandle author;
        Vector3 position;

        PositionNewEvent() : author(0) {
        }

        EventType GetType() const override { return EventType::POSITION_NEW_EVENT; }
    };
} // JE