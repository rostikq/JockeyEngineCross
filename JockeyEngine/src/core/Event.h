#pragma once
#include "events/EventType.h"
//
// Created by rostikq on 7/5/2026.
//


namespace JE {
    struct Event {
    public:
        virtual ~Event() = default;
        virtual EventType GetType() const = 0;
    };
} // JE