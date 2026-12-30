/**
 * @file
 * @brief Optional native test composition for executable loading through VFS.
 */
#ifndef CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H
#define CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H

#include "cnor/process/load.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load the separate ELF fixture from an independently prepared read-only FAT image.
 * @param[in,out] pages Empty target process page set.
 * @param[in] bytes Independently linked ELF fixture bytes.
 * @param[in] size File length.
 * @param[in] config Trusted loader configuration.
 * @param[out] image Output prepared process image.
 * @return true on successful file lookup and ELF loading.
 */
cnor_bool_t
cnor_qemu_program_fat_load(cnor_process_pages_t *pages, const cnor_uint8_t *bytes, cnor_size_t size,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image);

#endif /* CNOR_QEMU_PROGRAM_STORAGE_FATLOAD_H */
