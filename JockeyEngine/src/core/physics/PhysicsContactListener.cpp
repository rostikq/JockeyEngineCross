//
// Created by rostikq on 8/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "PhysicsContactListener.h"

#include <Jolt/Physics/Body/Body.h>

#include "world/Entity.h"

namespace JE {
    void PhysicsContactListener::OnContactAdded(
        const JPH::Body &inBody1, const JPH::Body &inBody2,
        const JPH::ContactManifold &inManifold,
        JPH::ContactSettings &ioSettings) {

        Entity* ent1 = reinterpret_cast<Entity *>(inBody1.GetUserData());
        Entity* ent2 = reinterpret_cast<Entity *>(inBody2.GetUserData());

        CollisionInfo ent1info;
        {
            int count = inManifold.mRelativeContactPointsOn1.size();
            std::vector<Vector3> contactPoints;
            contactPoints.reserve(count);
            while (count > 0) {
                JPH::RVec3 contactPoint = inManifold.GetWorldSpaceContactPointOn1(count-1);
                contactPoints.emplace_back(contactPoint.GetX(), contactPoint.GetY(), contactPoint.GetZ());
                count--;
            }

            ent1info.contactPoints = std::move(contactPoints);
        }

        if (ent1) //In case if collider's owner does not exist.
        ent1->OnCollisionEnter(ent1info);

        CollisionInfo ent2info;
        {
            int count = inManifold.mRelativeContactPointsOn2.size();
            std::vector<Vector3> contactPoints;
            contactPoints.reserve(count);
            while (count > 0) {
                JPH::RVec3 contactPoint = inManifold.GetWorldSpaceContactPointOn2(count-1);
                contactPoints.emplace_back(contactPoint.GetX(), contactPoint.GetY(), contactPoint.GetZ());
                count--;
            }

            ent2info.contactPoints = std::move(contactPoints);
        }

        if (ent2) //In case if collider's owner does not exist.
        ent2->OnCollisionEnter(ent2info);
    }

    void PhysicsContactListener::OnContactPersisted(const JPH::Body &inBody1, const JPH::Body &inBody2, const JPH::ContactManifold &inManifold, JPH::ContactSettings &ioSettings) {
        Entity* ent1 = reinterpret_cast<Entity *>(inBody1.GetUserData());
        Entity* ent2 = reinterpret_cast<Entity *>(inBody2.GetUserData());

        CollisionInfo ent1info;
        {
            int count = inManifold.mRelativeContactPointsOn1.size();
            std::vector<Vector3> contactPoints;
            contactPoints.reserve(count);
            while (count > 0) {
                JPH::RVec3 contactPoint = inManifold.GetWorldSpaceContactPointOn1(count-1);
                contactPoints.emplace_back(contactPoint.GetX(), contactPoint.GetY(), contactPoint.GetZ());
                count--;
            }

            ent1info.contactPoints = std::move(contactPoints);
        }

        if (ent1) //In case if collider's owner does not exist.
            ent1->OnCollisionPersistent(ent1info);

        CollisionInfo ent2info;
        {
            int count = inManifold.mRelativeContactPointsOn2.size();
            std::vector<Vector3> contactPoints;
            contactPoints.reserve(count);
            while (count > 0) {
                JPH::RVec3 contactPoint = inManifold.GetWorldSpaceContactPointOn2(count-1);
                contactPoints.emplace_back(contactPoint.GetX(), contactPoint.GetY(), contactPoint.GetZ());
                count--;
            }

            ent2info.contactPoints = std::move(contactPoints);
        }

        if (ent2) //In case if collider's owner does not exist.
            ent2->OnCollisionPersistent(ent2info);
    }

    void PhysicsContactListener::OnContactRemoved(const JPH::SubShapeIDPair &inSubShapePair) {

    }
} // JE