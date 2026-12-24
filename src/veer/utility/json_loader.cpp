#include "json_loader.h"

#include <veer/core/containers/span.h>
#include <veer/os/filesystem/path.h>
#include <veer/os/filesystem/file_blob.h>
#include <veer/utility/json_object.h>
#include <veer/utility/json_parser.h>

namespace veer::utility
{
    json_file_loader::json_file_loader(const os::filesystem::path<>& _path)
        : m_path(_path)
    { }

    json_value json_file_loader::load() const
    {
        os::filesystem::file_blob blob(m_path);
        return utility::json_parser(blob.get<byte_t>());
    }
}