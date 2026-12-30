/**
 * @file
 * @brief Translate the supported Versatile/PB DTB binding into a device description.
 */
#ifndef CNOR_VERSATILE_CLOCK_NORMALIZE_H
#define CNOR_VERSATILE_CLOCK_NORMALIZE_H

#include "targets/arm/versatile/clock/descriptor.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Normalize the board timer and resolve its explicit PL190 phandle.
 * The blob must remain readable and unchanged during any subsequent binding.
 * @param[out] description Stable writable description storage.
 * @param[in] bytes Readable DTB bytes; board-authored hardware description.
 * @param[in] size Accessible blob size in bytes.
 * @return true on successful normalization, false on unsupported or malformed input.
 * The output is unusable on failure and may contain partial data.
 */
cnor_bool_t
cnor_versatile_timer_from_dtb(cnor_versatile_timer_description_t *description, const void *bytes,
                              cnor_size_t size);

#endif /* CNOR_VERSATILE_CLOCK_NORMALIZE_H */
