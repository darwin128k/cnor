/**
 * @file
 * @brief Compose optional VFS read with the independent ELF32 loader.
 */
#include "cnor/process/load/file.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool
cnor_process_load_elf_file(cnor_process_pages_t *pages, cnor_vfs_file_t *file, uint8_t *scratch,
                           size_t capacity, const cnor_process_load_config_t *config,
                           cnor_process_image_t *image)
{
    uint64_t length;
    if (!pages || !scratch || !config || !image || !cnor_vfs_size(file, &length) || !length ||
        length > capacity || !cnor_vfs_seek(file, 0))
    {
        return false;
    }
    size_t read = 0;
    while (read < (size_t)length)
    {
        size_t actual;
        if (!cnor_vfs_read(file, scratch + read, (size_t)length - read, &actual) || !actual)
        {
            return false;
        }
        read += actual;
    }
    return cnor_process_load_elf32(pages, scratch, (size_t)length, config, image);
}
