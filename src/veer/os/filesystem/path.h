#pragma once

#include <veer/core/concepts.h>
#include <veer/core/core.h>
#include <veer/core/veer_system_allocator.h>
#include <veer/core/containers/string.h>

namespace veer::os::filesystem
{
    template <SystemAllocator ALLOCATOR = veer::veer_system_allocator>
    class path
    {
#if defined(VEER_OS_WINDOWS)
        using char_t = wchar_t;
#else
#error Add other OS case
#endif 
        using string_t = containers::base_string<char_t, ALLOCATOR>;

    public:
        using value_type = char_t;
        using pointer = char_t*;
        using const_pointer = const char_t*;
        using reference = char_t&;
        using const_reference = const char_t&;
        using iterator = char_t*;
        using const_iterator = const char_t*;

    public:
        path();
        path(const char_t* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        path(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str);

        const_pointer c_str() const;
        const_iterator cbegin() const;
        const_iterator cend() const;
        size_t size() const;
        bool empty() const;
        size_t capacity() const;

        void clear();
        void destroy();

        path& operator/=(const char_t* _c_str);
        path& operator/=(const char* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        path& operator/=(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str);
        template<SystemAllocator OTHER_ALLOCATOR>
        path& operator/=(const containers::base_string<char, OTHER_ALLOCATOR>& _str);


        path operator/(const char_t* _c_str);
        path operator/(const char* _c_str);

        template<SystemAllocator OTHER_ALLOCATOR>
        path operator/(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str);
        template<SystemAllocator OTHER_ALLOCATOR>
        path operator/(const containers::base_string<char, OTHER_ALLOCATOR>& _str);

        template<SystemAllocator OTHER_ALLOCATOR>
        void join(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str);
        template<SystemAllocator OTHER_ALLOCATOR>
        void join(const containers::base_string<char, OTHER_ALLOCATOR>& _str);

        void join(const char_t* _c_str);
        void join(const char* _c_str);

    public:
        static path s_cwd();

    private:
        template<typename CHAR_TYPE>
        bool validate_input(const CHAR_TYPE* _c_str);
        void cleanup(size_t _start_pos);
    private:
        string_t m_path_string;
    };
}

#include "path.hpp"