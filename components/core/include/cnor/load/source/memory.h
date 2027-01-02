/**
 * @file memory.h
 * @brief Optional complete image source over caller-owned readable memory.
 */
#ifndef CNOR_LOAD_SOURCE_MEMORY_H
#define CNOR_LOAD_SOURCE_MEMORY_H

#include "cnor/load/source.h"
#include "cnor/load/source/memory/entry.h"
#include "lh/core/bool.h"
#include "lh/core/size.h"

/**
 * @brief Stable read-only image catalog, with its source descriptor.
 * No storage is allocated or released. Use source with the generic read contract.
 * Do not move or copy the initialized catalog while its descriptor is in use.
 */
struct cnor_load_source_memory
{
    /**
     * @brief Source descriptor borrowing this catalog.
     */
    cnor_load_source_t source;
    /**
     * @brief Borrowed immutable image entries.
     */
    const cnor_load_source_memory_entry_t *entries;
    /**
     * @brief Number of entries.
     */
    lh_usize_t count;
};

/**
 * @typedef cnor_load_source_memory_t
 * @brief An initialized memory-backed source.
 */
typedef struct cnor_load_source_memory cnor_load_source_memory_t;

/**
 * @brief Initialize a source over a list of named memory images.
 * Names must be unique and case-sensitive. Entries, names and complete image
 * spans remain readable and unchanged while the catalog is in use.
 * They must be disjoint from the destination catalog, output count and writable
 * scratch. The adapter rejects overlapping image and scratch spans.
 * Only directly readable bytes are supported, not volatile I/O or indirect flash.
 * Caller supplies genuine accessible objects; numerical bounds do not prove access.
 * @param[out] memory Stable writable catalog, unchanged on failure.
 * @param[in] entries Borrowed immutable list, null only if count is zero.
 * @param[in] count Number of entries; zero represents an empty catalog.
 * @return true after validating all entries and installing the source.
 */
lh_bool_t
cnor_load_source_memory_init(cnor_load_source_memory_t *memory,
                             const cnor_load_source_memory_entry_t *entries, lh_usize_t count);

#endif /* CNOR_LOAD_SOURCE_MEMORY_H */
