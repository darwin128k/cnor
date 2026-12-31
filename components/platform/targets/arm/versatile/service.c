/**
 * @file
 * @brief Exercise a small provider tree using the already matched native clock.
 */
#include "targets/arm/versatile/service.h"
#include "targets/arm/versatile/layout.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "cnor/service.h"
#include "cnor/time/source.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Board-provider identity in the probe registry.
 */
#ifndef CNOR_VERSATILE_BOARD_SERVICE
#    define CNOR_VERSATILE_BOARD_SERVICE 1u

#endif /* CNOR_VERSATILE_BOARD_SERVICE */

/**
 * @brief Timer service identity in the probe registry.
 */
#ifndef CNOR_VERSATILE_TIME_SERVICE
#    define CNOR_VERSATILE_TIME_SERVICE 2u

#endif /* CNOR_VERSATILE_TIME_SERVICE */

/**
 * @brief Read the current delivered logical tick while IRQs remain masked.
 * @param[in,out] context Active board clock.
 * @param[out] ticks Writable result.
 * @return true when the source is active and the read can be serialized.
 */
static cnor_bool_t
read_ticks(void *context, cnor_uint64_t *ticks)
{
    cnor_versatile_clock_t *clock = context;
    if (!clock || !ticks || !clock->timer.active || clock->failed || cnor_arm_irq_enabled())
    {
        return CNOR_FALSE;
    }
    *ticks = clock->deadline.now;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_versatile_service_probe(cnor_versatile_clock_t *clock)
{
    cnor_service_registry_t registry;
    const cnor_service_t *slots[2];
    cnor_service_lease_t lease = {0};
    cnor_time_source_t source = {CNOR_VERSATILE_TIMER_HZ, read_ticks, clock};
    cnor_service_capability_t capability = {CNOR_TIME_SOURCE_CONTRACT, CNOR_TIME_SOURCE_VERSION,
                                            &source};
    cnor_service_t root = {CNOR_VERSATILE_BOARD_SERVICE, 0, CNOR_NULL, 0, CNOR_NULL, 0};
    cnor_service_t timer = {CNOR_VERSATILE_TIME_SERVICE, root.id, CNOR_NULL, 0, &capability, 1};
    cnor_uint32_t child = 0;
    cnor_bool_t ok = cnor_service_init(&registry, slots, sizeof(slots) / sizeof(slots[0])) &&
                     cnor_service_publish(&registry, &root) == CNOR_SERVICE_OK &&
                     cnor_service_publish(&registry, &timer) == CNOR_SERVICE_OK &&
                     cnor_service_child(&registry, root.id, 0, &child) && child == timer.id &&
                     cnor_service_acquire(&registry, child, CNOR_TIME_SOURCE_CONTRACT,
                                          CNOR_TIME_SOURCE_VERSION, &lease) == CNOR_SERVICE_OK &&
                     cnor_service_withdraw(&registry, root.id) == CNOR_SERVICE_BUSY &&
                     cnor_service_withdraw(&registry, timer.id) == CNOR_SERVICE_BUSY;
    if (ok)
    {
        const cnor_time_source_t *typed = cnor_service_interface(&lease);
        cnor_uint64_t first = 0, after = 0;
        ok = typed && typed->frequency_hz == CNOR_VERSATILE_TIMER_HZ &&
             typed->read(typed->context, &first) && first >= CNOR_VERSATILE_TIMER_TICKS;
        if (ok)
        {
            cnor_arm_irq_wait();
            ok = typed->read(typed->context, &after) && after > first;
        }
    }
    if (!cnor_service_release(&lease))
    {
        return CNOR_FALSE;
    }
    return ok && !cnor_service_interface(&lease) &&
           cnor_service_withdraw(&registry, timer.id) == CNOR_SERVICE_OK &&
           cnor_service_withdraw(&registry, root.id) == CNOR_SERVICE_OK;
}
