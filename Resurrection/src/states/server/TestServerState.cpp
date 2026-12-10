//
// Created by rostikq on 12/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TestServerState.h"

#include "core/Logger.h"
#include "networking/ServerImpl.h"

void TestServerState::Initialize() {
    m_server.Start(m_port);
    JE::Logger::Info("[TestServerState] Server started on port " + std::to_string(m_port));
    State::Initialize();
}

TestServerState::~TestServerState() {
    m_server.Stop();
}

void TestServerState::Update(double deltaTime) {
    m_server.PollEvents();
}

void TestServerState::Render() {

}
