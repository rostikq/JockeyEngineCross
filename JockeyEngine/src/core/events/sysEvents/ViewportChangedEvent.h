//
// Created by rostikq on 7/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"

namespace JE {
    struct ViewportChangedEvent : public Event {
        int width, height;

        EventType GetType() const override { return EventType::VIEWPORT_CHANGE_EVENT; }
    };
} // JE