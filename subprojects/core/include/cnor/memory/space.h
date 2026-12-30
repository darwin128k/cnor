/**
 * @file
 * @brief Optional address-space selection mechanism.
 */
#ifndef CNOR_MEMORY_SPACE_H
#define CNOR_MEMORY_SPACE_H

#include "cnor/memory/space/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a selector while the CPU uses flat addressing.
 * @param[out] space Writable selector.
 * @param[in] select Native transition operation.
 * @return true on valid input, false otherwise.
 */
cnor_bool_t
cnor_space_init(cnor_space_t *space, cnor_space_select_fn_t select);

/**
 * @brief Select an initialized independent address space or return to flat addressing.
 * @param[in,out] space Initialized selector, exclusively accessed.
 * @param[in,out] next Native context to borrow while selected, or NULL.
 * @return true after selection; false leaves the prior selection intact.
 *
 * Caller must keep both contexts and supervisor mappings live, and mask
 * interrupts throughout the transition. A repeated selection is a no-op.
 */
cnor_bool_t
cnor_space_select(cnor_space_t *space, void *next);

#endif /* CNOR_MEMORY_SPACE_H */
