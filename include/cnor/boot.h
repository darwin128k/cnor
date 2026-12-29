/**
 * @file
 * @brief Boot handoff validation.
 *
 * Independent of bootloader and hardware.
 */

#ifndef CNOR_BOOT_H
#define CNOR_BOOT_H

#include <stdbool.h>
#include "cnor/boot/info.h"

/**
 * @brief Validate the normalized handoff.
 * @param[in] info Borrowed handoff; NULL is invalid. Non-null descriptor pointers must be readable.
 * @return true for valid ranges and optional framebuffer, false for invalid input.
 */
bool cnor_boot_validate(const cnor_boot_info_t *info);

#endif
