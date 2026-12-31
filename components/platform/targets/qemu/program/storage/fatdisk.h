/**
 * @file
 * @brief Test-only block provider for a lossless sparse FAT16 disk image.
 */
#ifndef CNOR_QEMU_PROGRAM_STORAGE_FATDISK_H
#define CNOR_QEMU_PROGRAM_STORAGE_FATDISK_H

#include "cnor/block.h"
#include "cnor/types/boolean.h"

/**
 * @brief Bind the independently formatted image without materializing zero sectors.
 * @param[out] disk Fresh block provider descriptor kept live during the test.
 * @return true for a consistent generated sparse image.
 */
cnor_bool_t
cnor_qemu_fatdisk_init(cnor_block_t *disk);

#endif /* CNOR_QEMU_PROGRAM_STORAGE_FATDISK_H */
