#pragma once

#include <veer/core/core.h>
#include <veer/os/filesystem/path.h>

namespace veer::os::filesystem
{
    class file
    {
    public:
        enum state
        {
            open,
            error,
            eof,
        };

    public:
        file(const path<>& _file_path, const char* _mode);
        ~file();

        file(const file&) = delete;
        file& operator=(const file&) = delete;

        file(file&& _other) noexcept;

        file& operator=(file&& _other) noexcept;

        size_t read(byte_t* _buffer, size_t _byte_count);
        size_t write(const byte_t* _buffer, size_t _byte_count);

        state get_state();
    private:
        void close();

        FILE* m_handle{nullptr};
    };
}