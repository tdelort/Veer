#pragma once

#include <veer/core/containers/stable_sorted_set.h>

namespace veer::containers
{
    template<typename KEY_TYPE, typename VALUE_TYPE>
    struct key_value_pair 
    {
        KEY_TYPE m_key;
        VALUE_TYPE m_value;

        bool operator<(const key_value_pair<KEY_TYPE, VALUE_TYPE>& _other) const
        {
            return m_key < _other.m_key;
        }
    };

    template<typename KEY_TYPE, typename VALUE_TYPE, SystemAllocator ALLOCATOR = veer::veer_system_allocator>
    class stable_sorted_map : public stable_sorted_set<key_value_pair<KEY_TYPE,VALUE_TYPE>, std::less<key_value_pair<KEY_TYPE,VALUE_TYPE>>, ALLOCATOR>
    {
    };
} // namespace veer::containers

#include "stable_sorted_set.hpp"