//
// Created by rostikq on 12/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TestClientState.h"

#include "core/Engine.h"

void TestClientState::Initialize() {
    m_engine.GetWindowHandler().ToggleWindow(true);
    State::Initialize();
}

void TestClientState::Update(double deltaTime) {
    m_client.PollEvents();
}

void TestClientState::Render() {

}

void TestClientState::Connect(const std::string &address) {
    m_client.Connect(address);
}

void TestClientState::ConnectToLocalServer(HSteamNetConnection serverConnection) {
    m_client.ConnectToLocalServer(serverConnection);
}

TestClientState::~TestClientState() {
    m_client.Disconnect();
}
