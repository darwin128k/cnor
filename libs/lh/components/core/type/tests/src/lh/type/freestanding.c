/**
 * @file lh/type/freestanding.c
 * @brief Verify type properties as constant expressions without standard headers.
 */
#include "lh/type.h"

/**
 * @typedef char lh_type_check_signed_t[(LH_TYPE_IS_SIGNED(int) && !LH_TYPE_IS_SIGNED(unsigned int)) ? 1 : -1]
 * @brief The compiler must resolve signedness at translation time.
 */
typedef char
    lh_type_check_signed_t[(LH_TYPE_IS_SIGNED(int) && !LH_TYPE_IS_SIGNED(unsigned int)) ? 1 : -1];

/**
 * @typedef char lh_type_check_msb_t[(LH_TYPE_MSB(unsigned char) == (unsigned char)((unsigned char)-1 / 2u + 1u)) ? 1 : -1]
 * @brief The highest unsigned character bit is an integer constant expression.
 */
typedef char lh_type_check_msb_t
    [(LH_TYPE_MSB(unsigned char) == (unsigned char)((unsigned char)-1 / 2u + 1u)) ? 1 : -1];

/**
 * @brief Verify the native size calculation in a freestanding translation unit.
 * @return Bit width of a native object pointer.
 */
unsigned long
lh_type_freestanding_probe(void)
{
    return LH_TYPE_BITS(void *);
}
