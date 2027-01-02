/**
 * @file
 * @brief Compose optional VFS read with the independent ELF32 loader.
 */
#include "cnor/sys/process/load/file.h"
#include "cnor/fs/vfs/read.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_sys_process_load_elf_file(cnor_process_pages_t *pages, cnor_fs_vfs_file_t *file,
                               lh_u8_t *scratch, lh_usize_t capacity,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    lh_usize_t length;
    if (!pages || !scratch || !config || !image ||
        cnor_fs_vfs_read_all(file, scratch, capacity, &length) != CNOR_FS_VFS_READ_OK)
    {
        return lh_bool_false;
    }
    return cnor_process_load_elf32(pages, scratch, length, config, image);
}
