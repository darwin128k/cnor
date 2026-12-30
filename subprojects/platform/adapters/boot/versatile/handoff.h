/**
 * @file
 * @brief Normalize the explicitly configured direct-load Versatile/PB RAM layout.
 */
#ifndef CNOR_VERSATILE_HANDOFF_H
#define CNOR_VERSATILE_HANDOFF_H

#include "cnor/boot/info.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Required number of normalized direct-load memory ranges.
 */
#ifndef CNOR_VERSATILE_BOOT_RANGES
#    define CNOR_VERSATILE_BOOT_RANGES 2u

#endif /* CNOR_VERSATILE_BOOT_RANGES */

/**
 * @brief Construct a boot map from the known RAM size and reserved image extent.
 * @param[in] ram_size Configured RAM length from physical zero in bytes.
 * @param[in] image_end Exclusive end of reserved low memory and the linked image.
 * @param[out] ranges Writable array with at least two range slots.
 * @param[out] boot Writable normalized boot record, valid on success.
 * @return true for a valid bounded map, false otherwise.
 *
 * The direct ELF test deliberately does not parse a firmware-provided ATAG or FDT.
 */
cnor_bool_t
cnor_versatile_handoff(cnor_uint64_t ram_size, cnor_uint64_t image_end, cnor_memory_range_t *ranges,
                       cnor_boot_info_t *boot);

#endif /* CNOR_VERSATILE_HANDOFF_H */
