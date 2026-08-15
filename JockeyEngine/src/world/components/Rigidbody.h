//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "core/physics/PhysicsSystem.h"
#include "world/Component.h"

namespace JE {
    class JE_API Rigidbody : public Component {
    protected:
        PhysicsSystem& m_physicsSystem;

        JPH::BodyID m_bodyID;

        JPH::ObjectLayer m_layer;
        bool m_isDynamic;
        bool m_isActive;
        bool m_hasFrozenAngles;

        float m_friction = 0.5f;
    public:

        Rigidbody(Entity* owner, JPH::ObjectLayer layer = 0, bool isDynamic = false, bool isActive = false);
        ~Rigidbody() override;

        void Initialize() override;
        void Update(double deltaTime) override;

        void AddForce(Vector3 direction);
        void AddImpulse(Vector3 direction);

        void SetVelocity(Vector3 velocity);
        Vector3 GetVelocity();

        void FreezeRotation(bool freeze);

        void SetFriction(float friction);

        std::string GetSignature() const override { return "Rigidbody"; }
    };
} // JE