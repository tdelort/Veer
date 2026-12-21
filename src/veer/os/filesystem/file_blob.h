#pragma once

#include <veer/core/containers/resizable_array.h>
#include <veer/core/core.h>

#include <veer/os/filesystem/path.h>

namespace veer::os::filesystem
{
    // simple utility to load a file as a big blob (readonly)
    class file_blob
    {
    public:
        file_blob(const path<>& _file_path);

        template <typename T>
        containers::span<const T> get() const
        {
            return containers::span<const T>(static_cast<const T*>(m_memory_blob.data()), (m_memory_blob.size() / sizeof(T)) * sizeof(byte_t));
        }

    private:
        containers::resizable_array<byte_t> m_memory_blob;
    };
} // namespace veer::os::filesystem