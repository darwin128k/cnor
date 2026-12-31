/**
 * @file
 * @brief Optional native test composition for executable loading through VFS.
 */
#ifndef CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H
#define CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H

#include "cnor/process/load.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Load the separate ELF fixture from an independently prepared read-only FAT image.
 * @param[in,out] pages Empty target process page set.
 * @param[in] bytes Independently linked ELF fixture bytes.
 * @param[in] size File length.
 * @param[in] config Trusted loader configuration.
 * @param[out] image Output prepared process image.
 * @return true on successful file lookup and ELF loading.
 */
lh_bool_t
cnor_qemu_program_fat_load(cnor_process_pages_t *pages, const lh_u8_t *bytes, lh_usize_t size,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image);

#endif /* CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H */
