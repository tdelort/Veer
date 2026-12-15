#pragma once

#include <veer/core/resource.h>
#include <veer/core/resource_loader.h>
#include <veer/core/containers/span.h>

#include <veer/os/filesystem/path.h>
#include <veer/os/filesystem/mmap.h>

#include <veer/utility/json_object.h>

namespace veer::utility
{
    using json_object_resource_t = typed_resource<json_object>;

    class json_object_file_loader : public typed_resource_loader<json_object_resource_t>
    {
        json_object_file_loader(const os::filesystem::path& _path)
            : m_path(_path)
        { }

    public:
        virtual json_object load() override
        {
            os::filesystem::mmap mmap(m_path);
            containers::span<char> json_file_buffer = mmap.get<char>();
            return json_parser();
        }

    private:
        os::filesystem::path m_path;
    };
}