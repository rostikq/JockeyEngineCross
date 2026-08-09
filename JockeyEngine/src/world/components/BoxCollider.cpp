//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "BoxCollider.h"

namespace JE {
    BoxCollider::BoxCollider(Entity *owner, Vector3 halfExtent) : Collider(owner) {
        JPH::BoxShapeSettings settings(JPH::Vec3(halfExtent.x, halfExtent.y, halfExtent.z));
        JPH::BoxShape::ShapeResult result = settings.Create();
        m_shapeRefC = result.Get();

        Logger::Log("[BoxCollider] constructed at ", m_owner->id);
    };
} // JE