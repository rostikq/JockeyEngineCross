//
// Created by rostikq on 12/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/EventManager.h"
#include "core/State.h"
#include "networking/ServerImpl.h"


namespace JE {
    class ServerImpl;
    class EventManager;
}

class TestServerState : public JE::State {
private:
    JE::EventManager m_eventManager;
    JE::ServerImpl m_server;

    bool m_hasLocalClient = false;

    int m_port = 1488;
public:
    TestServerState(JE::Engine& engine, int port = 1488) : State(engine), m_server() {
        m_port = port;
    }

    ~TestServerState() override;

    HSteamNetConnection CreateLocalClient() const {
        return m_server.CreateLocalClient();
    }

    void Render() override;

    void Initialize() override;

    void Update(double deltaTime) override;
};
