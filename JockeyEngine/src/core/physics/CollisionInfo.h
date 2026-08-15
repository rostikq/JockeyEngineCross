//
// Created by rostikq on 8/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <Jolt/Physics/Collision/ContactListener.h>

#include "misc/Vector.h"

namespace JE {
    struct CollisionInfo {
        std::vector<Vector3> contactPoints;
    };
} // JE