#pragma once

#include <veer/core/containers/resizable_array.h>
#include <veer/core/core.h>


#include <veer/os/filesystem/path.h>

namespace veer::os::filesystem
{
    // utility to memory map a file
    class mmap
    {
    public:
        mmap(const path& _file_path);
        ~mmap();

        template <typename T>
        containers::span<T> get() const
        {
            return containers::span<T>(static_cast<const T*>(m_memory_blob.data()), (m_memory_blob.size() / sizeof(T)) * sizeof(byte_t));
        }

    private:
        containers::resizable_array<byte_t> m_memory_blob;
    };
} // namespace veer::os::filesystem