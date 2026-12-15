//
// Created by rostikq on 12/14/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <map>
#include <string>
#include <JEngineDLL.h>

namespace JE::Networking {
    inline JE_API std::string GetDisconnectReason(int reason) {
        switch (reason) {
            case 0: return "Server is closed";
            case ESteamNetConnectionEnd::k_ESteamNetConnectionEnd_AppException_Min + 1: return "Detected malicious packets from client";
            case ESteamNetConnectionEnd::k_ESteamNetConnectionEnd_App_Min + 1: return "Client got kicked";
            case ESteamNetConnectionEnd::k_ESteamNetConnectionEnd_App_Min + 2: return "Client got banned";
            default: return "Unknown";
        }
    };
}
