/**
 * @file
 * @brief Portable expression syntax to discard a value.
 */
#ifndef LH_COMPILER_ATTRIBUTE_UNUSED_H
#define LH_COMPILER_ATTRIBUTE_UNUSED_H

/**
 * @def LH_COMPILER_ATTRIBUTE_UNUSED(expr)
 * @brief Evaluate an expression once and discard its value.
 * @param[in] expr Expression whose result is intentionally unused.
 */
#ifndef LH_COMPILER_ATTRIBUTE_UNUSED
#    define LH_COMPILER_ATTRIBUTE_UNUSED(expr) ((void)(expr))

#endif /* LH_COMPILER_ATTRIBUTE_UNUSED */

#endif /* LH_COMPILER_ATTRIBUTE_UNUSED_H */
