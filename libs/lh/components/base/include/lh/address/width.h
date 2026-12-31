/**
 * @file
 * @brief Expected and actual object-pointer width of the compiler ABI.
 */
#ifndef LH_ADDRESS_WIDTH_H
#define LH_ADDRESS_WIDTH_H

#include "lh/numeric/fixed/limits.h"

/**
 * @def LH_POINTER_BITS_AUTO
 * @brief No explicit pointer-width requirement; use the compiler ABI.
 */
#ifndef LH_POINTER_BITS_AUTO
#    define LH_POINTER_BITS_AUTO 0u
#endif /* LH_POINTER_BITS_AUTO */

#if LH_POINTER_BITS_AUTO != 0u
#    error "LH pointer auto selector must be zero"

#endif /* LH_POINTER_BITS_AUTO != 0u */

/**
 * @def LH_POINTER_BITS
 * @brief Object-pointer width in bits expected by the build.
 *
 * The automatic selector imposes no width constraint. A nonzero value
 * must match the compiler ABI; it never changes the representation of a pointer.
 */
#ifndef LH_POINTER_BITS
#    define LH_POINTER_BITS LH_POINTER_BITS_AUTO
#endif /* LH_POINTER_BITS */

/**
 * @def LH_POINTER_ACTUAL_BITS
 * @brief Actual object-pointer width in bits, a C constant expression.
 *
 * Unlike a preprocessor value, this expression uses sizeof.
 */
#ifndef LH_POINTER_ACTUAL_BITS
#    define LH_POINTER_ACTUAL_BITS (sizeof(void *) * LH_CHAR_BITS)
#endif /* LH_POINTER_ACTUAL_BITS */

/**
 * @typedef char lh_address_check_pointer_bits_t[(LH_POINTER_ACTUAL_BITS == sizeof(void *) * LH_CHAR_BITS && (LH_POINTER_BITS == LH_POINTER_BITS_AUTO || LH_POINTER_BITS == LH_POINTER_ACTUAL_BITS)) ? 1 : -1]
 * @brief Reject an expected width or reported actual width that disagrees with the compiler.
 */
typedef char
    lh_address_check_pointer_bits_t[(LH_POINTER_ACTUAL_BITS == sizeof(void *) * LH_CHAR_BITS &&
                                     (LH_POINTER_BITS == LH_POINTER_BITS_AUTO ||
                                      LH_POINTER_BITS == LH_POINTER_ACTUAL_BITS))
                                        ? 1
                                        : -1];

#endif /* LH_ADDRESS_WIDTH_H */
