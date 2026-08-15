//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>
#include <string>

#include "core/physics/CollisionInfo.h"

namespace JE {
    class Entity;

    class JE_API Component {
    private:
    protected:
        bool m_isInitialized = false;
        Entity* m_owner;

    public:
        Component(Entity* owner) {
            m_owner = owner;
        }

        virtual void Initialize() {
            m_isInitialized = true;
        }

        virtual void Update(double deltaTime) {
        }

        virtual void OnCollisionEnter(CollisionInfo& info) {
        }

        virtual void OnCollisionPersistent(CollisionInfo& info) {

        }

        virtual void OnCollisionExit(CollisionInfo& info) {

        }

        virtual ~Component() = default;

        virtual std::string GetSignature() const = 0;

        class Compare {
        public:
            bool operator() (const std::shared_ptr<Component>& comp1, const std::shared_ptr<Component>& comp2) const {
                return comp1->GetSignature() < comp2->GetSignature();
            }
        };
    };
} // JE