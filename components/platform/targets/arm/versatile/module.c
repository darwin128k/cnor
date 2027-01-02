/**
 * @file
 * @brief Compose the Versatile/PB protected native module proof.
 */
#include "targets/arm/versatile/module.h"
#include "targets/qemu/module/paging/arm.h"
#include "targets/qemu/module/ram.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"
#include "targets/arm/versatile/layout.h"
#include "adapters/hardware/arm/interrupt/entry.h"

/**
 * @brief Acknowledge the native timer and notify its managed listener.
 * @param[in,out] context Exclusive stopped board clock reused by the probe.
 * @param[in] source Controller-local source.
 */
static void
complete(void *context, lh_u32_t source)
{
    cnor_versatile_clock_t *clock = context;
    if (source == clock->controller.source && cnor_sp804_acknowledge(&clock->device))
    {
        (void)cnor_timer_notify(&clock->timer);
    }
    cnor_pl190_complete(&clock->controller, source);
}

lh_bool_t
cnor_versatile_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout,
                            cnor_versatile_clock_t *clock)
{
    cnor_arm_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    if (!clock || clock->binding.driver || clock->timer.active || cnor_arm_irq_enabled())
    {
        return lh_bool_false;
    }
    lh_u32_t mmio[] = {clock->controller.base, clock->device.base};
    if (!cnor_qemu_module_arm_space(&native, &backend, &space, layout, mmio,
                                    sizeof(mmio) / sizeof(mmio[0])))
    {
        return lh_bool_false;
    }
    lh_bool_t ok =
        cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_PL190_SOURCES, complete, clock) &&
        cnor_pl190_attach(&clock->controller);
    if (ok)
    {
        cnor_qemu_module_hardware_t hardware = {&clock->dispatcher, &clock->timer,
                                                clock->controller.source, CNOR_VERSATILE_TIMER_HZ,
                                                cnor_arm_irq_wait};
        ok = cnor_qemu_module_ram_probe(boot, &space, &hardware);
        cnor_timer_stop(&clock->timer);
        cnor_pl190_detach(&clock->controller);
    }
    cnor_arm_paging_deactivate(&native);
    return ok;
}
