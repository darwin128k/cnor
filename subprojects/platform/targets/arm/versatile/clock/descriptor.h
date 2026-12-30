/**
 * @file
 * @brief Static Versatile/PB timer description and controller identity.
 */
#ifndef CNOR_VERSATILE_CLOCK_DESCRIPTOR_H
#define CNOR_VERSATILE_CLOCK_DESCRIPTOR_H

#include "cnor/device/descriptor.h"
#include "cnor/types/boolean.h"

/**
 * @brief Board-assigned identity of the SP804 channel-zero device.
 */
#ifndef CNOR_VERSATILE_TIMER_DEVICE
#    define CNOR_VERSATILE_TIMER_DEVICE 1u

#endif /* CNOR_VERSATILE_TIMER_DEVICE */

/**
 * @brief Board-assigned PL190 interrupt domain identity.
 */
#ifndef CNOR_VERSATILE_VIC_DOMAIN
#    define CNOR_VERSATILE_VIC_DOMAIN 2u

#endif /* CNOR_VERSATILE_VIC_DOMAIN */

/**
 * @brief Device register range in bytes for channel zero.
 */
#ifndef CNOR_VERSATILE_TIMER_EXTENT
#    define CNOR_VERSATILE_TIMER_EXTENT 0x20u

#endif /* CNOR_VERSATILE_TIMER_EXTENT */

/**
 * @brief Maximum supported compatibility entries for the board timer.
 */
#ifndef CNOR_VERSATILE_TIMER_COMPATIBLES
#    define CNOR_VERSATILE_TIMER_COMPATIBLES 4u

#endif /* CNOR_VERSATILE_TIMER_COMPATIBLES */

/**
 * @brief Number of resources required by the timer binding.
 */
#ifndef CNOR_VERSATILE_TIMER_RESOURCES
#    define CNOR_VERSATILE_TIMER_RESOURCES 3u

#endif /* CNOR_VERSATILE_TIMER_RESOURCES */

#if CNOR_VERSATILE_TIMER_RESOURCES != 3u || CNOR_VERSATILE_TIMER_COMPATIBLES < 1u
#    error                                                                                         \
        "The board normalization contract requires exactly three resources and compatibility storage"

#endif /* CNOR_VERSATILE_TIMER_RESOURCES != 3u || CNOR_VERSATILE_TIMER_COMPATIBLES < 1u */

/**
 * @brief Caller-owned timer description, independent of how it was obtained.
 */
struct cnor_versatile_timer_description
{
    /**
     * @brief Normalized device supplied to the unchanged driver.
     */
    cnor_device_t device;
    /**
     * @brief Compatibility pointer storage for the DTB adapter.
     */
    const char *compatible[CNOR_VERSATILE_TIMER_COMPATIBLES];
    /**
     * @brief Named resource storage for the DTB adapter.
     */
    cnor_resource_t resources[CNOR_VERSATILE_TIMER_RESOURCES];
};
/**
 * @brief Alias for normalized timer description storage.
 */
typedef struct cnor_versatile_timer_description cnor_versatile_timer_description_t;

/**
 * @brief Construct the board timer descriptor using the selected source.
 * @param[out] description Stable writable storage for the lifetime of the binding.
 * @return true on successful description, false when the selected source is invalid.
 */
cnor_bool_t
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description);

#endif /* CNOR_VERSATILE_CLOCK_DESCRIPTOR_H */
