//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <Jolt/Core/Core.h>
#include <Jolt/Core/IssueReporting.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>

namespace JE::PhysicsLayers {
    static constexpr JPH::ObjectLayer STATIC = 0;
    static constexpr JPH::ObjectLayer DYNAMIC = 1;
    static constexpr JPH::uint LAYERS_COUNT = 2;
}

namespace JE::PhysicsBroadphaseLayers {
    static constexpr JPH::BroadPhaseLayer STATIC(0);
    static constexpr JPH::BroadPhaseLayer DYNAMIC(1);
    static constexpr JPH::uint LAYERS_COUNT(2);
}

namespace JE {
    class PhysicsObjectLayerPairFilter : public JPH::ObjectLayerPairFilter {
    public:
        virtual bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::ObjectLayer inLayer2) const override {
            switch (inLayer1) {
                case PhysicsLayers::STATIC:
                    return (inLayer2 == PhysicsLayers::DYNAMIC);
                case PhysicsLayers::DYNAMIC:
                    return true;
                default:
                    JPH_ASSERT(false);
                    return false;
            }
        }
    };

    class PhysicsBPLayerInterface final : public JPH::BroadPhaseLayerInterface {
    private:
        JPH::BroadPhaseLayer m_objectsToBroadPhaseLayer[PhysicsLayers::LAYERS_COUNT];
    public:
        PhysicsBPLayerInterface() {
            m_objectsToBroadPhaseLayer[PhysicsLayers::STATIC] = PhysicsBroadphaseLayers::STATIC;
            m_objectsToBroadPhaseLayer[PhysicsLayers::DYNAMIC] = PhysicsBroadphaseLayers::DYNAMIC;
        }

        ~PhysicsBPLayerInterface() = default;

        JPH::uint GetNumBroadPhaseLayers() const override {
            return PhysicsBroadphaseLayers::LAYERS_COUNT;
        }

        JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override {
            JPH_ASSERT(inLayer < PhysicsLayers::LAYERS_COUNT);
            return m_objectsToBroadPhaseLayer[inLayer];
        }

    #if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
        virtual const char * GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const override {
            switch ((JPH::BroadPhaseLayer::Type)inLayer) {
                case PhysicsBroadphaseLayers::STATIC:
                    return "STATIC";
                case PhysicsBroadphaseLayers::DYNAMIC:
                    return "DYNAMIC";
                default:
                    JPH_ASSERT(false);
                    return "INVALID";
            }
        }
    #endif
    };

    class PhysicsObjectVsBroadcastFilter : public JPH::ObjectVsBroadPhaseLayerFilter {
    private:

    public:
        virtual bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2) const override {
            switch (inLayer1) {
                case PhysicsLayers::STATIC:
                    if (inLayer2 == PhysicsBroadphaseLayers::DYNAMIC) {
                        return true;
                    }
                    return false;
                case PhysicsLayers::DYNAMIC:
                    return true;
                default:
                    JPH_ASSERT(false);
                    return false;
            }
        }
    };
}