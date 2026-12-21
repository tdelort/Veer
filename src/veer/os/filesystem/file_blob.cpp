#include "file_blob.h"

#include <veer/core/containers/resizable_array.h>
#include <veer/core/core.h>
#include <veer/os/filesystem/path.h>
#include <veer/os/filesystem/file.h>

namespace veer::os::filesystem
{
#if 0 // Actually, lets use fopen/fread/fclose instead of the windows bs
#if defined(VEER_OS_WINDOWS)
    namespace windows
    {
        template <typename T>
        static HANDLE s_create_file(const T* _path, uint32_t _desired_access, uint32_t _share_mode, uint32_t _creation_disposition, uint32_t _flags_and_attributes);

        template <>
        HANDLE s_create_file(const char* _path, uint32_t _desired_access, uint32_t _share_mode, uint32_t _creation_disposition, uint32_t _flags_and_attributes)
        {
            return CreateFileA(_path, _desired_access, _share_mode, nullptr, _creation_disposition, _flags_and_attributes, nullptr);
        }

        template <>
        HANDLE s_create_file(const wchar_t* _path, uint32_t _desired_access, uint32_t _share_mode, uint32_t _creation_disposition, uint32_t _flags_and_attributes)
        {
            return CreateFileW(_path, _desired_access, _share_mode, nullptr, _creation_disposition, _flags_and_attributes, nullptr);
        }

        // That's it on windows, IF I ever need a char32_t version or whatever, I'll probably need to either jump of a bridge
        // or handle the conversion before calling the wchar_t version
    } // namespace windows

    //HANDLE file_handle = windows::s_create_file(_file_path.c_str(), GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL);
#else
#error check API for other OS
#endif
#endif


    file_blob::file_blob(const path<>& _file_path)
    {
        // TODO this is a tmp implem, at one point I'll have to make some kind of OS agnostic read/write functions or streams or mmap
        file file(_file_path.c_str(), "rb");

        // Let's read all the file
        static constexpr size_t s_read_chunk = 1024u * 1024u;

        size_t final_size = 0u;
        while(file.get_state() == file::state::open)
        {
            const size_t position_in_buffer = m_memory_blob.size();
            m_memory_blob.resize(position_in_buffer + s_read_chunk);

            const size_t bytes_read = file.read(m_memory_blob.data() + position_in_buffer, s_read_chunk);
            final_size += bytes_read;
        }

        m_memory_blob.resize(final_size); // shrink down to the exact size
    }
} // namespace veer::os::filesystem