/**
 * @file byte.h
 * @brief Width of a native C byte reported by the compiler.
 */
#ifndef LH_COMPILER_BYTE_H
#define LH_COMPILER_BYTE_H

/**
 * @def LH_COMPILER_BYTE_BITS
 * @brief Number of bits in a native unsigned character.
 *
 * A compiler without a known predefined value requires an explicit
 * ABI declaration from its build. This is not a pointer-width option.
 */
#ifndef LH_COMPILER_BYTE_BITS
#    ifdef __CHAR_BIT__
#        define LH_COMPILER_BYTE_BITS __CHAR_BIT__
#    elif defined(_MSC_VER)
#        define LH_COMPILER_BYTE_BITS 8u
#    else
#        error "LH requires the compiler byte width"

#    endif /* __CHAR_BIT__ */

#endif /* LH_COMPILER_BYTE_BITS */

#if LH_COMPILER_BYTE_BITS < 8u
#    error "A C byte must have at least eight bits"

#endif /* LH_COMPILER_BYTE_BITS < 8u */

#ifdef __CHAR_BIT__
#    if LH_COMPILER_BYTE_BITS != __CHAR_BIT__
#        error "LH compiler byte width disagrees with the target ABI"

#    endif /* LH_COMPILER_BYTE_BITS != __CHAR_BIT__ */

#elif defined(_MSC_VER)
#    if LH_COMPILER_BYTE_BITS != 8u
#        error "LH compiler byte width disagrees with the Microsoft C ABI"

#    endif /* LH_COMPILER_BYTE_BITS != 8u */

#endif /* __CHAR_BIT__ */

#endif /* LH_COMPILER_BYTE_H */
