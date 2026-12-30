/**
 * @file
 * @brief Supply the linked DTB to the board-specific normalization adapter.
 */
#include "targets/arm/versatile/clock/normalize.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Beginning of the linked original DTB.
 */
extern const uint8_t cnor_versatile_dtb[];
/**
 * @brief Exclusive end of the linked DTB.
 */
extern const uint8_t cnor_versatile_dtb_end[];

bool
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description)
{
    size_t size = (uintptr_t)cnor_versatile_dtb_end - (uintptr_t)cnor_versatile_dtb;
    return cnor_versatile_timer_from_dtb(description, cnor_versatile_dtb, size);
}
