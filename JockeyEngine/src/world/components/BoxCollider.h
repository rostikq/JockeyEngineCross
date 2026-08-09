//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Jolt.h>

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>


#include "Collider.h"
#include "core/Logger.h"
#include "misc/Vector.h"
#include "world/Component.h"
#include "world/Entity.h"

namespace JE {
    class JE_API BoxCollider : public Collider {
    public:
        BoxCollider(Entity *owner, Vector3 halfExtent);
    };
} // JE