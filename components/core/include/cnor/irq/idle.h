/**
 * @file
 * @brief Native idle boundary for a serialized scheduler.
 */
#ifndef CNOR_IRQ_IDLE_H
#define CNOR_IRQ_IDLE_H

/**
 * @brief Wait for an interrupt without losing a pending wake.
 *
 * Enter and return with normal IRQ delivery masked. The backend may
 * return spuriously; the caller must recheck runnable state.
 */
typedef void (*cnor_irq_idle_fn_t)(void);

#endif /* CNOR_IRQ_IDLE_H */
