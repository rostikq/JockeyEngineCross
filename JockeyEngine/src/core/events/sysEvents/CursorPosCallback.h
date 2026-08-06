//
// Created by rostikq on 8/6/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"

namespace JE {
    struct CursorPosCallback : public Event {
    public:
        double deltaX = 0, deltaY = 0;
        double newX = 0, newY = 0;

        EventType GetType() const override { return EventType::CURSOR_POS_CHANGE_EVENT; }
    };
} // JE