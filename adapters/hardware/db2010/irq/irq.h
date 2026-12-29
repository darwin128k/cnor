/**
 * @file
 * @brief DB2010 TIMER1 cascade adapter for the portable IRQ mechanism.
 */
#ifndef CNOR_DB2010_IRQ_H
#define CNOR_DB2010_IRQ_H
#include "cnor/irq.h"
#include "cnor/irq/post.h"

/**
 * @brief Normalized local TIMER1 source identifier.
 */
#ifndef CNOR_DB2010_IRQ_TIMER
#    define CNOR_DB2010_IRQ_TIMER 0u
#endif
/**
 * @brief Number of supported sources in the first adapter.
 */
#ifndef CNOR_DB2010_IRQ_SOURCES
#    define CNOR_DB2010_IRQ_SOURCES 1u
#endif

/**
 * @brief Attach dispatcher and unmask only the timer's cascade.
 * @param[in,out] dispatcher Borrowed initialized dispatcher, live until detach.
 * @return true when attached with CPU IRQs still masked.
 */
bool
cnor_db2010_irq_attach(cnor_irq_dispatcher_t *dispatcher);

/**
 * @brief Mask the timer cascade and release the borrowed dispatcher.
 */
void
cnor_db2010_irq_detach(void);

/**
 * @brief Complete the delivered cascade in secondary then primary order.
 * @param[in,out] context Unused controller context.
 * @param[in] source Delivered normalized source.
 */
void
cnor_db2010_irq_complete(void *context, uint32_t source);

/**
 * @brief Attach a post-acknowledgment supervisor scheduling hook.
 * @param[in] hook Required callback.
 * @param[in,out] context Borrowed hook state.
 * @return true when attached; false when inactive or occupied.
 */
bool
cnor_db2010_irq_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Remove the post-acknowledgment hook while IRQs are masked.
 */
void
cnor_db2010_irq_post_detach(void);
#endif
