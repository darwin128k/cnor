/**
 * @file
 * @brief Compose an isolated x86 identity space for protected module execution.
 */
#include "targets/x86/multiboot/module.h"
#include "targets/qemu/module/ram.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/mask.h"

/**
 * @brief Inclusive linked kernel image address.
 */
extern lh_u8_t cnor_image_start[];
/**
 * @brief Exclusive linked kernel image address.
 */
extern lh_u8_t cnor_image_end[];
/**
 * @brief Exclusive native directory.
 */
extern lh_u32_t cnor_qemu_page_directory[];
/**
 * @brief Bounded native page table storage.
 */
extern lh_u32_t cnor_qemu_page_tables[];
/**
 * @brief Exclusive table storage end.
 */
extern lh_u32_t cnor_qemu_page_tables_end[];

/**
 * @brief Complete the native timer IRQ after the managed module handler.
 * @param[in,out] context Exclusive stopped board clock reused by the probe.
 * @param[in] source Controller-local source.
 */
static void
complete(void *context, lh_u32_t source)
{
    cnor_qemu_clock_t *clock = context;
    if (source == CNOR_X86_PIT_IRQ)
    {
        (void)cnor_timer_notify(&clock->timer);
    }
    cnor_x86_pic_complete(lh_null, source);
}

lh_bool_t
cnor_qemu_x86_module_probe(const cnor_boot_info_t *boot, cnor_qemu_clock_t *clock)
{
    cnor_x86_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    lh_usize_t capacity =
        ((lh_uaddr_t)cnor_qemu_page_tables_end - (lh_uaddr_t)cnor_qemu_page_tables) /
        CNOR_X86_PAGE_SIZE;
    if (!cnor_x86_paging_init(&native, &backend, cnor_qemu_page_directory, cnor_qemu_page_tables,
                              capacity) ||
        !cnor_virtual_init(&space, CNOR_X86_PAGE_SIZE, &backend) ||
        !cnor_qemu_map_image(&space, (lh_uaddr_t)cnor_image_start, (lh_uaddr_t)cnor_image_end) ||
        !cnor_x86_paging_activate(&native))
    {
        return lh_bool_false;
    }
    lh_bool_t ok =
        clock && !clock->timer.active && !cnor_x86_interrupt_enabled() &&
        cnor_irq_init(&clock->dispatcher, clock->slots, CNOR_QEMU_CLOCK_SOURCES, complete, clock);
    if (ok)
    {
        cnor_x86_pic_prepare(&clock->dispatcher);
        cnor_qemu_module_hardware_t hardware = {&clock->dispatcher, &clock->timer, CNOR_X86_PIT_IRQ,
                                                CNOR_QEMU_CLOCK_HZ, cnor_x86_irq_wait};
        ok = cnor_qemu_module_ram_probe(boot, &space, &hardware);
        cnor_timer_stop(&clock->timer);
        cnor_x86_pic_detach();
    }
    cnor_x86_paging_deactivate(&native);
    return ok;
}
