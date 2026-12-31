/**
 * @file
 * @brief PL190 interrupt controller backend.
 */
#ifndef CNOR_ARM_PL190_H
#define CNOR_ARM_PL190_H

#include "cnor/irq.h"
#include "cnor/irq/post.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief One native controller: the scheduling timer and optional device sources.
 */
struct cnor_pl190
{
    /**
     * @brief Native register base.
     */
    lh_uaddr_t base;
    /**
     * @brief Native source index of the scheduling timer.
     */
    lh_u32_t source;
    /**
     * @brief Enabled sources, one bit each; owned by the adapter.
     */
    lh_u32_t routed;
    /**
     * @brief Borrowed portable dispatcher.
     */
    cnor_irq_dispatcher_t *dispatcher;
};
/**
 * @brief Alias for native controller state.
 */
typedef struct cnor_pl190 cnor_pl190_t;

/**
 * @brief Mask all sources, attach a dispatcher and enable the selected IRQ.
 * @param[in,out] controller Valid controller state.
 * @return true if attached, false for invalid or occupied state.
 *
 * Requires CPU IRQs masked until the device is ready.
 */
lh_bool_t
cnor_pl190_attach(cnor_pl190_t *controller);

/**
 * @brief Enable or disable a device source next to the scheduling timer.
 * @param[in,out] controller The attached controller, with the source bound.
 * @param[in] source Native source index other than the timer.
 * @param[in] enabled True to enable the source, false to disable it.
 * @return true on a route change, false for invalid or detached state.
 *
 * The caller masks CPU interrupts.
 */
lh_bool_t
cnor_pl190_route(cnor_pl190_t *controller, lh_u32_t source, lh_bool_t enabled);

/**
 * @brief Mask all sources and remove the native controller reference.
 * @param[in,out] controller Attached controller state.
 */
void
cnor_pl190_detach(cnor_pl190_t *controller);

/**
 * @brief Query whether the timer interrupt is currently asserted.
 * @param[in] controller Initialized native controller.
 * @return true when the timer source is pending.
 */
lh_bool_t
cnor_pl190_pending(const cnor_pl190_t *controller);

/**
 * @brief Complete an enabled controller interrupt after the handler.
 * @param[in,out] context Borrowed native controller state.
 * @param[in] source Controller-local source identifier.
 */
void
cnor_pl190_complete(void *context, lh_u32_t source);
/**
 * @brief Attach a hook run after an acknowledged timer interrupt, with IRQs masked.
 * @param[in] hook Required post-delivery callback.
 * @param[in,out] context Borrowed callback state.
 * @return true when attached, false when inactive or occupied.
 */
lh_bool_t
cnor_pl190_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Detach the callback after all suspended invocations have terminated.
 */
void
cnor_pl190_post_detach(void);

#endif /* CNOR_ARM_PL190_H */
