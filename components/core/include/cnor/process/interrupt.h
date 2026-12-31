/**
 * @file
 * @brief Optional policy for a delivered user-mode interrupt.
 */
#ifndef CNOR_PROCESS_INTERRUPT_H
#define CNOR_PROCESS_INTERRUPT_H

#include "cnor/types/boolean.h"

/**
 * @brief Decide whether to suspend the interrupted user continuation.
 * @param[in,out] context Trusted borrowed policy state.
 * @return true to suspend, false to continue the interrupted instruction stream.
 *
 * Called after native acknowledged timer delivery with IRQs masked.
 */
typedef cnor_bool_t (*cnor_process_interrupt_fn_t)(void *context);

#endif /* CNOR_PROCESS_INTERRUPT_H */
