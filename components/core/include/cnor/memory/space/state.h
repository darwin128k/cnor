/**
 * @file
 * @brief Caller-owned address-space selection state.
 */
#ifndef CNOR_MEMORY_SPACE_STATE_H
#define CNOR_MEMORY_SPACE_STATE_H

#include "cnor/memory/space/select.h"

/**
 * @brief Serialized per-CPU active native space.
 */
struct cnor_space
{
    /**
     * @brief Borrowed native context currently selected, or NULL.
     */
    void *active;
    /**
     * @brief Required native state transition operation.
     */
    cnor_space_select_fn_t select;
};
/**
 * @brief Alias for one address-space selector.
 */
typedef struct cnor_space cnor_space_t;

#endif /* CNOR_MEMORY_SPACE_STATE_H */
