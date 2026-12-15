//
// Created by rostikq on 12/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>
#include <memory>
#include <string>
#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include "core/ByteBuffer.h"

namespace JE {
    class JE_API ClientImpl {
    private:
        HSteamNetConnection m_serverConnection = k_HSteamNetConnection_Invalid;

        static void StaticStatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback);
        void StatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback);

        ClientImpl(HSteamNetConnection connection) {
            m_serverConnection = connection;
        }

        bool m_isConnected = false;
        bool m_isLocalServer = false;
    public:
        ClientImpl() = default;

        void Connect(const std::string& connectionAddress);
        void ConnectToLocalServer(HSteamNetConnection serverConnection);
        void Disconnect();

        void PollEvents();

        void Send(ByteBuffer& buffer);
    };
} // JE