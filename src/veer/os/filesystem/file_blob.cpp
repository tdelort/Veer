#include "file_blob.h"

#include <veer/core/containers/resizable_array.h>
#include <veer/core/core.h>
#include <veer/os/filesystem/path.h>

namespace veer::os::filesystem
{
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
#else
#error check API for other OS
#endif

    file_blob::file_blob(const path<>& _file_path)
    {
        // TODO this is a tmp implem, at one point I'll have to make some kind of OS agnostic read/write functions or streams or mmap
#if defined(VEER_OS_WINDOWS)
        // HANDLE file_handle = windows::s_create_file(_file_path.c_str(), )
#else
#error handle other OS
#endif

    }
} // namespace veer::os::filesystem