/**
 * @file
 * @brief Reuse the unchanged IRQ, timer and deadline components on ARM.
 */
#include "targets/arm/versatile/clock.h"
#include "targets/arm/versatile/layout.h"
#include "targets/arm/versatile/clock/descriptor.h"
#include "adapters/hardware/arm/sp804/register.h"
#include "cnor/dev.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"

/**
 * @brief Observe the deadline reached by actual IRQ notifications.
 * @param[in,out] context Live clock state.
 * @param[in] now Logical deadline delivery time.
 */
static void
expire(void *context, lh_u64_t now)
{
    cnor_versatile_clock_t *clock = context;
    clock->failed = now != CNOR_VERSATILE_TIMER_TICKS;
    clock->expired = lh_bool_true;
}

/**
 * @brief Advance the deadline by one actual periodic timer notification.
 * @param[in,out] context Live clock state.
 */
static void
tick(void *context)
{
    cnor_versatile_clock_t *clock = context;
    if (!cnor_deadline_advance(&clock->deadline, 1u))
    {
        clock->failed = lh_bool_true;
    }
}

/**
 * @brief Clear the SP804 interrupt and deliver the portable timer event.
 * @param[in,out] context Live clock state.
 * @param[in] source Controller-local source identifier.
 */
static void
timer_irq(void *context, lh_u32_t source)
{
    cnor_versatile_clock_t *clock = context;
    if (source != clock->controller.source || !cnor_sp804_acknowledge(&clock->device) ||
        !cnor_timer_notify(&clock->timer))
    {
        clock->failed = lh_bool_true;
    }
}

/**
 * @brief Start the timer from its device resources and the board IRQ domain.
 * @param[in,out] context Caller-owned clock instance.
 * @param[in] device Validated compatible device description.
 * @return true on successful activation, otherwise no native attachment remains.
 */
static lh_bool_t
clock_probe(void *context, const cnor_dev_t *device)
{
    cnor_versatile_clock_t *clock = context;
    const cnor_dev_resource_t *reg =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_MMIO, "registers");
    const cnor_dev_resource_t *irq =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_IRQ, "interrupt");
    const cnor_dev_resource_t *input =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_CLOCK, "input");
    if (!clock || !reg || !irq || !input || !reg->value.range.base ||
        reg->value.range.base % sizeof(lh_u32_t) || reg->value.range.base > LH_UADDR_T_MAX ||
        reg->value.range.size < CNOR_SP804_MASKED_STATUS + sizeof(lh_u32_t) ||
        reg->value.range.size - 1u > LH_UADDR_T_MAX - reg->value.range.base ||
        irq->value.irq.controller != CNOR_VERSATILE_VIC_DOMAIN ||
        irq->value.irq.line >= CNOR_PL190_SOURCES || input->value.clock_hz > LH_U32_T_MAX ||
        input->value.clock_hz < CNOR_VERSATILE_TIMER_HZ ||
        input->value.clock_hz % CNOR_VERSATILE_TIMER_HZ)
    {
        return lh_bool_false;
    }
    clock->expired = lh_bool_false;
    clock->failed = lh_bool_false;
    clock->controller.base = CNOR_VERSATILE_VIC_BASE;
    clock->controller.source = irq->value.irq.line;
    clock->controller.dispatcher = &clock->dispatcher;
    clock->device.base = (lh_uaddr_t)reg->value.range.base;
    clock->device.input_hz = (lh_u32_t)input->value.clock_hz;
    clock->backend.program = cnor_sp804_program;
    clock->backend.stop = cnor_sp804_stop;
    clock->backend.context = &clock->device;
    if (!cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_PL190_SOURCES, cnor_pl190_complete,
                       &clock->controller) ||
        !cnor_irq_bind(&clock->dispatcher, clock->controller.source, timer_irq, clock) ||
        !cnor_deadline_init(&clock->deadline, &clock->alarm, 1, 0) ||
        !cnor_deadline_schedule(&clock->deadline, CNOR_VERSATILE_TIMER_TICKS, expire, clock) ||
        !cnor_timer_init(&clock->timer, &clock->backend) || !cnor_pl190_attach(&clock->controller))
    {
        return lh_bool_false;
    }
    if (!cnor_timer_start(&clock->timer, CNOR_VERSATILE_TIMER_HZ, tick, clock))
    {
        cnor_pl190_detach(&clock->controller);
        return lh_bool_false;
    }
    return lh_bool_true;
}

/**
 * @brief Quiesce the attached timer and controller.
 * @param[in,out] context Active clock instance with IRQ delivery masked.
 * @return true after removing all native references.
 */
static lh_bool_t
clock_remove(void *context)
{
    cnor_versatile_clock_t *clock = context;
    cnor_timer_stop(&clock->timer);
    cnor_pl190_detach(&clock->controller);
    (void)cnor_irq_unbind(&clock->dispatcher, clock->controller.source);
    return lh_bool_true;
}

/**
 * @brief Explicit timer driver descriptor for the selected board composition.
 */
static const cnor_dev_driver_t clock_driver = {"arm,sp804", clock_probe, clock_remove};

cnor_status_t
cnor_versatile_clock_start(void *context, const cnor_boot_info_t *boot)
{
    (void)boot;
    cnor_versatile_clock_t *clock = context;
    const cnor_dev_driver_t *drivers[] = {&clock_driver};
    clock->binding = (cnor_dev_binding_t){0};
    if (!cnor_versatile_timer_description(&clock->description))
    {
        return CNOR_START_FAILED;
    }
    return cnor_dev_bind(&clock->binding, &clock->description.device, drivers,
                         sizeof(drivers) / sizeof(drivers[0]), clock) == CNOR_DEV_BINDING_OK
               ? CNOR_OK
               : CNOR_START_FAILED;
}

void
cnor_versatile_clock_stop(void *context)
{
    cnor_versatile_clock_t *clock = context;
    (void)cnor_dev_unbind(&clock->binding);
}

lh_bool_t
cnor_versatile_clock_wait(cnor_versatile_clock_t *clock)
{
    /* Deliberately arrange an already-asserted IRQ while masked before WFI.
     * This is a startup test only; normal scheduler idle does not poll. */
    while (!cnor_pl190_pending(&clock->controller))
    {
    }
    for (lh_usize_t i = 0; !clock->deadline.now && i < CNOR_VERSATILE_PENDING_IDLE_LIMIT; ++i)
    {
        cnor_arm_irq_wait();
    }
    if (!clock->deadline.now || cnor_arm_irq_enabled())
    {
        cnor_arm_irq_disable();
        return lh_bool_false;
    }
    while (!clock->expired && !clock->failed)
    {
        cnor_arm_irq_wait();
    }
    return clock->expired && !clock->failed;
}
