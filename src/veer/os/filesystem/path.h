#pragma once

#include <veer/core/concepts.h>
#include <veer/core/core.h>
#include <veer/core/veer_system_allocator.h>
#include <veer/core/containers/string.h>

namespace veer::os::filesystem
{
    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR = veer::veer_system_allocator>
    class base_path
    {
        using string_t = containers::base_string<CHAR_TYPE, ALLOCATOR>;

    public:
        using value_type = CHAR_TYPE;
        using pointer = CHAR_TYPE*;
        using const_pointer = const CHAR_TYPE*;
        using reference = CHAR_TYPE&;
        using const_reference = const CHAR_TYPE&;
        using iterator = CHAR_TYPE*;
        using const_iterator = const CHAR_TYPE*;

    public:
        base_path();
        base_path(const CHAR_TYPE* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        base_path(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str);

        const_pointer c_str() const;
        const_iterator cbegin() const;
        const_iterator cend() const;
        size_t size() const;
        bool empty() const;
        size_t capacity() const;

        void clear();
        void destroy();

        base_path& operator/=(const CHAR_TYPE* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        base_path& operator/=(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str);


        base_path operator/(const CHAR_TYPE* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        base_path operator/(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str);

        void join(const CHAR_TYPE* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        void join(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str);

    public:
        static base_path s_cwd();
    private:
        string_t m_path_string;
    };

    using path = base_path<char>;
    using wpath = base_path<wchar_t>;
}

#include "path.hpp"