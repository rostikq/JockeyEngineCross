//
// Created by rostikq on 12/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/State.h"
#include "networking/ClientImpl.h"

class TestClientState : public JE::State {
private:
    JE::ClientImpl m_client;
public:

    TestClientState(JE::Engine& engine) : State(engine), m_client() {}

    void Connect(const std::string& address);

    void ConnectToLocalServer(HSteamNetConnection serverConnection);

    ~TestClientState() override;
    void Initialize() override;
    void Update(double deltaTime) override;
    void Render() override;
};// JE