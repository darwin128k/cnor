/**
 * @file
 * @brief Unclassified physical address interval.
 */
#ifndef CNOR_MEMORY_SPAN_H
#define CNOR_MEMORY_SPAN_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Half-open physical byte interval.
 */
struct cnor_memory_span
{
    /**
     * @brief Inclusive starting physical address in bytes.
     */
    lh_uint64_t base;
    /**
     * @brief Nonzero extent in bytes, excluding the end address.
     */
    lh_uint64_t size;
};
/**
 * @brief Alias for a physical span.
 */
typedef struct cnor_memory_span cnor_memory_span_t;

#endif /* CNOR_MEMORY_SPAN_H */
