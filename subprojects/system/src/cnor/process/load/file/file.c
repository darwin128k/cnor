/**
 * @file
 * @brief Compose optional VFS read with the independent ELF32 loader.
 */
#include "cnor/process/load/file.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_process_load_elf_file(cnor_process_pages_t *pages, cnor_vfs_file_t *file,
                           cnor_uint8_t *scratch, cnor_size_t capacity,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    cnor_uint64_t length;
    if (!pages || !scratch || !config || !image || !cnor_vfs_size(file, &length) || !length ||
        length > capacity || !cnor_vfs_seek(file, 0))
    {
        return CNOR_FALSE;
    }
    cnor_size_t read = 0;
    while (read < (cnor_size_t)length)
    {
        cnor_size_t actual;
        if (!cnor_vfs_read(file, scratch + read, (cnor_size_t)length - read, &actual) || !actual)
        {
            return CNOR_FALSE;
        }
        read += actual;
    }
    return cnor_process_load_elf32(pages, scratch, (cnor_size_t)length, config, image);
}
