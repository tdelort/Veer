#pragma once

#include "path.h"

#include <veer/core/concepts.h>
#include <veer/core/containers/string.h>
#include <veer/core/debug.h>
#include <veer/core/math/math.h>

namespace veer::os::filesystem
{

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

        template <typename CHAR_TYPE>
        struct path_char_traits
        {
        };

        template <>
        struct path_char_traits<char>
        {
#if defined(VEER_OS_WINDOWS)
            static constexpr char s_separator = '\\';
            static constexpr char s_convert_to_separator[] = {'/'};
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

        // That's it on windows, IF I ever need a char32_t version or whatever, I'll probably need to either jump of a bridge
        // or handle the conversion before calling the wchar_t version
    } // namespace windows
#else
#error check path API for other OS
#endif

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>::path()
    {
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>::path(const char_t* _c_str)
    {
        join(_c_str);
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    path<ALLOCATOR>::path(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str)
    {
        join(_str);
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>::const_pointer path<ALLOCATOR>::c_str() const
    {
        return m_path_string.c_str();
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>::const_iterator path<ALLOCATOR>::cbegin() const
    {
        return m_path_string.cbegin();
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>::const_iterator path<ALLOCATOR>::cend() const
    {
        return m_path_string.cend();
    }

    template <SystemAllocator ALLOCATOR>
    size_t path<ALLOCATOR>::size() const
    {
        return m_path_string.size();
    }

    template <SystemAllocator ALLOCATOR>
    bool path<ALLOCATOR>::empty() const
    {
        return m_path_string.empty();
    }

    template <SystemAllocator ALLOCATOR>
    size_t path<ALLOCATOR>::capacity() const
    {
        return m_path_string.capacity();
    }

    template <SystemAllocator ALLOCATOR>
    void path<ALLOCATOR>::clear()
    {
        return m_path_string.clear();
    }

    template <SystemAllocator ALLOCATOR>
    void path<ALLOCATOR>::destroy()
    {
        return m_path_string.destroy();
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>& path<ALLOCATOR>::operator/=(const char_t* _c_str)
    {
        this->join(_c_str);
        return *this;
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR>& path<ALLOCATOR>::operator/=(const char* _c_str)
    {
        this->join(_c_str);
        return *this;
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    path<ALLOCATOR>& path<ALLOCATOR>::operator/=(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str)
    {
        this->join(_str);
        return *this;
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    path<ALLOCATOR>& path<ALLOCATOR>::operator/=(const containers::base_string<char, OTHER_ALLOCATOR>& _str)
    {
        this->join(_str);
        return *this;
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR> path<ALLOCATOR>::operator/(const char_t* _c_str)
    {
        path<ALLOCATOR> result(*this);
        result /= _c_str;
        return result;
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR> path<ALLOCATOR>::operator/(const char* _c_str)
    {
        path<ALLOCATOR> result(*this);
        result /= _c_str;
        return result;
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    path<ALLOCATOR> path<ALLOCATOR>::operator/(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str)
    {
        path<ALLOCATOR> result(*this);
        result /= _str;
        return result;
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    path<ALLOCATOR> path<ALLOCATOR>::operator/(const containers::base_string<char, OTHER_ALLOCATOR>& _str)
    {
        path<ALLOCATOR> result(*this);
        result /= _str;
        return result;
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    void path<ALLOCATOR>::join(const containers::base_string<char_t, OTHER_ALLOCATOR>& _str)
    {
        join(_str.c_str());
    }

    template <SystemAllocator ALLOCATOR>
    template <SystemAllocator OTHER_ALLOCATOR>
    void path<ALLOCATOR>::join(const containers::base_string<char, OTHER_ALLOCATOR>& _str)
    {
        join(_str.c_str());
    }

    template <SystemAllocator ALLOCATOR>
    void path<ALLOCATOR>::join(const char_t* _c_str)
    {
        if (!validate_input(_c_str))
            return;

        const size_t prev_size = m_path_string.size();

        m_path_string.push_back(windows::path_char_traits<wchar_t>::s_separator);
        m_path_string.append(_c_str);

        cleanup(prev_size);
    }

    template <SystemAllocator ALLOCATOR>
    void path<ALLOCATOR>::join(const char* _c_str)
    {
        if (!validate_input(_c_str))
            return;

        const size_t prev_size = m_path_string.size();

        m_path_string.push_back(windows::path_char_traits<wchar_t>::s_separator);

        m_path_string.append(_c_str);

        cleanup(prev_size);
    }

    template <SystemAllocator ALLOCATOR>
    template <typename CHAR_TYPE>
    bool path<ALLOCATOR>::validate_input(const CHAR_TYPE* _c_str)
    {
        for (const CHAR_TYPE& forbidden_char : windows::path_char_traits<CHAR_TYPE>::s_forbidden_chars)
        {
            if (c_string_utils::contains<CHAR_TYPE>(_c_str, forbidden_char))
            {
                // casting forbidden char here is ok because it contains only ASCII chars
                VEER_LOG_ERROR("Cannot join string to path because it contains the forbidden char \'" << (char)forbidden_char << "\'");
                return false;
            }
        }
        return true;
    }

    template <SystemAllocator ALLOCATOR>
    void path<ALLOCATOR>::cleanup(size_t _start_pos)
    {
        for (const char_t& to_convert : windows::path_char_traits<wchar_t>::s_convert_to_separator)
        {
            m_path_string.replace(to_convert, windows::path_char_traits<wchar_t>::s_separator, _start_pos);
        }

        const char_t s_double_separator[] = {windows::path_char_traits<wchar_t>::s_separator, windows::path_char_traits<wchar_t>::s_separator, char_t()};

#if !defined(VEER_OS_WINDOWS)
#error check if the \\ at the start is also valid on other OS
#endif // !defined(VEER_OS_WINDOWS)
       // do not start at beginning because windows path can start by '\\'
        typename string_t::iterator it = m_path_string.find(s_double_separator, math::max(1ull, _start_pos));
        while (it != m_path_string.end())
        {
            // let's remove the first one and continue, that way if there was more than 2 way will remove them until only one is left
            it = m_path_string.erase(it);
            if (it == m_path_string.end())
                break;

            it = m_path_string.find(s_double_separator, it - m_path_string.begin());
        }
    }

    template <SystemAllocator ALLOCATOR>
    path<ALLOCATOR> path<ALLOCATOR>::s_cwd()
    {
#if defined(VEER_OS_WINDOWS)
        size_t required_buffer_length = windows::s_get_cwd<char_t>(0u, nullptr);

        path<ALLOCATOR> result;
        result.m_path_string.resize(required_buffer_length);
        windows::s_get_cwd<char_t>(required_buffer_length, result.m_path_string.str());
        // -1 is intentional. I don't quite care about the null char at the end
        result.m_path_string.resize(required_buffer_length - 1);

        return result;
#else // defined(VEER_OS_WINDOWS)
#error implem for other OS
#endif
    }
} // namespace veer::os::filesystem