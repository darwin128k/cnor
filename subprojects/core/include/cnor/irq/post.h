/**
 * @file
 * @brief Post-acknowledgment interrupt hook.
 */
#ifndef CNOR_IRQ_POST_H
#define CNOR_IRQ_POST_H

/**
 * @brief Execute after the interrupt handler and controller acknowledgment return.
 * @param[in,out] context Borrowed post-delivery state.
 *
 * The native adapter guarantees that a suspendable frame is on the current
 * task stack and normal interrupt delivery is masked.
 */
typedef void (*cnor_irq_post_fn_t)(void *context);

#endif /* CNOR_IRQ_POST_H */
