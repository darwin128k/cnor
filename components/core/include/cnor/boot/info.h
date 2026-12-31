/**
 * @file
 * @brief Normalized boot handoff.
 *
 * Native C handoff, not a serialized ABI. Data is borrowed until kernel shutdown.
 */

#ifndef CNOR_BOOT_INFO_H
#define CNOR_BOOT_INFO_H

#include "lh/config.h"
#include "lh/address/width.h"
#include "cnor/memory/range.h"
#include "cnor/boot/framebuffer.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Version accepted by this boot contract.
 */
#ifndef CNOR_BOOT_VERSION
#    define CNOR_BOOT_VERSION 1u
#endif /* CNOR_BOOT_VERSION */

/**
 * @brief Normalized boot handoff.
 * Native C handoff, not a serialized ABI. Data is borrowed until kernel shutdown.
 */
struct cnor_boot_info
{
    /**
     * @brief Boot contract version identifier.
     */
    lh_uint32_t version;
    /**
     * @brief Borrowed array of sorted, disjoint ranges.
     */
    const cnor_memory_range_t *memory;
    /**
     * @brief Number of ranges; must be nonzero.
     */
    lh_size_t memory_count;
    /**
     * @brief Borrowed optional descriptor; NULL means no display.
     */
    const cnor_framebuffer_t *framebuffer;
};
/**
 * @brief Alias for the named structure.
 */
typedef struct cnor_boot_info cnor_boot_info_t;

#endif /* CNOR_BOOT_INFO_H */
