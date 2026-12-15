//
// Created by rostikq on 12/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace JE {
    class ByteBuffer {
    private:
        std::vector<std::byte> m_buffer;
        size_t m_readPos = 0;
    public:
        explicit ByteBuffer(const size_t reservedSpace = 512) {
            m_buffer.reserve(reservedSpace);
        }

        ByteBuffer(const void* data, const size_t size) {
            m_buffer.insert(m_buffer.end(), static_cast<const std::byte*>(data), static_cast<const std::byte*>(data) + size);
        }

        template<typename T>
        requires std::is_trivially_copyable_v<T>
        void Write(T& obj) {
            const std::byte* data = reinterpret_cast<std::byte*>(&obj);
            m_buffer.insert(m_buffer.end(), data, data + sizeof(T));
            m_readPos += sizeof(T);
        }

        template<typename T>
        requires std::is_trivially_copyable_v<T>
        T Read() {
            if (m_readPos + sizeof(T) > m_buffer.size()) {
                throw std::out_of_range("[ByteBuffer] Read out of bounds");
            }
            T obj;
            std::memcpy(&obj, m_buffer.data() + m_readPos, sizeof(T));
            m_readPos += sizeof(T);
            return obj;
        }

        std::span<std::byte> GetSpan() {
            return m_buffer;
        }

        void Clear() {
            m_buffer.clear();
            m_readPos = 0;
        }
    };
} // JE