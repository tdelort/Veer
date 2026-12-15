#pragma once

#include <veer/core/concepts.h>
#include <veer/core/core.h>
#include <veer/core/containers/span.h>
#include <veer/core/veer_system_allocator.h>

namespace veer::containers
{
    // not a specialization (using private inheritance) of resizable_array since I plan to implement short string
    // optimisation)
    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR = veer::veer_system_allocator>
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

        void insert(iterator _pos, const CHAR_TYPE& _elem);
        template <typename INPUT_ITERATOR>
        void insert(iterator _pos, INPUT_ITERATOR _first, INPUT_ITERATOR _last);

        void append(const CHAR_TYPE* _str);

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

    protected:
        void grow();
        void grow(size_t _min_capacity_needed);
        void alloc(size_t _new_capacity);
    
    private:
        size_t m_size{0u};
        size_t m_capacity{0u};
        CHAR_TYPE* m_data{nullptr};

        ALLOCATOR m_allocator{};
    };

    class string : public base_string<char>
    {
    public:
        using base_string::base_string;
    };

    class wstring : public base_string<wchar_t>
    {
    public:
        using base_string::base_string;

        wstring(base_string<char> _string)
        {
            grow(_string.size());
            size_t converted_chars_count = 0;
            mbstowcs_s(&converted_chars_count, str(), capacity() + 1u, _string.str(), _string.size());
            resize(converted_chars_count);
        }
    };

    template <typename CHAR_TYPE>
    struct string_utils
    {
        static constexpr size_t s_length(const CHAR_TYPE* _str);

        static constexpr int s_compare(const CHAR_TYPE* _a, const CHAR_TYPE* _b);
        static constexpr int s_compare_n(const CHAR_TYPE* _a, const CHAR_TYPE* _b, size_t _count);

        static constexpr bool s_contains(const CHAR_TYPE* _str, CHAR_TYPE _char);
        static constexpr bool s_contains(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str);

        static constexpr size_t s_find(const CHAR_TYPE* _str, CHAR_TYPE _char);
        static constexpr size_t s_find(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str);

        static constexpr void s_replace(CHAR_TYPE* _str, CHAR_TYPE _from, CHAR_TYPE _to);
    };
} // namespace veer::containers

#include "string.hpp"
