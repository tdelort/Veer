#pragma once

#include <veer/core/resource.h>
#include <veer/core/resource_loader.h>
#include <veer/core/containers/span.h>

#include <veer/os/filesystem/path.h>
#include <veer/os/filesystem/file_blob.h>

#include <veer/utility/json_object.h>

namespace veer::utility
{
    using json_resource_t = typed_resource<json_value>;

    class json_file_loader : public typed_resource_loader<json_resource_t>
    {
        json_file_loader(const os::filesystem::path<>& _path);

    public:
        json_value load() const override;

    private:
        os::filesystem::path<> m_path;
    };

}