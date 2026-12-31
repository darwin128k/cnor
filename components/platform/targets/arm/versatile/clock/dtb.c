/**
 * @file
 * @brief Supply the linked DTB to the board-specific normalization adapter.
 */
#include "targets/arm/versatile/clock/normalize.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Beginning of the linked original DTB.
 */
extern const lh_u8_t cnor_versatile_dtb[];
/**
 * @brief Exclusive end of the linked DTB.
 */
extern const lh_u8_t cnor_versatile_dtb_end[];

lh_bool_t
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description)
{
    lh_usize_t size = (lh_uaddr_t)cnor_versatile_dtb_end - (lh_uaddr_t)cnor_versatile_dtb;
    return cnor_versatile_timer_from_dtb(description, cnor_versatile_dtb, size);
}
