/**
 * @file
 * @brief PL190 interrupt controller backend.
 */
#ifndef CNOR_ARM_PL190_H
#define CNOR_ARM_PL190_H

#include "cnor/irq.h"
#include "cnor/irq/post.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief One native controller with one enabled source for the smoke target.
 */
struct cnor_pl190
{
    /**
     * @brief Native register base.
     */
    cnor_uintptr_t base;
    /**
     * @brief Selected native IRQ source index.
     */
    cnor_uint32_t source;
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
cnor_bool_t
cnor_pl190_attach(cnor_pl190_t *controller);

/**
 * @brief Mask all sources and remove the native controller reference.
 * @param[in,out] controller Attached controller state.
 */
void
cnor_pl190_detach(cnor_pl190_t *controller);

/**
 * @brief Query whether the selected enabled IRQ is currently asserted.
 * @param[in] controller Initialized native controller.
 * @return true when its selected source is pending.
 */
cnor_bool_t
cnor_pl190_pending(const cnor_pl190_t *controller);

/**
 * @brief Complete the selected controller interrupt after the handler.
 * @param[in,out] context Borrowed native controller state.
 * @param[in] source Controller-local source identifier.
 */
void
cnor_pl190_complete(void *context, cnor_uint32_t source);
/**
 * @brief Attach a post-acknowledgment hook with normal IRQs masked.
 * @param[in] hook Required post-delivery callback.
 * @param[in,out] context Borrowed callback state.
 * @return true when attached, false when inactive or occupied.
 */
cnor_bool_t
cnor_pl190_post_attach(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Detach the callback after all suspended invocations have terminated.
 */
void
cnor_pl190_post_detach(void);

#endif /* CNOR_ARM_PL190_H */
