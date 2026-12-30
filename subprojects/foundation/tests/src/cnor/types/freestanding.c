/**
 * @file
 * @brief Compile every primitive with compiler standard include paths disabled.
 */
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Exercise a freestanding signature and object pointer conversion.
 * @param[in] value Arbitrary exact-width integer.
 * @return true for a null pointer round trip and zero value.
 */
cnor_bool_t
cnor_types_freestanding_probe(cnor_uint64_t value)
{
    cnor_uintptr_t address = (cnor_uintptr_t)CNOR_NULL;
    cnor_size_t size = sizeof(cnor_int32_t);
    return value == 0 && (void *)address == CNOR_NULL && size * CNOR_CHAR_BITS == CNOR_INT32_BITS;
}
