//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Rigidbody.h"

#include "BoxCollider.h"
#include "world/Entity.h"
#include "world/World.h"

namespace JE {
    Rigidbody::Rigidbody(Entity *owner, JPH::ObjectLayer layer, bool isDynamic, bool isActive) : Component(owner),
    m_physicsSystem(owner->GetWorld()->GetPhysicsSystem()),
    m_layer(layer), m_isDynamic(isDynamic), m_isActive(isActive){
    }

    void Rigidbody::Initialize() {
        if (m_isInitialized) return;

        auto collider = m_owner->GetComponent<JE::Collider>();
        if (!collider.lock()) return;
        auto shapeRef = collider.lock()->GetShape();

        JPH::BodyCreationSettings bodyCreationSettings(shapeRef, JPH::RVec3(
            m_owner->GetPosition().x, m_owner->GetPosition().y, m_owner->GetPosition().z),
            JPH::Quat::sIdentity(),  (m_isDynamic) ? JPH::EMotionType::Dynamic : JPH::EMotionType::Static,
            m_layer);

        bodyCreationSettings.mFriction = m_friction;

        if (m_hasFrozenAngles) {
            bodyCreationSettings.mAllowedDOFs = JPH::EAllowedDOFs::TranslationX | JPH::EAllowedDOFs::TranslationY | JPH::EAllowedDOFs::TranslationZ;
        }

        JPH::Body* body = m_physicsSystem.GetBodyInterface().CreateBody(bodyCreationSettings);
        body->SetUserData(reinterpret_cast<JPH::uint64>(m_owner));

        if (!body) {
            Logger::Log("[Rigidbody] ", m_owner->id, " failed to initialize rigidbody");
        }

        m_physicsSystem.GetBodyInterface().AddBody(body->GetID(), (m_isActive) ? JPH::EActivation::Activate : JPH::EActivation::DontActivate);

        m_bodyID = body->GetID();

        Logger::Log("[Rigidbody] ", m_owner->id, " initialized rigidbody");

        Component::Initialize();
    }

    Rigidbody::~Rigidbody() {

    }

    void Rigidbody::Update(double deltaTime) {
        m_owner->SetPosition(m_physicsSystem.GetPosition(m_bodyID));
        if (!m_hasFrozenAngles)
        m_owner->SetRotation(m_physicsSystem.GetRotation(m_bodyID));
    }

    void Rigidbody::AddForce(Vector3 direction) {
        m_physicsSystem.GetBodyInterface().AddForce(m_bodyID, JPH::Vec3(direction.x, direction.y, direction.z));
        std::cout << m_physicsSystem.GetBodyInterface().GetPosition(m_bodyID).GetX() << std::endl;
    }

    void Rigidbody::SetVelocity(Vector3 velocity) {
        m_physicsSystem.GetBodyInterface().SetLinearVelocity(m_bodyID,
            JPH::Vec3(velocity.x, velocity.y, velocity.z));
    }

    Vector3 Rigidbody::GetVelocity() {
        auto vec = m_physicsSystem.GetBodyInterface().GetLinearVelocity(m_bodyID);
        return Vector3(vec.GetX(), vec.GetY(), vec.GetZ());
    }

    void Rigidbody::AddImpulse(Vector3 direction) {
        m_physicsSystem.GetBodyInterface().AddImpulse(m_bodyID, JPH::Vec3(direction.x, direction.y, direction.z));
    }

    void Rigidbody::FreezeRotation(bool freeze) {
        m_hasFrozenAngles = freeze;
    }

    void Rigidbody::SetFriction(float friction) {
        m_friction = friction;
    }
} // JE