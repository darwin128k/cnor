/**
 * @file
 * @brief Supply the linked DTB to the board-specific normalization adapter.
 */
#include "targets/arm/versatile/clock/normalize.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Beginning of the linked original DTB.
 */
extern const cnor_uint8_t cnor_versatile_dtb[];
/**
 * @brief Exclusive end of the linked DTB.
 */
extern const cnor_uint8_t cnor_versatile_dtb_end[];

cnor_bool_t
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description)
{
    cnor_size_t size = (cnor_uintptr_t)cnor_versatile_dtb_end - (cnor_uintptr_t)cnor_versatile_dtb;
    return cnor_versatile_timer_from_dtb(description, cnor_versatile_dtb, size);
}
