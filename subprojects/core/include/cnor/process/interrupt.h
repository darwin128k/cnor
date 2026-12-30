/**
 * @file
 * @brief Optional policy for a delivered user-mode interrupt.
 */
#ifndef CNOR_PROCESS_INTERRUPT_H
#define CNOR_PROCESS_INTERRUPT_H
#include <stdbool.h>

/**
 * @brief Decide whether to suspend the interrupted user continuation.
 * @param[in,out] context Trusted borrowed policy state.
 * @return true to suspend, false to continue the interrupted instruction stream.
 *
 * Called after native acknowledged timer delivery with IRQs masked.
 */
typedef bool (*cnor_process_interrupt_fn_t)(void *context);
#endif
