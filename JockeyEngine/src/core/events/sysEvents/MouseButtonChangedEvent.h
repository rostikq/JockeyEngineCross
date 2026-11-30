//
// Created by rostikq on 8/27/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"

namespace JE {
    struct MouseButtonChangedEvent : public Event {
        int button;
        int action;
        int mods;

        MouseButtonChangedEvent(int button, int action, int mods) : Event() {
            this->button = button;
            this->action = action;
            this->mods = mods;
        }

        EventType GetType() const override { return EventType::MOUSE_BUTTON_CHANGE_EVENT; }
    };
} // JE