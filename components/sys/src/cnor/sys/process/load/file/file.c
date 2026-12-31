/**
 * @file
 * @brief Compose optional VFS read with the independent ELF32 loader.
 */
#include "cnor/sys/process/load/file.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_sys_process_load_elf_file(cnor_process_pages_t *pages, cnor_fs_vfs_file_t *file,
                               lh_uint8_t *scratch, lh_size_t capacity,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    lh_uint64_t length;
    if (!pages || !scratch || !config || !image || !cnor_fs_vfs_size(file, &length) || !length ||
        length > capacity || !cnor_fs_vfs_seek(file, 0))
    {
        return LH_FALSE;
    }
    lh_size_t read = 0;
    while (read < (lh_size_t)length)
    {
        lh_size_t actual;
        if (!cnor_fs_vfs_read(file, scratch + read, (lh_size_t)length - read, &actual) || !actual)
        {
            return LH_FALSE;
        }
        read += actual;
    }
    return cnor_process_load_elf32(pages, scratch, (lh_size_t)length, config, image);
}
