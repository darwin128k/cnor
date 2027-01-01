/**
 * @file
 * @brief Give the common shell its page-table roots and the devices it runs with.
 */
#include "targets/arm/versatile/shell.h"
#include "targets/arm/versatile/layout.h"
#include "targets/qemu/arm/memory/roots.h"
#include "targets/qemu/shell/host.h"
#include "adapters/hardware/arm/pl031/pl031.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"
#if defined(CNOR_QEMU_USE_DISK)
#    include "targets/qemu/disk.h"
#    include "adapters/hardware/arm/pl181/pl181.h"
#    include "cnor/fs/sd/card.h"

#endif /* defined(CNOR_QEMU_USE_DISK) */

lh_bool_t
cnor_versatile_shell(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout,
                     const cnor_qemu_runtime_t *runtime, const cnor_qemu_serial_t *serial,
                     const cnor_console_writer_t *writer)
{
    cnor_qemu_arm_roots_t roots;
    const cnor_fs_t *disk = lh_null;
    static cnor_pl031_t counter = {CNOR_VERSATILE_RTC_BASE};
    static const cnor_fs_clock_t clock = {cnor_pl031_now, &counter};
    if (!cnor_qemu_arm_roots_init(&roots, layout))
    {
        return lh_bool_false;
    }
#if defined(CNOR_QEMU_USE_DISK)
    static cnor_pl181_t slot;
    static cnor_fs_sd_card_t card;
    static cnor_qemu_disk_t storage;
    slot.base = CNOR_VERSATILE_CARD_BASE;
    if (cnor_pl181_init(&slot) && cnor_fs_sd_card_init(&card, &slot.transport))
    {
        disk = cnor_qemu_disk_open(&storage, &card.block, &clock);
    }
    if (!cnor_qemu_arm_roots_map_device(&roots, CNOR_VERSATILE_CARD_BASE))
    {
        return lh_bool_false;
    }

#endif /* defined(CNOR_QEMU_USE_DISK) */
    return cnor_qemu_arm_roots_map_device(&roots, layout->irq) &&
           cnor_qemu_arm_roots_map_device(&roots, layout->timer) &&
           cnor_qemu_arm_roots_map_device(&roots, CNOR_VERSATILE_UART_BASE) &&
           cnor_qemu_arm_roots_map_device(&roots, CNOR_VERSATILE_RTC_BASE) &&
           cnor_qemu_shell(physical, &roots.native, runtime, serial, writer, disk, &clock);
}
