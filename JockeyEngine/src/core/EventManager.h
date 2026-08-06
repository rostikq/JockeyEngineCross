//
// Created by rostikq on 7/5/2026.
// Copyright (c) Definitely Not A Corporation
// All rights reserved
//

#pragma once
#include <map>
#include <queue>
#include <typeindex>
#include <JEngineDLL.h>

#include "IListener.h"

namespace JE {
    class JE_API EventManager {
    private:
        std::vector<IListener*> m_listeners;
        std::queue<std::shared_ptr<Event>> m_events;

        void DispatchEvent(Event* event) const;
    public:
        void AddListener(IListener* listener);
        void RemoveListener(IListener* listener);

        void PendEvent(std::shared_ptr<Event> event);
        void DispatchAllEvents();

        void ForceEvent(std::shared_ptr<Event> event) const { DispatchEvent(event.get()); } // Unrecommended to use this.
    };
}