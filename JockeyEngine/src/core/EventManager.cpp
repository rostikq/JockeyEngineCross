//
// Created by rostikq on 7/5/2026.
// Copyright (c) Definitely Not A Corporation
// All rights reserved
//

#include "EventManager.h"
#include <algorithm>

namespace JE {
    void EventManager::AddListener(IListener *listener) {
        if (std::find(m_listeners.begin(), m_listeners.end(), listener) == m_listeners.end()) {
            m_listeners.push_back(listener);
        }
    }
    void EventManager::RemoveListener(IListener *listener) {
        if (m_listeners.empty()) return;
        std::erase(m_listeners, listener);
    }

    void EventManager::PendEvent(std::shared_ptr<Event> event) {
        m_events.push(event);
    }

    void EventManager::DispatchAllEvents() {
        if (m_listeners.empty() || m_events.empty()) return;

        while (!m_events.empty()) {
            auto& event = m_events.front();
            DispatchEvent(event.get());
            m_events.pop();
        }
    }

    void EventManager::DispatchEvent(Event* event) const {
        if (m_listeners.empty()) return;

        for (auto& listener : m_listeners) {
            listener->OnEvent(*event);
        }
    }
}
