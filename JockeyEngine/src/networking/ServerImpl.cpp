//
// Created by rostikq on 12/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "ServerImpl.h"

#include "core/Logger.h"
#include <steam/isteamnetworkingutils.h>
#include <steam/isteamnetworkingsockets.h>

#include <steam/steamnetworkingsockets.h>

#include "core/ByteBuffer.h"
#include "packets/PacketHeader.h"

namespace JE {
    ISteamNetworkingSockets* g_networkingInterface = nullptr;

    void ServerImpl::StaticStatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback) {
        auto* ths = reinterpret_cast<ServerImpl *>(SteamNetworkingSockets()->GetConnectionUserData(pCallback->m_hConn));
        ths->StatusChangedCallback(pCallback);
    }

    void ServerImpl::StatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback) {
        switch (pCallback->m_info.m_eState) {
            case k_ESteamNetworkingConnectionState_Connecting: {
                m_connections.push_back(pCallback->m_hConn);
                g_networkingInterface->AcceptConnection(pCallback->m_hConn);
                g_networkingInterface->SetConnectionPollGroup(pCallback->m_hConn, m_pollGroup);
                Logger::Info("[ServerImpl] Connection accepted");

                break;
            }
            case k_ESteamNetworkingConnectionState_Connected: {
                Logger::Info("[ServerImpl] Connection established");
                break;
            }
            case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
            case k_ESteamNetworkingConnectionState_ClosedByPeer:
                Logger::Info("[ServerImpl] Connection closed by peer");
                g_networkingInterface->CloseConnection(pCallback->m_hConn, 0, nullptr, false);
                break;
            default:
                break;
        }
    }


    void ServerImpl::Start(int port) {
        g_networkingInterface = SteamNetworkingSockets();

        SteamNetworkingIPAddr serverAddress{};
        serverAddress.Clear();
        serverAddress.m_port = port;

        SteamNetworkingConfigValue_t options[2];
        options[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,reinterpret_cast<void*>(StaticStatusChangedCallback) );
        options[1].SetInt64(k_ESteamNetworkingConfig_ConnectionUserData, reinterpret_cast<int64_t>(this));

        m_listenSocket = g_networkingInterface->CreateListenSocketIP(serverAddress, 2, options);
        if (m_listenSocket == k_HSteamListenSocket_Invalid) {
            Logger::Error("[ServerImpl] Failed to create listen socket");
            g_networkingInterface->CloseListenSocket(m_listenSocket);
            return;
        }
        Logger::Info("[ServerImpl] Listening on port ", port, "...");

        m_pollGroup = g_networkingInterface->CreatePollGroup();

        m_isRunning = true;
    }

    void ServerImpl::PollEvents() {
        g_networkingInterface->RunCallbacks();

        ISteamNetworkingMessage* incomingMsgs[1000];

        int numMsgs = g_networkingInterface->ReceiveMessagesOnPollGroup(m_pollGroup, incomingMsgs, 1000);
        if (numMsgs == 0 ) return;
        Logger::Info("[ServerImpl] Received messages");

        for (auto i = 0; i < numMsgs; i++) {
            ISteamNetworkingMessage* msg = incomingMsgs[i];

            Logger::Info("[ServerImpl]", msg->GetSize(), " bytes from ", msg);
            ByteBuffer buffer(msg->GetData(), msg->GetSize());

            auto header = buffer.Read<PacketHeader>();
            if (!m_headerSample.IsSignatureEqual(header)) {
                Logger::Warn("[ServerImpl] Invalid packet magic or version, suspicious packet detected");
                std::erase(m_connections, msg->GetConnection());
                g_networkingInterface->CloseConnection(msg->GetConnection(), ESteamNetConnectionEnd::k_ESteamNetConnectionEnd_AppException_Min + 1, nullptr, false);
                msg->Release();
            }
        }
    }

    HSteamNetConnection ServerImpl::CreateLocalClient() const {
        if (!m_isRunning) return k_HSteamNetConnection_Invalid;
        HSteamNetConnection cTsConnection = k_HSteamNetConnection_Invalid;
        HSteamNetConnection sTcConnection = k_HSteamNetConnection_Invalid;
        g_networkingInterface->CreateSocketPair(
            &cTsConnection,
            &sTcConnection,
            false, nullptr, nullptr);

        g_networkingInterface->SetConnectionPollGroup(sTcConnection, m_pollGroup);

        Logger::Info("[ServerImpl] Created local client");

        return cTsConnection;
    }

    void ServerImpl::Stop() {
        g_networkingInterface->CloseListenSocket(m_listenSocket);
        g_networkingInterface->DestroyPollGroup(m_pollGroup);
        m_isRunning = false;
        Logger::Info("[ServerImpl] Server stopped");
    }
} // JE