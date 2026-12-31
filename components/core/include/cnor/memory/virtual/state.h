/**
 * @file
 * @brief Portable address-space state.
 */
#ifndef CNOR_MEMORY_VIRTUAL_STATE_H
#define CNOR_MEMORY_VIRTUAL_STATE_H

#include "cnor/memory/virtual/backend.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief One initialized address space backed by caller-selected operations.
 *
 * The caller serializes access and retains the backend and its context.
 */
struct cnor_virtual
{
    /**
     * @brief Power-of-two page size in bytes.
     */
    lh_u32_t page_size;
    /**
     * @brief Borrowed backend descriptor.
     */
    const cnor_virtual_backend_t *backend;
};
/**
 * @brief Alias for virtual address-space state.
 */
typedef struct cnor_virtual cnor_virtual_t;

#endif /* CNOR_MEMORY_VIRTUAL_STATE_H */
