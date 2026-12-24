#pragma once

#include <veer/core/containers/span.h>
#include <veer/core/core.h>

namespace veer::containers
{
    template <typename T, size_t N>
    class static_array
    {
        using value_type = T;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;
        using iterator = T*;
        using const_iterator = const T*;

    public:
        pointer data()
        {
            return m_data;
        }

        const_pointer data() const
        {
            return m_data;
        }

        iterator begin()
        {
            return m_data;
        }

        const_iterator begin() const
        {
            return m_data;
        }

        const_iterator cbegin() const
        {
            return m_data;
        }

        iterator end()
        {
            return m_data + m_size;
        }

        const_iterator end() const
        {
            return m_data + m_size;
        }

        const_iterator cend() const
        {
            return m_data + m_size;
        }

        constexpr size_t size() const
        {
            return m_size;
        }

        constexpr reference operator[](size_t _i)
        {
            return m_data[_i];
        }
        constexpr const_reference operator[](size_t _i) const
        {
            return m_data[_i];
        }

        span<T> as_span()
        {
            return span<T>(data(), size());
        }

        span<const T> as_cspan() const
        {
            return span<const T>(data(), size());
        }

    public:
        // public so that it can be init using default ctors
        T m_data[N];

    private:
        static constexpr size_t m_size = N;
    };
} // namespace veer::containers

#include "static_array.hpp"