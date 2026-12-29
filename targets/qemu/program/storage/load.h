/**
 * @file
 * @brief Optional native test composition for executable loading through VFS.
 */
#ifndef CNOR_QEMU_PROGRAM_STORAGE_LOAD_H
#define CNOR_QEMU_PROGRAM_STORAGE_LOAD_H
#include "cnor/process/load.h"

/**
 * @brief Write the separate ELF fixture through a RAM-disk filesystem and load it via VFS.
 * @param[in,out] pages Empty target process page set.
 * @param[in] bytes Independently linked ELF fixture bytes.
 * @param[in] size File length.
 * @param[in] config Trusted loader configuration.
 * @param[out] image Output prepared process image.
 * @return true on successful file creation within its pre-provisioned extent and loading.
 */
bool
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const uint8_t *bytes, size_t size,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image);
#endif
