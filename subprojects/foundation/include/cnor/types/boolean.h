/**
 * @file
 * @brief CNOR logical type and values.
 */
#ifndef CNOR_TYPES_BOOLEAN_H
#define CNOR_TYPES_BOOLEAN_H
/**
 * @brief C99 logical type, with scalar assignments normalized to zero or one.
 */
typedef _Bool cnor_bool_t;

/**
 * @brief False logical value.
 */
#ifndef CNOR_FALSE
#    define CNOR_FALSE 0
#endif

/**
 * @brief True logical value.
 */
#ifndef CNOR_TRUE
#    define CNOR_TRUE 1
#endif

#if CNOR_FALSE != 0 || CNOR_TRUE != 1
#    error "CNOR logical values must be zero and one"
#endif
#endif
