#pragma once

#include "string.h"

#include <veer/core/core.h>
#include <veer/core/debug.h>
#include <veer/core/math/math.h>

namespace veer::containers
{
    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string()
    {
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(const CHAR_TYPE* _str)
        : base_string()
    {
        append(_str);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::~base_string()
    {
        destroy();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(const base_string<CHAR_TYPE, ALLOCATOR>& _other)
    {
        *this = _other;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator=(const base_string<CHAR_TYPE, ALLOCATOR>& _other)
    {
        if (this == &_other)
            return *this;

        clear(); // also resets m_size to 0

        if (m_capacity < _other.m_capacity)
            alloc(_other.m_capacity);

        // copy data
        insert(begin(), _other.cbegin(), _other.cend());

        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(base_string<CHAR_TYPE, ALLOCATOR>&& _other) noexcept
    {
        *this = std::move(_other);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator=(base_string<CHAR_TYPE, ALLOCATOR>&& _other) noexcept
    {
        // clean self
        destroy();

        // steal
        m_capacity = _other.m_capacity;
        m_size = _other.m_size;
        m_data = _other.m_data;

        // clean other
        _other.m_capacity = 0u;
        _other.m_size = 0u;
        _other.m_data = nullptr;

        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator=(const CHAR_TYPE* _other)
    {
        clear();
        append(_other);
        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator+=(const CHAR_TYPE* _other)
    {
        append(_other);
        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    CHAR_TYPE& base_string<CHAR_TYPE, ALLOCATOR>::back()
    {
        VEER_ASSERT(!empty(), "");
        const size_t last_index = size() - 1u;
        return m_data[last_index];
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    const CHAR_TYPE& base_string<CHAR_TYPE, ALLOCATOR>::back() const
    {
        VEER_ASSERT(!empty(), "");
        const size_t last_index = size() - 1u;
        return m_data[last_index];
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::push_back(const CHAR_TYPE& _val)
    {
        insert(end(), _val);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::pop_back()
    {
        if (empty())
            return;

        const size_t last_index = size() - 1;
        std::destroy_at(m_data + last_index);
        m_data[last_index] = T();
        m_size--;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(iterator _pos, const CHAR_TYPE& _elem)
    {
        const size_t index = _pos - begin();

        if (size() + 1 > capacity())
            grow(size() + 1);

        if (size() > 0u)
        {
            // move all elems after insert 'count' elems to the right
            for (size_t i = size() - 1; i >= index + 1; --i)
                m_data[i + 1] = std::move(m_data[i]);
        }

        // add new elem
        m_data[index] = _elem;
        m_size++;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <typename INPUT_ITERATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(iterator _pos, INPUT_ITERATOR _first, INPUT_ITERATOR _last)
    {
        const size_t index = _pos - begin();
        const size_t count = _last - _first;

        if (count == 0u)
            return;

        if (size() + count > capacity())
        {
            grow(size() + count);
            _pos = begin() + index;
        }

        if (size() > 0u)
        {
            // move all elems after insert 'count' elems to the right
            for (size_t i = size() - 1; i >= index + count; --i)
                m_data[i + count] = std::move(m_data[i]);
        }

        // add all new elems
        for (size_t i = index; i < index + count; ++i)
        {
            m_data[i] = static_cast<CHAR_TYPE>(*_first);
            _first++;
        }

        m_size = size() + count;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::append(const CHAR_TYPE* _str)
    {
        if (_str != nullptr)
            insert(end(), _str, _str + string_utils<CHAR_TYPE>::s_length(_str));
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    size_t base_string<CHAR_TYPE, ALLOCATOR>::erase(size_t _i)
    {
        VEER_ASSERT(_i < size(), "Index out of bounds");

        const size_t index = _i;
        std::destroy_at(m_data + index);

        for (size_t i = index; i < size() - 1; ++i)
        {
            m_data[i] = std::move(m_data[i + 1]);
            m_data[i + 1] = CHAR_TYPE();
        }

        m_size--;

        return index;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::erase(iterator _it)
    {
        VEER_ASSERT(_it >= begin() && _it < end() && size() != 0u, "Iterator out of bounds");
        VEER_ASSERT(_it != nullptr, "Iterator is invalid");

        return begin() + erase(_it - begin());
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::reserve(size_t _new_capacity)
    {
        if (_new_capacity != 0)
            alloc(_new_capacity);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::resize(size_t _new_size, const_reference _new_values /*= T()*/)
    {
        for (size_t i = _new_size; i < m_size; ++i)
            std::destroy_at(m_data + i);

        if (m_capacity < _new_size)
            alloc(_new_size);

        for (size_t i = m_size; i < _new_size; ++i)
            new (m_data + i) CHAR_TYPE(_new_values);

        m_size = _new_size;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::clear()
    {
        for (size_t i = 0; i < m_size; ++i)
        {
            std::destroy_at(m_data + i);
            m_data[i] = CHAR_TYPE();
        }

        m_size = 0u;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::destroy()
    {
        clear();

        if (m_data != nullptr)
            m_allocator.deallocate(m_data);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    int base_string<CHAR_TYPE, ALLOCATOR>::compare(const CHAR_TYPE* _str, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");
        return string_utils<CHAR_TYPE>::s_compare(m_data + _offset, _str);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    int base_string<CHAR_TYPE, ALLOCATOR>::compare(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset /*=0u*/) const
    {
        return compare(_str.c_str());
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(CHAR_TYPE _char, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");
        if (_offset >= size())
            return end();

        const size_t pos = string_utils<CHAR_TYPE>::s_find(m_data + _offset, _char) + _offset;
        if (pos >= size())
            return end();

        return begin() + pos;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(const CHAR_TYPE* _sub_str, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");

        const size_t pos = string_utils<CHAR_TYPE>::s_find(m_data + _offset, _sub_str) + _offset;
        if (pos >= size())
            return end();

        return begin() + pos;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset /*=0u*/) const
    {
        return find(_str.c_str(), _offset);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::replace(CHAR_TYPE _from, CHAR_TYPE _to, size_t _offset /*= 0u*/)
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");

        string_utils<CHAR_TYPE>::s_replace(m_data + _offset, _from, _to);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::grow(size_t _min_capacity_needed)
    {
        static constexpr size_t s_default_capacity = 8ull;
        size_t new_capacity = math::max(m_capacity, s_default_capacity);
        while (new_capacity < _min_capacity_needed)
            new_capacity *= 2;

        alloc(new_capacity);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::grow()
    {
        grow(m_capacity + 1);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::alloc(size_t _new_capacity)
    {
        VEER_ASSERT(_new_capacity > m_size, "base_string::alloc call with new_capacity (" << _new_capacity << ") smaller than size " << m_size << " !");
        // Always alloc one more than needed for '\0'
        const size_t new_capacity_with_null_char = _new_capacity + 1;
        CHAR_TYPE* new_data = static_cast<CHAR_TYPE*>(m_allocator.allocate(new_capacity_with_null_char * sizeof(CHAR_TYPE)));

        for (size_t i = 0; i < _new_capacity; ++i)
            new (new_data + i) CHAR_TYPE();

        if (m_data != nullptr)
        {
            for (size_t i = 0; i < m_size; ++i)
                new_data[i] = std::move(m_data[i]);

            m_allocator.deallocate(m_data);
        }

        m_data = new_data;
        m_capacity = _new_capacity;

        // fill everything else with '\0'
        for (size_t i = m_size; i < new_capacity_with_null_char; ++i)
            m_data[i] = CHAR_TYPE();
    }

    template <typename CHAR_TYPE>
    constexpr size_t string_utils<CHAR_TYPE>::s_length(const CHAR_TYPE* _str)
    {
        size_t i = 0u;
        while (_str[i] != CHAR_TYPE())
            ++i;
        return i;
    }

    template <typename CHAR_TYPE>
    constexpr int string_utils<CHAR_TYPE>::s_compare(const CHAR_TYPE* _a, const CHAR_TYPE* _b)
    {
        size_t i = 0u;
        while ((_a[i] != CHAR_TYPE()) && (_b[i] != CHAR_TYPE()))
        {
            if (_a[i] != _b[i])
                break;
            ++i;
        }
        return _a[i] - _b[i];
    }

    template <typename CHAR_TYPE>
    constexpr int string_utils<CHAR_TYPE>::s_compare_n(const CHAR_TYPE* _a, const CHAR_TYPE* _b, size_t _count)
    {
        size_t i = 0u;
        while ((_a[i] != CHAR_TYPE()) && (_b[i] != CHAR_TYPE()) && (i < _count))
        {
            if (_a[i] != _b[i])
                break;
            ++i;
        }
        return i < _count ? _a[i] - _b[i] : 0u;
    }

    template <typename CHAR_TYPE>
    constexpr bool string_utils<CHAR_TYPE>::s_contains(const CHAR_TYPE* _str, CHAR_TYPE _char)
    {
        return _str[s_find(_str, _char)] != CHAR_TYPE();
    }

    template <typename CHAR_TYPE>
    constexpr bool string_utils<CHAR_TYPE>::s_contains(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str)
    {
        return _str[s_find(_str, _sub_str)] != CHAR_TYPE();
    }

    template <typename CHAR_TYPE>
    constexpr size_t string_utils<CHAR_TYPE>::s_find(const CHAR_TYPE* _str, CHAR_TYPE _char)
    {
        size_t i = 0u;
        while (_str[i] != CHAR_TYPE())
        {
            if (_str[i] == _char)
                return i;
            ++i;
        }
        return i;
    }

    template <typename CHAR_TYPE>
    constexpr size_t string_utils<CHAR_TYPE>::s_find(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str)
    {
        size_t sub_string_len = s_length(_sub_str);
        size_t i = 0u;
        while (_str[i] != CHAR_TYPE())
        {
            if(s_compare_n(_str + i, _sub_str, sub_string_len) == 0u)
                return i;
            ++i;
        }
        return i;
    }

    template <typename CHAR_TYPE>
    constexpr void string_utils<CHAR_TYPE>::s_replace(CHAR_TYPE* _str, CHAR_TYPE _from, CHAR_TYPE _to)
    {
        for(size_t i = 0u; _str[i] != CHAR_TYPE(); ++i)
        {
            if (_str[i] == _from)
                _str[i] = _to;
        }
    }
} // namespace veer::containers
