//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <Jolt/Physics/Collision/Shape/Shape.h>

#include "world/Component.h"

namespace JPH {
    //class ShapeRefC;
}

namespace JE {
    class JE_API Collider : public Component {
    protected:
        JPH::ShapeRefC m_shapeRefC;
    public:
        Collider(Entity* owner) : Component(owner) {};
        virtual ~Collider() {};

        JPH::ShapeRefC GetShape() {return m_shapeRefC;}

        std::string GetSignature() const override { return "Collider"; };
    };
} // JE