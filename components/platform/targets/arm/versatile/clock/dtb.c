/**
 * @file
 * @brief Supply the linked DTB to the board-specific normalization adapter.
 */
#include "targets/arm/versatile/clock/normalize.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Beginning of the linked original DTB.
 */
extern const lh_uint8_t cnor_versatile_dtb[];
/**
 * @brief Exclusive end of the linked DTB.
 */
extern const lh_uint8_t cnor_versatile_dtb_end[];

lh_bool_t
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description)
{
    lh_size_t size = (lh_uintptr_t)cnor_versatile_dtb_end - (lh_uintptr_t)cnor_versatile_dtb;
    return cnor_versatile_timer_from_dtb(description, cnor_versatile_dtb, size);
}
