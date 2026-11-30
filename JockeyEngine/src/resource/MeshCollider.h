//
// Created by rostikq on 8/27/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "IResource.h"
#include <memory>
#include <Jolt/Physics/Collision/Shape/Shape.h>

#include "Model.h"

namespace JE {
    class JE_API MeshCollider : public IResource {
    private:
        JPH::ShapeRefC m_shapeRef;
    public:
        MeshCollider(std::shared_ptr<Model> model);

        JPH::ShapeRefC GetShape() {
            return m_shapeRef;
        }
    };
} // JE