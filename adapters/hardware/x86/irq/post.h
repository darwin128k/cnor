/**
 * @file
 * @brief Optional native hook after a completed IRQ delivery.
 */
#ifndef CNOR_X86_IRQ_POST_H
#define CNOR_X86_IRQ_POST_H

/**
 * @brief Execute after the IRQ handler and controller acknowledgment have returned.
 * @param[in,out] context Borrowed post-delivery state.
 *
 * Interrupts are masked; the hook may suspend this acknowledged native
 * IRQ frame and must eventually resume on the same stack.
 */
typedef void (*cnor_x86_irq_post_fn_t)(void *context);
#endif
