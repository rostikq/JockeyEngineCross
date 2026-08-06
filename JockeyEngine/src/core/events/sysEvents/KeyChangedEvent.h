//
// Created by rostikq on 8/6/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"

namespace JE {
    struct KeyChangedEvent :
    public Event {
    public:
        int Key, Scancode, Action, Mods;
        EventType GetType() const override { return EventType::KEY_CHANGE_EVENT; }
    };
} // JE