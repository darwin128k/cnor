/**
 * @file
 * @brief Compose optional VFS read with the independent ELF32 loader.
 */
#include "cnor/sys/process/load/file.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_sys_process_load_elf_file(cnor_process_pages_t *pages, cnor_fs_vfs_file_t *file,
                               lh_u8_t *scratch, lh_usize_t capacity,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    lh_u64_t length;
    if (!pages || !scratch || !config || !image || !cnor_fs_vfs_size(file, &length) || !length ||
        length > capacity || !cnor_fs_vfs_seek(file, 0))
    {
        return lh_bool_false;
    }
    lh_usize_t read = 0;
    while (read < (lh_usize_t)length)
    {
        lh_usize_t actual;
        if (!cnor_fs_vfs_read(file, scratch + read, (lh_usize_t)length - read, &actual) || !actual)
        {
            return lh_bool_false;
        }
        read += actual;
    }
    return cnor_process_load_elf32(pages, scratch, (lh_usize_t)length, config, image);
}
