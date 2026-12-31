/**
 * @file
 * @brief Optional bounded VFS-backed ELF32 process loader.
 */
#ifndef CNOR_SYS_PROCESS_LOAD_FILE_H
#define CNOR_SYS_PROCESS_LOAD_FILE_H

#include "cnor/process/load.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read an entire existing ELF file through VFS before using the existing loader.
 * The caller retains the file and keeps its contents stable throughout the operation.
 * @param[in,out] pages Empty initialized private page set with target space inactive.
 * @param[in,out] file Live readable file; remains open with changed cursor after reading.
 * @param[out] scratch Caller-owned executable buffer, readable until native load returns.
 * @param[in] capacity Accessible scratch bytes; bounds the file length.
 * @param[in] config Trusted existing ELF loader configuration.
 * @param[out] image Output prepared image, unchanged on failure.
 * @return true for complete valid ELF load; existing loader rollback semantics apply.
 */
lh_bool_t
cnor_sys_process_load_elf_file(cnor_process_pages_t *pages, cnor_fs_vfs_file_t *file,
                               lh_u8_t *scratch, lh_usize_t capacity,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image);

#endif /* CNOR_SYS_PROCESS_LOAD_FILE_H */
