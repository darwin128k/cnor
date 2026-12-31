/**
 * @file
 * @brief i386 legacy 8259 controller adapter for the timer and the first serial port.
 */
#ifndef CNOR_X86_IRQ_PIC_H
#define CNOR_X86_IRQ_PIC_H

#include "cnor/irq.h"
#include "cnor/irq/post.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Install the timer and serial gates in the prepared shared descriptor table.
 *
 * @return true when both gates are installed.
 * The caller enters with interrupts disabled. No other source may be unmasked.
 */
lh_bool_t
cnor_x86_irq_prepare(void);

/**
 * @brief Native assembly gate entry of the timer; do not call as a C function.
 */
void
cnor_x86_irq_timer_entry(void);

/**
 * @brief Native assembly gate entry of the serial port; do not call as a C function.
 */
void
cnor_x86_irq_serial_entry(void);

/**
 * @brief Remap both PICs, mask all sources and attach a dispatcher.
 * @param[in,out] dispatcher Borrowed dispatcher, which must remain live.
 */
void
cnor_x86_pic_prepare(cnor_irq_dispatcher_t *dispatcher);

/**
 * @brief Unmask or mask the serial source next to the timer.
 * @param[in] dispatcher The same attached dispatcher, with the source bound.
 * @param[in] enabled True to unmask the source, false to mask it.
 * @return true on a route change, false for another dispatcher.
 *
 * The caller masks CPU interrupts. The timer programs its own route.
 */
lh_bool_t
cnor_x86_pic_serial_route(const cnor_irq_dispatcher_t *dispatcher, lh_bool_t enabled);

/**
 * @brief Complete a delivered timer or serial interrupt on the master PIC.
 * @param[in,out] context Unused controller context.
 * @param[in] source Controller-local source; others are ignored.
 */
void
cnor_x86_pic_complete(void *context, lh_u32_t source);

/**
 * @brief Release the dispatcher reference with every source masked.
 */
void
cnor_x86_pic_detach(void);

/**
 * @brief Attach an optional hook run after an acknowledged timer interrupt.
 * @param[in] hook Required post-delivery callback.
 * @param[in,out] context Borrowed hook state.
 * @return true when attached, false when the PIC is inactive or hook occupied.
 *
 * Call with IRQ delivery masked. A serial interrupt does not run the hook.
 */
lh_bool_t
cnor_x86_pic_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Remove the post-acknowledgment hook with delivery masked.
 *
 * No suspended invocation may be resumed after its borrowed context expires.
 */
void
cnor_x86_pic_post_detach(void);

/**
 * @brief Bridge an assembly entry to the portable dispatcher.
 * @param[in] source Controller-local source of the entry.
 * @return true when the source was delivered and acknowledged.
 */
lh_bool_t
cnor_x86_irq_dispatch(lh_u32_t source);

/**
 * @brief Deliver and acknowledge a user-origin IRQ without a supervisor switch hook.
 * @param[in] source Controller-local source of the entry.
 * @return true for a delivered timer interrupt; the serial source is acknowledged
 * without consuming a scheduling quantum.
 */
lh_bool_t
cnor_x86_irq_dispatch_user(lh_u32_t source);

#endif /* CNOR_X86_IRQ_PIC_H */
