#pragma once

#include <veer/core/containers/span.h>

namespace veer::c_string_utils
{
    template <typename CHAR_TYPE>
    constexpr size_t length(const CHAR_TYPE* _str)
    {
        size_t i = 0u;
        while (_str[i] != CHAR_TYPE())
            ++i;
        return i;
    }

    template <typename CHAR_TYPE>
    constexpr int compare(const CHAR_TYPE* _a, const CHAR_TYPE* _b)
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
    constexpr int compare_n(const CHAR_TYPE* _a, const CHAR_TYPE* _b, size_t _count)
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
    constexpr size_t find(const CHAR_TYPE* _str, CHAR_TYPE _char)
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
    constexpr size_t find(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str)
    {
        size_t sub_string_len = length(_sub_str);
        size_t i = 0u;
        while (_str[i] != CHAR_TYPE())
        {
            if (compare_n(_str + i, _sub_str, sub_string_len) == 0u)
                return i;
            ++i;
        }
        return i;
    }

    template <typename CHAR_TYPE>
    constexpr bool contains(const CHAR_TYPE* _str, CHAR_TYPE _char)
    {
        return _str[find(_str, _char)] != CHAR_TYPE();
    }

    template <typename CHAR_TYPE>
    constexpr bool contains(const CHAR_TYPE* _str, const CHAR_TYPE* _sub_str)
    {
        return _str[find(_str, _sub_str)] != CHAR_TYPE();
    }
    template <typename CHAR_TYPE>
    constexpr void replace(CHAR_TYPE* _str, CHAR_TYPE _from, CHAR_TYPE _to)
    {
        for (size_t i = 0u; _str[i] != CHAR_TYPE(); ++i)
        {
            if (_str[i] == _from)
                _str[i] = _to;
        }
    }
} // namespace veer::c_string_utils