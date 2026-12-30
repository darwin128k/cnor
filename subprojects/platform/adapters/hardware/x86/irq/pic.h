/**
 * @file
 * @brief i386 legacy 8259 controller adapter for the first timer experiment.
 */
#ifndef CNOR_X86_IRQ_PIC_H
#define CNOR_X86_IRQ_PIC_H

#include "cnor/irq.h"
#include "cnor/irq/post.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install the IRQ0 gate in the prepared shared descriptor table.
 *
 * @return true when the gate is installed.
 * The caller enters with interrupts disabled. Only IRQ0 may be unmasked.
 */
cnor_bool_t
cnor_x86_irq0_prepare(void);

/**
 * @brief Native assembly IRQ0 gate entry; do not call as a C function.
 */
void
cnor_x86_irq0_entry(void);

/**
 * @brief Remap both PICs, mask all sources and attach a dispatcher.
 * @param[in,out] dispatcher Borrowed dispatcher, which must remain live.
 */
void
cnor_x86_pic_prepare(cnor_irq_dispatcher_t *dispatcher);

/**
 * @brief Complete the delivered IRQ0 on the master PIC.
 * @param[in,out] context Unused controller context.
 * @param[in] source Controller-local source; only IRQ0 is supported.
 */
void
cnor_x86_pic_complete(void *context, cnor_uint32_t source);

/**
 * @brief Release the dispatcher reference with IRQ0 masked.
 */
void
cnor_x86_pic_detach(void);

/**
 * @brief Attach an optional post-acknowledgment hook with IRQ delivery masked.
 * @param[in] hook Required post-delivery callback.
 * @param[in,out] context Borrowed hook state.
 * @return true when attached, false when the PIC is inactive or hook occupied.
 */
cnor_bool_t
cnor_x86_pic_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Remove the post-acknowledgment hook with delivery masked.
 *
 * No suspended invocation may be resumed after its borrowed context expires.
 */
void
cnor_x86_pic_post_detach(void);

/**
 * @brief Bridge the actual IRQ0 assembly entry to the portable dispatcher.
 * @return true when the source was delivered and acknowledged.
 */
cnor_bool_t
cnor_x86_irq0_dispatch(void);

/**
 * @brief Deliver and acknowledge a user-origin IRQ without a supervisor switch hook.
 * @return true when the source was delivered and acknowledged.
 */
cnor_bool_t
cnor_x86_irq0_dispatch_user(void);

#endif /* CNOR_X86_IRQ_PIC_H */
