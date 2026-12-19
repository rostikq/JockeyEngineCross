//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

namespace JE {
    class JE_API EntityHandle {
        unsigned int m_id;

    public:
        EntityHandle(unsigned int id) {
            m_id = id;
        }

        bool operator==(const EntityHandle &other) const {
            return m_id == other.m_id;
        }

        unsigned int GetId() const { return m_id; }

        static EntityHandle Null() {
            return {UINT32_MAX};
        }

        bool IsNull() const { return m_id == UINT32_MAX; }
    };
} // JE
