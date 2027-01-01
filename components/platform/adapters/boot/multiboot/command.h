/**
 * @file
 * @brief Command line in the Multiboot v1 information.
 */
#ifndef CNOR_MULTIBOOT_COMMAND_H
#define CNOR_MULTIBOOT_COMMAND_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Find the command line that the loader passed.
 *
 * It usually begins with the path of the image.
 * @param[in] information Readable information record of the loader.
 * @return Physical address of a text with a final zero byte, or zero if there is none.
 */
lh_u32_t
cnor_multiboot_command(const lh_u8_t *information);

#endif /* CNOR_MULTIBOOT_COMMAND_H */
