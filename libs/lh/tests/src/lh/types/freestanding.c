/**
 * @file
 * @brief Compile every primitive with compiler standard include paths disabled.
 */
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Exercise a freestanding signature and object pointer conversion.
 * @param[in] value Arbitrary exact-width integer.
 * @return true for a null pointer round trip and zero value.
 */
lh_bool_t
lh_types_freestanding_probe(lh_uint64_t value)
{
    lh_uintptr_t address = (lh_uintptr_t)LH_NULL;
    lh_size_t size = sizeof(lh_int32_t);
    return value == 0 && (void *)address == LH_NULL && size * LH_CHAR_BITS == LH_INT32_BITS;
}
