/**
 * @file
 * @brief Reuse the unchanged IRQ, timer and deadline components on ARM.
 */
#include "targets/arm/versatile/clock.h"
#include "targets/arm/versatile/layout.h"
#include "adapters/hardware/arm/interrupt/entry.h"

/**
 * @brief Observe the deadline reached by actual IRQ notifications.
 * @param[in,out] context Live clock state.
 * @param[in] now Logical deadline delivery time.
 */
static void
expire(void *context, uint64_t now)
{
    cnor_versatile_clock_t *clock = context;
    clock->failed = now != CNOR_VERSATILE_TIMER_TICKS;
    clock->expired = true;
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
        clock->failed = true;
    }
}

/**
 * @brief Clear the SP804 interrupt and deliver the portable timer event.
 * @param[in,out] context Live clock state.
 * @param[in] source Controller-local source identifier.
 */
static void
timer_irq(void *context, uint32_t source)
{
    cnor_versatile_clock_t *clock = context;
    if (source != CNOR_VERSATILE_TIMER_SOURCE || !cnor_sp804_acknowledge(&clock->device) ||
        !cnor_timer_notify(&clock->timer))
    {
        clock->failed = true;
    }
}

cnor_status_t
cnor_versatile_clock_start(void *context, const cnor_boot_info_t *boot)
{
    (void)boot;
    cnor_versatile_clock_t *clock = context;
    clock->expired = false;
    clock->failed = false;
    clock->controller.base = CNOR_VERSATILE_VIC_BASE;
    clock->controller.source = CNOR_VERSATILE_TIMER_SOURCE;
    clock->controller.dispatcher = &clock->dispatcher;
    clock->device.base = CNOR_VERSATILE_TIMER_BASE;
    clock->device.input_hz = CNOR_VERSATILE_TIMER_INPUT;
    clock->backend.program = cnor_sp804_program;
    clock->backend.stop = cnor_sp804_stop;
    clock->backend.context = &clock->device;
    if (!cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_PL190_SOURCES, cnor_pl190_complete,
                       &clock->controller) ||
        !cnor_irq_bind(&clock->dispatcher, CNOR_VERSATILE_TIMER_SOURCE, timer_irq, clock) ||
        !cnor_deadline_init(&clock->deadline, &clock->alarm, 1, 0) ||
        !cnor_deadline_schedule(&clock->deadline, CNOR_VERSATILE_TIMER_TICKS, expire, clock) ||
        !cnor_timer_init(&clock->timer, &clock->backend) || !cnor_pl190_attach(&clock->controller))
    {
        return CNOR_START_FAILED;
    }
    if (!cnor_timer_start(&clock->timer, CNOR_VERSATILE_TIMER_HZ, tick, clock))
    {
        cnor_pl190_detach(&clock->controller);
        return CNOR_START_FAILED;
    }
    return CNOR_OK;
}

void
cnor_versatile_clock_stop(void *context)
{
    cnor_versatile_clock_t *clock = context;
    cnor_timer_stop(&clock->timer);
    cnor_pl190_detach(&clock->controller);
    (void)cnor_irq_unbind(&clock->dispatcher, CNOR_VERSATILE_TIMER_SOURCE);
}

bool
cnor_versatile_clock_wait(cnor_versatile_clock_t *clock)
{
    /* Deliberately arrange an already-asserted IRQ while masked before WFI.
     * This is a startup test only; normal scheduler idle does not poll. */
    while (!cnor_pl190_pending(&clock->controller))
    {
    }
    for (size_t i = 0; !clock->deadline.now && i < CNOR_VERSATILE_PENDING_IDLE_LIMIT; ++i)
    {
        cnor_arm_irq_wait();
    }
    if (!clock->deadline.now || cnor_arm_irq_enabled())
    {
        cnor_arm_irq_disable();
        return false;
    }
    while (!clock->expired && !clock->failed)
    {
        cnor_arm_irq_wait();
    }
    return clock->expired && !clock->failed;
}
