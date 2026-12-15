//
// Created by rostikq on 12/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "glm/fwd.hpp"

namespace JE {
    enum class PacketType : uint8_t {
        CS_VALIDATE_VERSION,
        SC_ACCEPT_VERSION,
        SC_REJECT_VERSION,
    };
} // JE