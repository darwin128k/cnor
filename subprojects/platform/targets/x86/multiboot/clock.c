/**
 * @file
 * @brief Connect the IRQ source to the portable timer listener.
 */
#include "targets/x86/multiboot/clock.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/mask.h"
#include "adapters/hardware/x86/irq/register.h"
#include "adapters/hardware/x86/pit/pit.h"
#include "cnor/types/numeric.h"
#include "cnor/types/null.h"

/**
 * @brief Count one delivered timer event.
 * @param[in,out] context Live clock state.
 */
static void
tick(void *context)
{
    cnor_qemu_clock_t *clock = context;
    ++clock->ticks;
}

/**
 * @brief Forward the timer IRQ to the generic notification mechanism.
 * @param[in,out] context Live clock state.
 * @param[in] source Delivered interrupt source.
 */
static void
timer_irq(void *context, cnor_uint32_t source)
{
    cnor_qemu_clock_t *clock = context;
    if (source == CNOR_X86_PIT_IRQ)
    {
        (void)cnor_timer_notify(&clock->timer);
    }
}

cnor_status_t
cnor_qemu_clock_start(void *context, const cnor_boot_info_t *boot)
{
    (void)boot;
    cnor_qemu_clock_t *clock = context;
    clock->ticks = 0;
    clock->backend.program = cnor_x86_pit_program;
    clock->backend.stop = cnor_x86_pit_stop;
    clock->backend.context = CNOR_NULL;
    if (!cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_QEMU_CLOCK_SOURCES,
                       cnor_x86_pic_complete, CNOR_NULL) ||
        !cnor_irq_bind(&clock->dispatcher, CNOR_X86_PIT_IRQ, timer_irq, clock) ||
        !cnor_timer_init(&clock->timer, &clock->backend))
    {
        return CNOR_START_FAILED;
    }
    if (!cnor_x86_irq0_prepare())
    {
        return CNOR_START_FAILED;
    }
    cnor_x86_pic_prepare(&clock->dispatcher);
    if (!cnor_timer_start(&clock->timer, CNOR_QEMU_CLOCK_HZ, tick, clock))
    {
        cnor_x86_pic_detach();
        (void)cnor_irq_unbind(&clock->dispatcher, CNOR_X86_PIT_IRQ);
        return CNOR_START_FAILED;
    }
    return CNOR_OK;
}

void
cnor_qemu_clock_stop(void *context)
{
    cnor_qemu_clock_t *clock = context;
    cnor_timer_stop(&clock->timer);
    cnor_x86_pic_detach();
    (void)cnor_irq_unbind(&clock->dispatcher, CNOR_X86_PIT_IRQ);
}

void
cnor_qemu_clock_wait(cnor_qemu_clock_t *clock, cnor_uint32_t ticks)
{
    while (clock->ticks < ticks)
    {
        cnor_x86_irq_wait();
    }
}
