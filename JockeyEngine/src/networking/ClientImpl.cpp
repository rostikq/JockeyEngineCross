//
// Created by rostikq on 12/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "ClientImpl.h"

#include <steam/isteamnetworkingsockets.h>
#include <steam/isteamnetworkingutils.h>

#include "core/Logger.h"
#include "misc/DisconnectionReason.h"
#include "packets/PacketHeader.h"

static ISteamNetworkingSockets *g_networkingInterface = nullptr;

namespace JE {
    void ClientImpl::StaticStatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback) {
        reinterpret_cast<ClientImpl*>(g_networkingInterface->GetConnectionUserData(pCallback->m_hConn))->StatusChangedCallback(pCallback);
    }

    void ClientImpl::StatusChangedCallback(SteamNetConnectionStatusChangedCallback_t *pCallback) {
        switch (pCallback->m_info.m_eState) {
            case k_ESteamNetworkingConnectionState_Connected: {
                Logger::Info("[ClientImpl] Connection established");

                m_isConnected = true;

                ByteBuffer buffer(1024);

                PacketHeader header;

                Logger::Info("[ClientImpl] Sending version validation packet");
                header.version = 2;
                header.type = PacketType::CS_VALIDATE_VERSION;

                buffer.Write(header);

                Send(buffer);
                break;
            }
            case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
            case k_ESteamNetworkingConnectionState_ClosedByPeer:
                Disconnect();
                Logger::Info("[ClientImpl] Connection closed by peer, reason: ",
                    Networking::GetDisconnectReason(pCallback->m_info.m_eEndReason));
                break;
        }
    }

    void ClientImpl::Connect(const std::string &connectionAddress) {
        if (m_isConnected) return;

        if (g_networkingInterface == nullptr) {
            g_networkingInterface = SteamNetworkingSockets();
        }

        SteamNetworkingIPAddr ip{};
        ip.ParseString(connectionAddress.c_str());

        SteamNetworkingConfigValue_t options[2];
        options[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, reinterpret_cast<void*>(StaticStatusChangedCallback));
        options[1].SetInt64(k_ESteamNetworkingConfig_ConnectionUserData, reinterpret_cast<int64_t>(this));


        if ( m_serverConnection = g_networkingInterface->ConnectByIPAddress(ip, 2, options);
            m_serverConnection == k_HSteamNetConnection_Invalid) {
            Logger::Error("[ClientImpl] Failed to connect to ", connectionAddress);
            return;
        };

        Logger::Info("[ClientImpl] Connected to ", connectionAddress);

        m_isConnected = true;
    }

    void ClientImpl::ConnectToLocalServer(HSteamNetConnection serverConnection) {
        if (m_isConnected) return;

        if (g_networkingInterface == nullptr) {
            g_networkingInterface = SteamNetworkingSockets();
        }
        m_serverConnection = serverConnection;

        SteamNetworkingUtils()->SetConfigValue(
            k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
            k_ESteamNetworkingConfig_Connection,
            m_serverConnection, k_ESteamNetworkingConfig_Ptr, reinterpret_cast<void*>(StaticStatusChangedCallback));
        SteamNetworkingUtils()->SetConfigValue(
            k_ESteamNetworkingConfig_ConnectionUserData,
            k_ESteamNetworkingConfig_Connection,
            m_serverConnection, k_ESteamNetworkingConfig_Int64, this);

        Logger::Info("[ClientImpl] Connected to localhost");
        m_isLocalServer = true;
    }

    void ClientImpl::Disconnect() {
        if (!m_isConnected) return;

        g_networkingInterface->CloseConnection(m_serverConnection, 0, nullptr, false);

        m_isConnected = false;
    }

    void ClientImpl::PollEvents() {
        g_networkingInterface->RunCallbacks();
    }

    void ClientImpl::Send(ByteBuffer& buffer) {
        if (!m_isConnected) return;
        g_networkingInterface->SendMessageToConnection(
            m_serverConnection, buffer.GetSpan().data(),
            buffer.GetSpan().size(), k_nSteamNetworkingSend_Reliable,
            nullptr);
    }
} // JE