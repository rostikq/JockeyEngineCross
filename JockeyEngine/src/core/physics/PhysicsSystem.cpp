//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "PhysicsSystem.h"

#include "AssertFailed.h"
#include "PhysicsLayers.h"
#include "PhysicsTrace.h"
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>

#include "RaycastResult.h"

namespace JE {

    PhysicsSystem::PhysicsSystem(unsigned int megabytesPrecached) {
        JPH::RegisterDefaultAllocator();

        JPH::Trace = JE::PhysicsTrace;
        JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = PhysicsAssertFailed);

        std::cout << "Factory before: " << JPH::Factory::sInstance << std::endl;
        JPH::Factory::sInstance = new JPH::Factory();
        std::cout << "Factory after: " << JPH::Factory::sInstance << std::endl;


        JPH::RegisterTypes();

        allocator = new JPH::TempAllocatorImpl(megabytesPrecached * 1024 * 1024);

        jobSystem = new JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, std::thread::hardware_concurrency() - 1);

        std::cout << "Physics System constructed\n";
    }

    PhysicsSystem::~PhysicsSystem() {
        Logger::Info("[PhysicsSystem] Destroyed");
    }

    void PhysicsSystem::Init() {
        PhysicsBPLayerInterface bpLayerInterface;
        PhysicsObjectVsBroadcastFilter broadPhaseFilter;
        PhysicsObjectLayerPairFilter objectLayerFilter;

        const JPH::uint cMaxBodies = pow(2, 16);
        const JPH::uint cNumBodyMutexes = 0;
        const JPH::uint cMaxBodyPairs = pow(2, 16);
        const JPH::uint cMaxContactConstraints = 1024;

        std::cout << "Factory = "
          << JPH::Factory::sInstance
          << '\n';

        std::cout << "Jolt ABI = "
                  << JPH::VerifyJoltVersionID()
                  << '\n';

        m_physicsSystem.Init(cMaxBodies, cNumBodyMutexes, cMaxBodyPairs, cMaxContactConstraints,
            m_BPLayerInterface, m_PhysicsObjectVsBroadcastFilter, m_PhysicsObjectLayerPairFilter);
        m_physicsSystem.SetContactListener(&m_PhysicsContactListener);


        Logger::Info("[PhysicsSystem] Initialized");
    }

    JPH::BodyID PhysicsSystem::CreateBoxBody(
    Vector3 position,
    Vector3 size,
    bool isActive,
    unsigned int layer)
    {
        JPH::BodyInterface& bodyInterface =
            m_physicsSystem.GetBodyInterface();

        JPH::BoxShapeSettings settings(
            JPH::Vec3(size.x, size.y, size.z)
        );

        auto result = settings.Create();

        printf("Shape result error: %s\n",
            result.HasError() ? result.GetError().c_str() : "none");

        if (result.HasError())
            return {};

        JPH::ShapeRefC shape = result.Get();

        JPH::BodyCreationSettings bodySettings(
            shape,
            JPH::RVec3(position.x, position.y, position.z),
            JPH::Quat::sIdentity(),
            isActive
                ? JPH::EMotionType::Dynamic
                : JPH::EMotionType::Static,
            JPH::ObjectLayer(layer)
        );

        JPH::Body* body =
            bodyInterface.CreateBody(bodySettings);

        printf("After CreateBody: %p\n", (void*)body);

        if (body == nullptr)
            return {};

        bodyInterface.AddBody(
            body->GetID(),
            isActive
                ? JPH::EActivation::Activate
                : JPH::EActivation::DontActivate
        );

        return body->GetID();
    }

    JPH::Factory *PhysicsSystem::GetFactory() {
        return JPH::Factory::sInstance;
    }

    Vector3 PhysicsSystem::GetPosition(JPH::BodyID id) {
        JPH::BodyInterface &body_interface = m_physicsSystem.GetBodyInterface();
        auto vec = body_interface.GetPosition(id);
        return  Vector3(vec.GetX(), vec.GetY(), vec.GetZ());
    }

    Vector3 PhysicsSystem::GetRotation(JPH::BodyID id) {
        JPH::BodyInterface &body_interface = m_physicsSystem.GetBodyInterface();
        auto quat = body_interface.GetRotation(id);
        auto vec = quat.GetEulerAngles();
        return  Vector3(glm::degrees(vec.GetX()), glm::degrees(vec.GetY()), glm::degrees(vec.GetZ()));
    }

    void PhysicsSystem::Update(double deltaTime) {
        m_physicsSystem.Update(deltaTime, 2, allocator, jobSystem);
    }

    void PhysicsSystem::SetGravity(Vector3 gravity) {
        m_physicsSystem.SetGravity(JPH::Vec3(gravity.x, gravity.y, gravity.z));
    }

    // RaycastResult PhysicsSystem::Raycast(Vector3 origin, Vector3 direction, std::vector<JPH::BodyID>& ignoreBodies) {
    //     JPH::RRayCast ray_cast(JPH::Vec3(origin.x, origin.y, origin.z),
    //                            JPH::Vec3(direction.x, direction.y, direction.z));
    //
    //     JPH::RayCastResult result;
    //
    //
    //     JPH::IgnoreMultipleBodiesFilter filter;
    //     if (!ignoreBodies.empty()) {
    //         for (auto& body : ignoreBodies) {
    //             filter.IgnoreBody(body);
    //         }
    //     }
    //
    //     auto& narrowCollisionQuery = m_physicsSystem.GetNarrowPhaseQuery();
    //
    //     RaycastResult finalResult;
    //     finalResult.isHit = narrowCollisionQuery.CastRay(ray_cast, result, {}, {}, filter);
    //
    //     if (finalResult.isHit) {
    //
    //         finalResult.hitEntity = reinterpret_cast<Entity*>(m_physicsSystem.GetBodyInterface().GetUserData(result.mBodyID));
    //         finalResult.hitPoint = (origin + direction * result.mFraction);
    //
    //         JPH::BodyLockRead lock(m_physicsSystem.GetBodyLockInterfaceNoLock(), result.mBodyID);
    //
    //         if (!lock.Succeeded()) {
    //             finalResult.isHit = false;
    //             return finalResult;
    //         }
    //
    //         const JPH::Body& body = lock.GetBody();
    //
    //         auto worldNormal = body.GetWorldSpaceSurfaceNormal(result.mSubShapeID2,
    //             JPH::Vec3(finalResult.hitPoint.x, finalResult.hitPoint.y, finalResult.hitPoint.z));
    //         finalResult.hitNormal = Vector3(worldNormal.GetX(), worldNormal.GetY(), worldNormal.GetZ());
    //     }
    //     return finalResult;
    // }
} // JE