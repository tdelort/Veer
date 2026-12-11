#pragma once

#include <veer/core/core.h>
#include <veer/core/containers/string.h>

namespace veer
{
    struct hr
    {
        hr(HRESULT _hr)
            : m_value(_hr)
        {
        }

        friend std::ostream& operator<<(std::ostream& os, const veer::hr& _hr)
        {
            char s_str[64] = {};
            sprintf_s(s_str, "0x%08X", static_cast<UINT>(_hr.m_value));
            return os << s_str;
        }

        bool succeeded() const
        {
            return SUCCEEDED(m_value);
        }

        HRESULT m_value;
    };

    // inline veer::containers::string HrToString(HRESULT hr)
    // {
    //     char s_str[64] = {};
    //     sprintf_s(s_str, "HRESULT of 0x%08X", static_cast<UINT>(hr));
    //     veer::containers::string output;
    //     output = s_str;
    //     return output;
    // }
} // namespace veer
