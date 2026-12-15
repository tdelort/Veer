#pragma once

#include "path.h"

#include <veer/core/concepts.h>
#include <veer/core/containers/string.h>
#include <veer/core/debug.h>

namespace veer::os::filesystem
{
    template <typename CHAR_TYPE>
    struct path_char_traits
    {
    };

    template <>
    struct path_char_traits<char>
    {
#if defined(VEER_OS_WINDOWS)
        static constexpr char s_separator = '\\';
        static constexpr wchar_t s_convert_to_separator[] = {'/'};
        static constexpr char s_forbidden_chars[] = {'<', '>', ':', '\"', '|', '?', '*'};
#else
#error check path restriction for other OS
#endif
    };

    template <>
    struct path_char_traits<wchar_t>
    {
#if defined(VEER_OS_WINDOWS)
        static constexpr wchar_t s_separator = L'\\';
        static constexpr wchar_t s_convert_to_separator[] = {L'/'};
        static constexpr wchar_t s_forbidden_chars[] = {L'<', L'>', L':', L'\"', L'|', L'?', L'*'};
#else
#error check path restriction for other OS
#endif
    };

#if defined(VEER_OS_WINDOWS)
    namespace windows
    {
        template <typename T>
        static size_t s_get_cwd(size_t _size, T* _buffer);

        template <>
        size_t s_get_cwd(size_t _size, char* _buffer)
        {
            return GetCurrentDirectoryA(_size, _buffer);
        }

        template <>
        size_t s_get_cwd(size_t _size, wchar_t* _buffer)
        {
            return GetCurrentDirectoryW(_size, _buffer);
        }

        // That's it on windows, IF I ever need a char32_t version or whatever, I'll probably need to either jump of a bridge
        // or handle the conversion before calling the wchar_t version
    } // namespace windows
#else
#error check path API for other OS
#endif

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::base_path()
    {
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::base_path(const CHAR_TYPE* _c_str)
    {
        join(_c_str);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::base_path(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str)
    {
        join(_str);
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::const_pointer base_path<CHAR_TYPE, ALLOCATOR>::c_str() const
    {
        return m_path_string.c_str();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::const_iterator base_path<CHAR_TYPE, ALLOCATOR>::cbegin() const
    {
        return m_path_string.cbegin();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>::const_iterator base_path<CHAR_TYPE, ALLOCATOR>::cend() const
    {
        return m_path_string.cend();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    size_t base_path<CHAR_TYPE, ALLOCATOR>::size() const
    {
        return m_path_string.size();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    bool base_path<CHAR_TYPE, ALLOCATOR>::empty() const
    {
        return m_path_string.empty();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    size_t base_path<CHAR_TYPE, ALLOCATOR>::capacity() const
    {
        return m_path_string.capacity();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_path<CHAR_TYPE, ALLOCATOR>::clear()
    {
        return m_path_string.clear();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_path<CHAR_TYPE, ALLOCATOR>::destroy()
    {
        return m_path_string.destroy();
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>& base_path<CHAR_TYPE, ALLOCATOR>::operator/=(const CHAR_TYPE* _c_str)
    {
        this->join(_c_str);
        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR>& base_path<CHAR_TYPE, ALLOCATOR>::operator/=(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str)
    {
        this->join(_str);
        return *this;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR> base_path<CHAR_TYPE, ALLOCATOR>::operator/(const CHAR_TYPE* _c_str)
    {
        base_path<CHAR_TYPE, ALLOCATOR> result(*this);
        result /= _c_str;
        return result;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR> base_path<CHAR_TYPE, ALLOCATOR>::operator/(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str)
    {
        base_path<CHAR_TYPE, ALLOCATOR> result(*this);
        result /= _str;
        return result;
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    void base_path<CHAR_TYPE, ALLOCATOR>::join(const CHAR_TYPE* _c_str)
    {
        for (const CHAR_TYPE& forbidden_char : path_char_traits<CHAR_TYPE>::s_forbidden_chars)
        {
            if (containers::string_utils<CHAR_TYPE>::s_contains(_c_str, forbidden_char))
            {
                VEER_LOG_ERROR("Cannot join \"" << _c_str << "\" because it contains the forbidden char \'" << forbidden_char << "\'");
                return;
            }
        }

        const size_t prev_size = size();

        // if _c_str already stars with a separator or worse, a '/', this will be handled in the below sanity checks
        // the replace will change '/'s to separator, and then the multiple separators will be handled
        m_path_string.push_back(path_char_traits<CHAR_TYPE>::s_separator);
        m_path_string.append(_c_str);

        for (const CHAR_TYPE& to_convert : path_char_traits<CHAR_TYPE>::s_convert_to_separator)
        {
            m_path_string.replace(to_convert, path_char_traits<CHAR_TYPE>::s_separator, prev_size);
        }

#if !defined(VEER_OS_WINDOWS)
#error check path restriction for other OS
#endif // !defined(VEER_OS_WINDOWS)

        const CHAR_TYPE s_double_separator[] = {path_char_traits<CHAR_TYPE>::s_separator, path_char_traits<CHAR_TYPE>::s_separator, CHAR_TYPE()};

        typename string_t::iterator it = m_path_string.find(s_double_separator, 1u); // do not start at beginning because windows path can start by '\\'
        while (it != m_path_string.end())
        {
            // let's remove the first one and continue, that way if there was more than 2 way will remove them until only one is left
            it = m_path_string.erase(it);
            if(it == m_path_string.end())
                break;

            it = m_path_string.find(s_double_separator, it - m_path_string.begin());
        }
    }

    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    void base_path<CHAR_TYPE, ALLOCATOR>::join(const containers::base_string<CHAR_TYPE, OTHER_ALLOCATOR>& _str)
    {
        join(_str.c_str());
    }


    template <typename CHAR_TYPE, SystemAllocator ALLOCATOR>
    base_path<CHAR_TYPE, ALLOCATOR> base_path<CHAR_TYPE, ALLOCATOR>::s_cwd()
    {
#if defined(VEER_OS_WINDOWS)
        size_t required_buffer_length = windows::s_get_cwd<CHAR_TYPE>(0u, nullptr);

        base_path<CHAR_TYPE, ALLOCATOR> result;
        result.m_path_string.resize(required_buffer_length);
        windows::s_get_cwd<CHAR_TYPE>(required_buffer_length, result.m_path_string.str());
        // -1 is intentional. I don't quite care about the null char at the end
        result.m_path_string.resize(required_buffer_length - 1);

        return result;
#else // defined(VEER_OS_WINDOWS)
#error implem for other OS
#endif
    }
} // namespace veer::os::filesystem