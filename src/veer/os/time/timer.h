#pragma once

#include <veer/os/time/timestamp.h>

namespace veer::os::time
{
    struct timer
    {
        duration get()
        {
            return timestamp::now() - m_start;
        }

    private:
        timestamp m_start{timestamp::now()};
    };
} // namespace veer