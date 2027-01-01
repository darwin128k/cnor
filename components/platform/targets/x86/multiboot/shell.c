/**
 * @file
 * @brief Give the common shell its page-table roots.
 */
#include "targets/x86/multiboot/shell.h"
#include "targets/x86/multiboot/roots.h"
#include "targets/qemu/shell/host.h"
#include "adapters/hardware/x86/rtc/rtc.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"
#if defined(CNOR_QEMU_USE_DISK)
#    include "targets/qemu/disk.h"
#    include "adapters/hardware/x86/ata/ata.h"
#    include "adapters/hardware/x86/ata/register.h"

#endif /* defined(CNOR_QEMU_USE_DISK) */

lh_bool_t
cnor_qemu_x86_shell(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime,
                    const cnor_qemu_serial_t *serial, const cnor_console_writer_t *writer)
{
    /* The devices need no mapping: this board reaches them through ports. */
    cnor_qemu_x86_roots_t roots;
    const cnor_fs_t *disk = lh_null;
    static const cnor_fs_clock_t clock = {cnor_x86_rtc_now, lh_null};
#if defined(CNOR_QEMU_USE_DISK)
    static cnor_x86_ata_t device;
    static cnor_qemu_disk_t storage;
    device.base = CNOR_X86_ATA_PRIMARY_BASE;
    device.control = CNOR_X86_ATA_PRIMARY_CONTROL;
    if (cnor_x86_ata_init(&device))
    {
        disk = cnor_qemu_disk_open(&storage, &device.block, &clock);
    }

#endif /* defined(CNOR_QEMU_USE_DISK) */
    return cnor_qemu_x86_roots_init(&roots) &&
           cnor_qemu_shell(physical, &roots.native, runtime, serial, writer, disk, &clock);
}
