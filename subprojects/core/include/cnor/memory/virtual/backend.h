/**
 * @file
 * @brief Replaceable address translation operations.
 */
#ifndef CNOR_MEMORY_VIRTUAL_BACKEND_H
#define CNOR_MEMORY_VIRTUAL_BACKEND_H

#include "cnor/memory/virtual/map.h"
#include "cnor/memory/virtual/unmap.h"
#include "cnor/memory/virtual/lookup.h"

/**
 * @brief Operations for one independently managed address space.
 *
 * Backend code handles hardware table formats and translation invalidation.
 */
struct cnor_virtual_backend
{
    /**
     * @brief Required map operation.
     */
    cnor_virtual_map_fn_t map;
    /**
     * @brief Required unmap operation.
     */
    cnor_virtual_unmap_fn_t unmap;
    /**
     * @brief Required lookup operation.
     */
    cnor_virtual_lookup_fn_t lookup;
    /**
     * @brief Borrowed backend state.
     */
    void *context;
};
/**
 * @brief Alias for virtual memory backend.
 */
typedef struct cnor_virtual_backend cnor_virtual_backend_t;

#endif /* CNOR_MEMORY_VIRTUAL_BACKEND_H */
