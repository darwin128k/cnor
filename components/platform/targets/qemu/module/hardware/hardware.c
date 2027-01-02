/**
 * @file hardware.c
 * @brief Native timer and IRQ module lifetime proof on an exclusive board route.
 */
#include "targets/qemu/module/hardware.h"
#include "targets/qemu/module/contracts.h"
#include "cnor/module/irq.h"
#include "cnor/module/timer.h"
#include "cnor/irq.h"
#include "cnor/service.h"
#include "lh/core/null.h"

/**
 * @def CNOR_QEMU_MODULE_HARDWARE_TICKS
 * @brief Require repeated actual timer periods, not just one pending edge.
 */
#ifndef CNOR_QEMU_MODULE_HARDWARE_TICKS
#    define CNOR_QEMU_MODULE_HARDWARE_TICKS 3u
#endif /* CNOR_QEMU_MODULE_HARDWARE_TICKS */
/**
 * @def CNOR_QEMU_MODULE_HARDWARE_IDLE_LIMIT
 * @brief Maximum idle returns before the required IRQ deliveries.
 */
#ifndef CNOR_QEMU_MODULE_HARDWARE_IDLE_LIMIT
#    define CNOR_QEMU_MODULE_HARDWARE_IDLE_LIMIT 32u
#endif /* CNOR_QEMU_MODULE_HARDWARE_IDLE_LIMIT */

/**
 * @brief Record delivery to a resident handler after module IRQ removal.
 * @param[in,out] context Resident volatile counter.
 * @param[in] source Controller-local source.
 */
static void
resident_irq(void *context, lh_u32_t source)
{
    (void)source;
    ++*(volatile unsigned *)context;
}

/**
 * @brief Record timer notification after the managed listener is stopped.
 * @param[in,out] context Resident volatile counter.
 */
static void
resident_tick(void *context)
{
    ++*(volatile unsigned *)context;
}

/**
 * @brief Await multiple returns from real hardware IRQ entry.
 * @param[in] hardware Exclusive live board route, IRQs masked.
 * @param[in] count Counter written only by the IRQ callback.
 * @param[in] initial Counter value before timer programming.
 * @return true if enough callbacks ran before the idle-return limit.
 */
static lh_bool_t
await_ticks(const cnor_qemu_module_hardware_t *hardware, const volatile unsigned *count,
            unsigned initial)
{
    for (unsigned i = 0; *count - initial < CNOR_QEMU_MODULE_HARDWARE_TICKS &&
                         i < CNOR_QEMU_MODULE_HARDWARE_IDLE_LIMIT;
         ++i)
    {
        hardware->idle();
    }
    return *count - initial >= CNOR_QEMU_MODULE_HARDWARE_TICKS;
}

lh_bool_t
cnor_qemu_module_hardware_probe(const cnor_qemu_module_hardware_t *hardware,
                                cnor_module_runtime_t *runtime,
                                const cnor_qemu_module_native_t *native,
                                cnor_qemu_module_work_t *work,
                                cnor_qemu_module_lifecycle_unload_fn_t unload)
{
    static cnor_module_irq_t irq;
    static cnor_module_timer_t timer;
    if (!hardware || !runtime || !native || !work || !unload || !hardware->dispatcher ||
        !hardware->timer || !hardware->idle || hardware->timer->active || irq.self || timer.self ||
        cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->irq) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->timer))
    {
        return lh_bool_false;
    }
    unsigned initial_irq = work->irqs;
    unsigned initial_tick = work->ticks;
    lh_bool_t ok =
        cnor_module_irq_bind(&irq, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, hardware->dispatcher,
                             hardware->source, work->irq, work) == CNOR_OK &&
        cnor_module_timer_start(&timer, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, hardware->timer,
                                hardware->frequency, work->timer, work) == CNOR_OK &&
        cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) == 2u && unload() &&
        await_ticks(hardware, &work->ticks, initial_tick) &&
        work->irqs - initial_irq == work->ticks - initial_tick &&
        work->source == hardware->source && unload();
    /* CPU delivery is masked, so stop the device before releasing the IRQ lease. */
    lh_bool_t stopped = cnor_module_timer_stop(&timer) == CNOR_OK;
    ok = ok && stopped &&
         cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) == 1u &&
         unload() && cnor_qemu_module_contains(native, (lh_uaddr_t)work->irq);
    lh_bool_t detached = stopped && cnor_module_irq_unbind(&irq) == CNOR_OK;
    if (!detached)
    {
        return lh_bool_false;
    }
    return ok && !cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID);
}

lh_bool_t
cnor_qemu_module_hardware_retired(const cnor_qemu_module_hardware_t *hardware,
                                  const cnor_qemu_module_work_t *work)
{
    static volatile unsigned resident_irqs;
    static volatile unsigned resident_ticks;
    if (!hardware || !work || work->irq || work->timer || hardware->timer->active)
    {
        return lh_bool_false;
    }
    /* After code pages are wiped, exercise the same hardware using resident callbacks. */
    unsigned initial_irq = work->irqs;
    unsigned initial_tick = work->ticks;
    resident_irqs = 0;
    resident_ticks = 0;
    lh_bool_t bound =
        cnor_irq_bind(hardware->dispatcher, hardware->source, resident_irq, (void *)&resident_irqs);
    lh_bool_t started = bound && cnor_timer_start(hardware->timer, hardware->frequency,
                                                  resident_tick, (void *)&resident_ticks);
    lh_bool_t delivered =
        started && await_ticks(hardware, &resident_ticks, 0) && resident_irqs == resident_ticks;
    if (started)
    {
        cnor_timer_stop(hardware->timer);
    }
    lh_bool_t cleared = !bound || cnor_irq_unbind_exact(hardware->dispatcher, hardware->source,
                                                        resident_irq, (const void *)&resident_irqs);
    return delivered && cleared && work->irqs == initial_irq && work->ticks == initial_tick;
}
