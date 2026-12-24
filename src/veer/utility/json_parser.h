#pragma once

#include <veer/core/core.h>
#include <veer/core/containers/span.h>
#include <veer/utility/json_object.h>

namespace veer::utility
{
    json_value json_parser(const containers::span<const byte_t> _binary_data);
}