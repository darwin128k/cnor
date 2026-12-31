/**
 * @file
 * @brief Optional native test composition for executable loading through VFS.
 */
#ifndef CNOR_QEMU_PROGRAM_STORAGE_LOAD_H
#define CNOR_QEMU_PROGRAM_STORAGE_LOAD_H

#include "cnor/process/load.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load the separately linked ELF through the selected optional filesystem.
 * @param[in,out] pages Empty target process page set.
 * @param[in] bytes Independently linked ELF fixture bytes.
 * @param[in] size File length.
 * @param[in] config Trusted loader configuration.
 * @param[out] image Output prepared process image.
 * @return true after successful file loading and teardown.
 */
cnor_bool_t
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const cnor_uint8_t *bytes,
                               cnor_size_t size, const cnor_process_load_config_t *config,
                               cnor_process_image_t *image);

#endif /* CNOR_QEMU_PROGRAM_STORAGE_LOAD_H */
