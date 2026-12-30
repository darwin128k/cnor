/**
 * @file
 * @brief DB2010 timer and optional keypad cascade adapter for the portable IRQ mechanism.
 */
#ifndef CNOR_DB2010_IRQ_H
#define CNOR_DB2010_IRQ_H

#include "cnor/irq.h"
#include "cnor/irq/post.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Normalized local TIMER1 source identifier.
 */
#ifndef CNOR_DB2010_IRQ_TIMER
#    define CNOR_DB2010_IRQ_TIMER 0u

#endif /* CNOR_DB2010_IRQ_TIMER */
/**
 * @brief Normalized local keypad source identifier.
 */
#ifndef CNOR_DB2010_IRQ_KEYPAD
#    define CNOR_DB2010_IRQ_KEYPAD 1u

#endif /* CNOR_DB2010_IRQ_KEYPAD */
/**
 * @brief Number of supported normalized sources.
 */
#ifndef CNOR_DB2010_IRQ_SOURCES
#    define CNOR_DB2010_IRQ_SOURCES 2u

#endif /* CNOR_DB2010_IRQ_SOURCES */

/**
 * @brief Attach dispatcher and unmask only the timer's cascade.
 * @param[in,out] dispatcher Borrowed initialized dispatcher, live until detach.
 * @return true when attached with CPU IRQs still masked.
 */
cnor_bool_t
cnor_db2010_irq_attach(cnor_irq_dispatcher_t *dispatcher);

/**
 * @brief Enable or disable the optional tertiary keypad route.
 * The caller uses this only when the keypad resource is present,
 * CPU IRQs are masked and its portable dispatcher registration is installed.
 * @param[in,out] dispatcher The same attached dispatcher.
 * @param[in] enabled True to unmask the keypad, false to mask it.
 * @return true on a valid route change, false for invalid state.
 */
cnor_bool_t
cnor_db2010_irq_keypad_route(cnor_irq_dispatcher_t *dispatcher, cnor_bool_t enabled);

/**
 * @brief Mask all installed cascades and release the borrowed dispatcher.
 */
void
cnor_db2010_irq_detach(void);

/**
 * @brief Complete the delivered cascade in child then primary order.
 * @param[in,out] context Unused controller context.
 * @param[in] source Delivered normalized source.
 */
void
cnor_db2010_irq_complete(void *context, cnor_uint32_t source);

/**
 * @brief Attach a post-acknowledgment supervisor timer scheduling hook.
 * @param[in] hook Required callback.
 * @param[in,out] context Borrowed hook state.
 * @return true when attached; false when inactive or occupied.
 */
cnor_bool_t
cnor_db2010_irq_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Remove the post-acknowledgment hook while IRQs are masked.
 */
void
cnor_db2010_irq_post_detach(void);

#endif /* CNOR_DB2010_IRQ_H */
