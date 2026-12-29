//
// Created by rostikq on 12/29/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/Event.h"
#include "misc/Vector.h"
#include "scene/ecs/EntityHandle.h"

namespace JE {
    struct TransformMatrixChangeEvent : public Event {
        EntityHandle author;

        TransformMatrixChangeEvent(EntityHandle author, Matrix4x4 newMatrix) :
        author(author),
        newMatrix(newMatrix) {}

        Matrix4x4 newMatrix;
        EventType GetType() const override { return EventType::TRANSFORM_MATRIX_CHANGE_EVENT; }
    };
} // JE