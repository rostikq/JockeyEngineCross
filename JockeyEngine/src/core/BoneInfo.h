//
// Created by rostikq on 8/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"

namespace JE {
    struct BoneInfo {
        int32_t BoneIndex;

        Matrix4x4 OffsetMatrix;
    };
} // JE