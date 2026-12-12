//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"
#include <JEngineDLL.h>

#include "misc/Vector.h"

namespace JE {
    struct JE_API ScaleNewEvent : Event {
        Vector3 newSize;

        EventType GetType() const override { return EventType::SCALE_NEW_EVENT; }
    };
} // JE