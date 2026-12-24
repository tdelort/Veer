#pragma once

#include <veer/core/c_string_utils.h>
#include <veer/core/concepts.h>
#include <veer/core/containers/span.h>
#include <veer/core/core.h>
#include <veer/core/debug.h>
#include <veer/core/math/math.h>
#include <veer/core/veer_system_allocator.h>

namespace veer::containers
{

    // not a specialization (using private inheritance) of resizable_array since I plan to implement short string
    // optimisation)
    template <Character CHAR_TYPE, SystemAllocator ALLOCATOR = veer::veer_system_allocator>
    class base_string
    {
    public:
        using value_type = CHAR_TYPE;
        using pointer = CHAR_TYPE*;
        using const_pointer = const CHAR_TYPE*;
        using reference = CHAR_TYPE&;
        using const_reference = const CHAR_TYPE&;
        using iterator = CHAR_TYPE*;
        using const_iterator = const CHAR_TYPE*;

    public:
        base_string();
        base_string(const CHAR_TYPE* _str);

        ~base_string();

        base_string(const base_string& _other);
        base_string& operator=(const base_string& _other);
        base_string(base_string&& _other) noexcept;
        base_string& operator=(base_string&& _other) noexcept;

        // getters / setters
        pointer str()
        {
            return m_data;
        }
        const_pointer c_str() const
        {
            return m_data;
        }

        iterator begin() const
        {
            return m_data;
        }
        const_iterator cbegin() const
        {
            return m_data;
        }

        iterator end() const
        {
            return m_data + size();
        }
        const_iterator cend() const
        {
            return m_data + size();
        }

        size_t size() const
        {
            return m_size;
        }
        bool empty() const
        {
            return size() == 0u;
        }
        size_t capacity() const
        {
            return m_capacity;
        }

        value_type& operator[](size_t _i)
        {
            return m_data[_i];
        }
        const value_type& operator[](size_t _i) const
        {
            return m_data[_i];
        }

        base_string& operator=(const CHAR_TYPE* _other);

        base_string& operator+=(const CHAR_TYPE* _other);

        reference back();
        const_reference back() const;

        // change size
        void push_back(const CHAR_TYPE& _val);
        void pop_back();

        template <Character OTHER_CHAR_TYPE>
        void insert(iterator _pos, const OTHER_CHAR_TYPE& _elem);
        template <Character OTHER_CHAR_TYPE>
        void insert(iterator _pos, const OTHER_CHAR_TYPE* _c_str);
        template <Character OTHER_CHAR_TYPE, SystemAllocator OTHER_ALLOCATOR>
        void insert(iterator _pos, base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _first, base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _last);

        template <Character OTHER_CHAR_TYPE>
        void append(const OTHER_CHAR_TYPE& _elem);
        template <Character OTHER_CHAR_TYPE>
        void append(const OTHER_CHAR_TYPE* _c_str);
        template <Character OTHER_CHAR_TYPE, SystemAllocator OTHER_ALLOCATOR>
        void append(base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _first, base_string<OTHER_CHAR_TYPE, OTHER_ALLOCATOR>::const_iterator _last);

        size_t erase(size_t _i);
        iterator erase(iterator _it);

        void reserve(size_t _new_capacity);
        void resize(size_t _new_size, const_reference _new_values = CHAR_TYPE());

        void clear();
        void destroy();

    public:
        int compare(const CHAR_TYPE* _str, size_t _offset = 0u) const;
        template <SystemAllocator OTHER_ALLOCATOR>
        int compare(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset = 0u) const;

        iterator find(CHAR_TYPE _char, size_t _offset = 0u) const;
        iterator find(const CHAR_TYPE* _sub_str, size_t _offset = 0u) const;
        template <SystemAllocator OTHER_ALLOCATOR>
        iterator find(const base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str, size_t _offset = 0u) const;

        void replace(CHAR_TYPE _from, CHAR_TYPE _to, size_t _offset = 0u);

        bool operator<(const base_string<CHAR_TYPE, ALLOCATOR>& _other) const;
        bool operator==(const base_string<CHAR_TYPE, ALLOCATOR>& _other) const;

    protected:
        void grow();
        void grow(size_t _min_capacity_needed);
        void alloc(size_t _new_capacity);

    private:
        void insert(
            iterator _pos,
            span<const CHAR_TYPE> _source
        );

        void insert(
            iterator _pos,
            span<const char> _source
        ) requires std::is_same_v<CHAR_TYPE, wchar_t>;

        void insert(
            iterator _pos,
            span<const wchar_t> _source
        ) requires std::is_same_v<CHAR_TYPE, char>;

    private:
        size_t m_size{0u};
        size_t m_capacity{0u};
        CHAR_TYPE* m_data{nullptr};

        ALLOCATOR m_allocator{};
    };

    using string = base_string<char>;

    using wstring = base_string<wchar_t>;
} // namespace veer::containers

#include "string.hpp"
