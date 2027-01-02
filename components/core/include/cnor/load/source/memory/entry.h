/**
 * @file entry.h
 * @brief Named immutable image stored in directly readable memory.
 */
#ifndef CNOR_LOAD_SOURCE_MEMORY_ENTRY_H
#define CNOR_LOAD_SOURCE_MEMORY_ENTRY_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief One complete image and its exact, case-sensitive locator.
 */
struct cnor_load_source_memory_entry
{
    /**
     * @brief Borrowed nonempty terminated name.
     */
    const char *locator;
    /**
     * @brief Borrowed immutable image bytes.
     */
    const lh_u8_t *bytes;
    /**
     * @brief Exact nonzero image length in bytes.
     */
    lh_usize_t size;
};

/**
 * @typedef cnor_load_source_memory_entry_t
 * @brief One named image in a memory source.
 */
typedef struct cnor_load_source_memory_entry cnor_load_source_memory_entry_t;

#endif /* CNOR_LOAD_SOURCE_MEMORY_ENTRY_H */
