//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

namespace JE {
    class EntityHandle {
    private:
        unsigned int m_id;
        unsigned int m_generation;
    public:
        EntityHandle(unsigned int id, unsigned int generation = 0) {
            m_id = id;
            m_generation = generation;
        }

        bool operator==(const EntityHandle& other) const {
            return m_id == other.m_id && m_generation == other.m_generation;
        }
    };
}