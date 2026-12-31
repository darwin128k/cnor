/**
 * @file
 * @brief LH logical type and values.
 */
#ifndef LH_TYPES_BOOLEAN_H
#define LH_TYPES_BOOLEAN_H

/**
 * @brief C99 logical type, with scalar assignments normalized to zero or one.
 */
typedef _Bool lh_bool_t;

/**
 * @brief False logical value.
 */
#ifndef LH_FALSE
#    define LH_FALSE 0

#endif /* LH_FALSE */

/**
 * @brief True logical value.
 */
#ifndef LH_TRUE
#    define LH_TRUE 1

#endif /* LH_TRUE */

#if LH_FALSE != 0 || LH_TRUE != 1
#    error "LH logical values must be zero and one"

#endif /* LH_FALSE != 0 || LH_TRUE != 1 */

#endif /* LH_TYPES_BOOLEAN_H */
