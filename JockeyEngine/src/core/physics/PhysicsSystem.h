//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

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

#include "AssertFailed.h"
#include "PhysicsContactListener.h"
#include "PhysicsLayers.h"
#include "PhysicsTrace.h"
#include "RaycastResult.h"
#include "misc/Vector.h"


namespace JE {
    class JE_API PhysicsSystem {
    private:
        JE::PhysicsBPLayerInterface m_BPLayerInterface;
        JE::PhysicsObjectLayerPairFilter m_PhysicsObjectLayerPairFilter;
        JE::PhysicsObjectVsBroadcastFilter m_PhysicsObjectVsBroadcastFilter;
        JE::PhysicsContactListener m_PhysicsContactListener;

        JPH::JobSystemThreadPool* jobSystem;
        JPH::TempAllocatorImpl* allocator;

        JPH::PhysicsSystem m_physicsSystem;
    public:
        PhysicsSystem(unsigned int MBsPrecached = 10);
        ~PhysicsSystem();

        void Init();
        void Update(double deltaTime);

        JPH::Factory* GetFactory();

        JPH::BodyID CreateBoxBody(Vector3 position, Vector3 size, bool isActive, unsigned int layer);

        Vector3 GetPosition(JPH::BodyID id);
        Vector3 GetRotation(JPH::BodyID id);

        // RaycastResult Raycast(Vector3 origin, Vector3 direction, std::vector<JPH::BodyID>& ignoreBodies);

        JPH::PhysicsSystem& GetPhysicsSystem() { return m_physicsSystem; }
        JPH::BodyInterface& GetBodyInterface() { return m_physicsSystem.GetBodyInterface(); }

        void SetGravity(Vector3 gravity);
    };
} // JE