//
// Created by rostikq on 12/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>

#include <steam/steamnetworkingsockets.h>
#include <steam/isteamnetworkingutils.h>

#include "packets/PacketHeader.h"

namespace JE {
    class JE_API ServerImpl {
    private:
        bool m_isRunning = false;

        PacketHeader m_headerSample;

        HSteamListenSocket m_listenSocket{};
        SteamNetworkingIPAddr m_localAddr{};
        HSteamNetPollGroup m_pollGroup{};

        std::vector<HSteamNetConnection> m_connections;
    public:

        ServerImpl() {
            m_headerSample.version = 1;
        }
        ~ServerImpl() = default;

        static void StaticStatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback);

        void StatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback);

        void Start(int port);

        HSteamNetConnection CreateLocalClient() const;

        void Stop();

        void PollEvents();
    };
} // JE


