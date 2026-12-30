/**
 * @file
 * @brief Connect the unchanged CNOR timer and IRQ contracts to DB2010 TIMER1.
 */
#include "targets/arm/db2010/clock.h"
#include "targets/arm/db2010/layout.h"
#include "adapters/hardware/db2010/timer/timer.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Count an actual timer notification.
 * @param[in,out] context Live clock.
 */
static void
tick(void *context)
{
    cnor_db2010_clock_t *clock = context;
    ++clock->ticks;
}

/**
 * @brief Deliver the selected TIMER1 event before cascade acknowledgment.
 * @param[in,out] context Live clock.
 * @param[in] source Normalized controller source.
 */
static void
timer_irq(void *context, cnor_uint32_t source)
{
    cnor_db2010_clock_t *clock = context;
    if (source == CNOR_DB2010_IRQ_TIMER)
    {
        (void)cnor_timer_notify(&clock->timer);
    }
}

cnor_bool_t
cnor_db2010_clock_start(cnor_db2010_clock_t *clock)
{
    clock->ticks = 0;
    clock->backend.program = cnor_db2010_timer_program;
    clock->backend.stop = cnor_db2010_timer_stop;
    clock->backend.context = CNOR_NULL;
    if (!cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_DB2010_IRQ_SOURCES,
                       cnor_db2010_irq_complete, CNOR_NULL) ||
        !cnor_irq_bind(&clock->dispatcher, CNOR_DB2010_IRQ_TIMER, timer_irq, clock) ||
        !cnor_timer_init(&clock->timer, &clock->backend) ||
        !cnor_db2010_irq_attach(&clock->dispatcher))
    {
        return CNOR_FALSE;
    }
    if (!cnor_timer_start(&clock->timer, CNOR_DB2010_TIMER_HZ, tick, clock))
    {
        cnor_db2010_irq_detach();
        return CNOR_FALSE;
    }
    while (clock->ticks < CNOR_DB2010_TIMER_TICKS)
    {
        cnor_arm_irq_wait();
    }
    return !cnor_arm_irq_enabled();
}

void
cnor_db2010_clock_stop(cnor_db2010_clock_t *clock)
{
    cnor_timer_stop(&clock->timer);
    cnor_db2010_irq_detach();
    (void)cnor_irq_unbind(&clock->dispatcher, CNOR_DB2010_IRQ_TIMER);
}
