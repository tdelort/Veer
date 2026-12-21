#include "file.h"

namespace veer::os::filesystem
{
    file::file(const path<>& _file_path, const char* _mode)
    {
        if(_file_path.empty() || _mode == nullptr)
        {
            VEER_LOG_ERROR("Invalid arguments");
            return;
        }

        errno_t err = fopen_s(&m_handle, _file_path.c_str(), _mode);
        if(err != 0u)
        {
            VEER_LOG_ERROR("Failed (" << err << ") to open path " << _file_path.c_str());
            return;
        }
    }

    file::~file()
    {
        close();
    }

    file::file(file&& _other) noexcept
    {
        *this = std::move(_other);
    }

    file& file::operator=(file&& _other) noexcept
    {
        close();
        m_handle = _other.m_handle;
        _other.m_handle = nullptr;

        return *this;
    }

    size_t file::read(byte_t* _buffer, size_t _byte_count)
    {
        return fread(_buffer, 1u, _byte_count, m_handle);
    }

    size_t file::write(const byte_t* _buffer, size_t _byte_count)
    {
        return fwrite(_buffer, 1u, _byte_count, m_handle);
    }

    file::state file::get_state()
    {
        if(m_handle == nullptr || ferror(m_handle))
            return state::error;

        if(feof(m_handle))
            return state::eof;

        return state::open;
    }

    void file::close()
    {
        if(m_handle)
        {
            fclose(m_handle);
        }
    }
};