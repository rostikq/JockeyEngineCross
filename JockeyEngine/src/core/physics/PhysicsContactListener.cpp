//
// Created by rostikq on 8/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "PhysicsContactListener.h"

#include <Jolt/Physics/Body/Body.h>

#include "CollisionInfo.h"

namespace JE {
    void PhysicsContactListener::OnContactAdded(
        const JPH::Body &inBody1, const JPH::Body &inBody2,
        const JPH::ContactManifold &inManifold,
        JPH::ContactSettings &ioSettings) {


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
    }

    void PhysicsContactListener::OnContactPersisted(const JPH::Body &inBody1, const JPH::Body &inBody2, const JPH::ContactManifold &inManifold, JPH::ContactSettings &ioSettings) {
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

    }

    void PhysicsContactListener::OnContactRemoved(const JPH::SubShapeIDPair &inSubShapePair) {

    }
} // JE