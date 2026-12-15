//
// Created by rostikq on 12/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <cstdint>

#include "PacketType.h"

namespace JE {
    struct PacketHeader {
        char magic[6] = "jepcq";
        uint16_t version = 1;
        PacketType type;

        bool IsSignatureEqual(const PacketHeader& header) const {
            return memcmp(magic, header.magic, 6) == 0 && version == header.version;
        }
    };
} // JE