#pragma once

#include "string.h"

#include <veer/core/core.h>
#include <veer/core/debug.h>
#include <veer/core/math/math.h>

namespace veer::containers
{
    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string()
    {
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(const CHAR_TYPE* _str)
        : base_string()
    {
        append(_str);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::~base_string()
    {
        destroy();
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(const base_string<CHAR_TYPE, ALLOCATOR>& _other)
    {
        *this = _other;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator=(const base_string<CHAR_TYPE, ALLOCATOR>& _other)
    {
        if (this == &_other)
            return *this;

        clear(); // also resets m_size to 0

        if (m_capacity < _other.m_capacity)
            alloc(_other.m_capacity);

        // copy data
        insert<CHAR_TYPE, ALLOCATOR>(begin(), _other.cbegin(), _other.cend());

        return *this;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::base_string(base_string<CHAR_TYPE, ALLOCATOR>&& _other) noexcept
    {
        *this = std::move(_other);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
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

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator=(const CHAR_TYPE* _other)
    {
        clear();
        append(_other);
        return *this;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>& base_string<CHAR_TYPE, ALLOCATOR>::operator+=(const CHAR_TYPE* _other)
    {
        append(_other);
        return *this;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    CHAR_TYPE& base_string<CHAR_TYPE, ALLOCATOR>::back()
    {
        VEER_ASSERT(!empty(), "");
        const size_t last_index = size() - 1u;
        return m_data[last_index];
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    const CHAR_TYPE& base_string<CHAR_TYPE, ALLOCATOR>::back() const
    {
        VEER_ASSERT(!empty(), "");
        const size_t last_index = size() - 1u;
        return m_data[last_index];
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::push_back(const CHAR_TYPE& _val)
    {
        insert(end(), _val);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::pop_back()
    {
        if (empty())
            return;

        const size_t last_index = size() - 1;
        std::destroy_at(m_data + last_index);
        m_data[last_index] = T();
        m_size--;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE, SystemAllocator OTHER_ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(
        iterator _pos,
        base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _first,
        base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _last
    )
    {
        insert(_pos, span<const OTHER_CHAR_TYPE>(_first, _last - _first));
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(iterator _pos, const OTHER_CHAR_TYPE* _c_str)
    {
        if (_c_str != nullptr)
            insert(_pos, span<const OTHER_CHAR_TYPE>(_c_str, c_string_utils::length<OTHER_CHAR_TYPE>(_c_str)));
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(iterator _pos, const OTHER_CHAR_TYPE& _elem)
    {
        insert(_pos, span<const OTHER_CHAR_TYPE>(_elem));
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE, SystemAllocator OTHER_ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::append(
        base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _first,
        base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _last
    )
    {
        insert(end(), _first, _last);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE>
    void base_string<CHAR_TYPE, ALLOCATOR>::append(const OTHER_CHAR_TYPE* _c_str)
    {
        if (_c_str != nullptr)
            insert(end(), _c_str);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <Character OTHER_CHAR_TYPE>
    void base_string<CHAR_TYPE, ALLOCATOR>::append(const OTHER_CHAR_TYPE& _elem)
    {
        insert(end(), _elem);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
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

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::erase(iterator _it)
    {
        VEER_ASSERT(_it >= begin() && _it < end() && size() != 0u, "Iterator out of bounds");
        VEER_ASSERT(_it != nullptr, "Iterator is invalid");

        return begin() + erase(_it - begin());
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::reserve(size_t _new_capacity)
    {
        if (_new_capacity != 0)
            alloc(_new_capacity);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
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

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::clear()
    {
        for (size_t i = 0; i < m_size; ++i)
        {
            std::destroy_at(m_data + i);
            m_data[i] = CHAR_TYPE();
        }

        m_size = 0u;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::destroy()
    {
        clear();

        if (m_data != nullptr)
            m_allocator.deallocate(m_data);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    int base_string<CHAR_TYPE, ALLOCATOR>::compare(const CHAR_TYPE* _str, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");
        return c_string_utils::compare<CHAR_TYPE>(m_data + _offset, _str);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    int base_string<CHAR_TYPE, ALLOCATOR>::compare(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset /*=0u*/) const
    {
        return compare(_str.c_str());
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(CHAR_TYPE _char, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");
        if (_offset >= size())
            return end();

        const size_t pos = c_string_utils::find<CHAR_TYPE>(m_data + _offset, _char) + _offset;
        if (pos >= size())
            return end();

        return begin() + pos;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(const CHAR_TYPE* _sub_str, size_t _offset /*=0u*/) const
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");

        const size_t pos = c_string_utils::find<CHAR_TYPE>(m_data + _offset, _sub_str) + _offset;
        if (pos >= size())
            return end();

        return begin() + pos;
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    base_string<CHAR_TYPE, ALLOCATOR>::iterator base_string<CHAR_TYPE, ALLOCATOR>::find(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset /*=0u*/) const
    {
        return find(_str.c_str(), _offset);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::replace(CHAR_TYPE _from, CHAR_TYPE _to, size_t _offset /*= 0u*/)
    {
        VEER_ASSERT(_offset < size(), "_offset outside of string, will cause out of bounds access");

        c_string_utils::replace<CHAR_TYPE>(m_data + _offset, _from, _to);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    bool base_string<CHAR_TYPE, ALLOCATOR>::operator<(const base_string<CHAR_TYPE, ALLOCATOR>& _other) const
    {
        return (compare(_other.c_str()) < 0u);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    bool base_string<CHAR_TYPE, ALLOCATOR>::operator==(const base_string<CHAR_TYPE, ALLOCATOR>& _other) const
    {
        return (compare(_other.c_str()) == 0u);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::grow(size_t _min_capacity_needed)
    {
        static constexpr size_t s_default_capacity = 8ull;
        size_t new_capacity = math::max(m_capacity, s_default_capacity);
        while (new_capacity < _min_capacity_needed)
            new_capacity *= 2;

        alloc(new_capacity);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::grow()
    {
        grow(m_capacity + 1);
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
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

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(
        base_string<CHAR_TYPE, ALLOCATOR>::iterator _pos,
        span<const CHAR_TYPE> _source
    )
    {
        const size_t index = _pos - begin();
        const size_t count = _source.size();

        if (count == 0u)
            return;

        const size_t prev_size = size();
        resize(size() + count);

        if (prev_size > 0u)
        {
            // move all elems after insert 'count' elems to the right
            for (size_t i = prev_size - 1; i >= index + count; --i)
                m_data[i + count] = std::move(m_data[i]);
        }

        // add all new elems
        std::memcpy(m_data + index, _source.data(), count * sizeof(CHAR_TYPE));
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(
        base_string<CHAR_TYPE, ALLOCATOR>::iterator _pos,
        span<const char> _source
    )
        requires std::is_same_v<CHAR_TYPE, wchar_t>
    {
        const size_t index = _pos - begin();
        const size_t source_count = _source.size();

        if (source_count == 0u)
            return;

        size_t dest_count = 0u;
        mbstowcs_s(&dest_count, nullptr, 0u, _source.data(), source_count);

        const size_t prev_size = size();
        resize(size() + dest_count);

        if (prev_size > 0u)
        {
            // move all elems after insert 'count' elems to the right
            for (size_t i = prev_size - 1; i >= index + dest_count; --i)
                m_data[i + dest_count] = std::move(m_data[i]);
        }

        // std::memcpy(m_data + index, _source.data(), count * sizeof(CHAR_TYPE));
        size_t converted_chars_count = 0;
        mbstowcs_s(&converted_chars_count, m_data + index, dest_count + 1u, _source.data(), source_count);
        VEER_ASSERT(converted_chars_count == dest_count, "mbstowcs_s : expected number of chars converted is wrong");
    }

    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_string<CHAR_TYPE, ALLOCATOR>::insert(
        base_string<CHAR_TYPE, ALLOCATOR>::iterator _pos,
        span<const wchar_t> _source
    )
        requires std::is_same_v<CHAR_TYPE, char>
    {
        const size_t index = _pos - begin();
        const size_t source_count = _source.size();

        if (source_count == 0u)
            return;

        size_t dest_count = 0u;
        wcstombs_s(&dest_count, nullptr, 0u, _source.data(), source_count);

        const size_t prev_size = size();
        resize(size() + dest_count);

        if (prev_size > 0u)
        {
            // move all elems after insert 'count' elems to the right
            for (size_t i = prev_size - 1; i >= index + dest_count; --i)
                m_data[i + dest_count] = std::move(m_data[i]);
        }

        // std::memcpy(m_data + index, _source.data(), count * sizeof(CHAR_TYPE));
        size_t converted_chars_count = 0;
        wcstombs_s(&converted_chars_count, m_data + index, dest_count + 1u, _source.data(), source_count);
        VEER_ASSERT(converted_chars_count == dest_count, "wcstombs_s : expected number of chars converted is wrong");
    }
} // namespace veer::containers
