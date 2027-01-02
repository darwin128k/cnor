/**
 * @file
 * @brief Compose optional CNOR mechanisms on the firmware-free DB2010 model.
 */
#include "targets/arm/db2010/start.h"
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Required diagnostic after authenticated card-backed native module proof.
 */
#    ifndef CNOR_SIGNED_MODULE_MESSAGE
#        define CNOR_SIGNED_MODULE_MESSAGE                                                         \
            "CNOR DB2010: signed module authentication OK\n"                                       \
            "CNOR DB2010: signed driver catalog binding OK\n"                                      \
            "CNOR DB2010: runtime dependency resolution OK\n"                                      \
            "CNOR DB2010: simultaneous signed modules OK\n"

#    endif /* CNOR_SIGNED_MODULE_MESSAGE */
#else
/**
 * @brief No authentication marker in the explicitly unsigned smoke composition.
 */
#    ifndef CNOR_SIGNED_MODULE_MESSAGE
#        define CNOR_SIGNED_MODULE_MESSAGE ""
#    endif /* CNOR_SIGNED_MODULE_MESSAGE */

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
#if defined(CNOR_DB2010_USE_DYNAMIC_MODULE)
#    include "targets/arm/db2010/module/probe.h"

#endif /* defined(CNOR_DB2010_USE_DYNAMIC_MODULE) */
#include "targets/arm/db2010/layout.h"
#include "targets/arm/db2010/memory.h"
#include "targets/arm/db2010/clock.h"
#include "targets/arm/db2010/paging.h"
#include "targets/qemu/arm/memory/virtual.h"
#include "targets/qemu/arm/memory/space.h"
#include "adapters/boot/db2010/handoff.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/arm/task/context.h"
#include "targets/qemu/arm/semihost.h"
#include "targets/qemu/runtime.h"
#include "targets/qemu/wait.h"
#include "targets/qemu/sleep.h"
#include "cnor/kernel.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"
#if defined(CNOR_DB2010_USE_USER_SERVICES)
#    include "targets/arm/db2010/user/probe.h"

#endif /* defined(CNOR_DB2010_USE_USER_SERVICES) */
#if defined(CNOR_DB2010_USE_KEYPAD)
#    include "targets/arm/db2010/keypad/probe.h"

#endif /* defined(CNOR_DB2010_USE_KEYPAD) */
#if defined(CNOR_DB2010_USE_LCD)
#    include "targets/arm/db2010/lcd/probe.h"

#endif /* defined(CNOR_DB2010_USE_LCD) */

/**
 * @brief End of the linked external RAM image.
 */
extern lh_u8_t cnor_db2010_image_end[];

/**
 * @brief Report entry from inside the normal module lifecycle.
 * @param[in,out] context Unused diagnostic context.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK for a populated memory map.
 */
static cnor_status_t
report(void *context, const cnor_boot_info_t *boot)
{
    (void)context;
    if (!boot->memory_count)
    {
        return CNOR_START_FAILED;
    }
    cnor_arm_semihost_write("CNOR DB2010: kernel entry OK\n");
    return CNOR_OK;
}

/**
 * @brief Print a marker only after the supplied probe succeeds.
 * @param[in] success Probe result.
 * @param[in] marker NUL-terminated marker.
 * @return The supplied probe result.
 */
static lh_bool_t
checked(lh_bool_t success, const char *marker)
{
    if (success)
    {
        cnor_arm_semihost_write(marker);
    }
    return success;
}

void
cnor_db2010_entry(void)
{
    cnor_memory_range_t ranges[CNOR_DB2010_BOOT_RANGES];
    cnor_boot_info_t boot;
    if (!cnor_db2010_handoff((lh_uaddr_t)cnor_db2010_image_end, ranges, &boot))
    {
        cnor_arm_semihost_exit(1);
        return;
    }
    cnor_module_t module = {
        CNOR_MODULE_VERSION, CNOR_DB2010_MODULE, lh_null, 0, report, lh_null, lh_null};
    const cnor_module_t *modules[] = {&module};
    const cnor_module_t *started[sizeof(modules) / sizeof(modules[0])];
    cnor_module_session_t session = {started, sizeof(started) / sizeof(started[0]), 0};
    cnor_physical_t physical;
    cnor_db2010_clock_t clock;
    cnor_qemu_arm_memory_t paging;
    cnor_db2010_paging_layout(&paging);
    cnor_arm_context_t tasks[CNOR_QEMU_TASK_COUNT], hosts[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_runtime_t runtime;
    runtime.stack = &cnor_arm_stack_backend;
    runtime.mask = &cnor_arm_irq_mask_backend;
    runtime.attach = cnor_db2010_irq_post_attach;
    runtime.detach = cnor_db2010_irq_post_detach;
    runtime.idle = cnor_arm_irq_wait;
    for (lh_usize_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        runtime.tasks[i] = &tasks[i];
        runtime.hosts[i] = &hosts[i];
    }
    lh_bool_t ok =
        cnor_kernel_enter(&boot, &session, modules, sizeof(modules) / sizeof(modules[0])) ==
            CNOR_OK &&
        checked(cnor_db2010_memory_test(&boot, &physical), "CNOR DB2010: physical memory OK\n") &&
        checked(cnor_db2010_clock_start(&clock), "CNOR DB2010: timer IRQ OK\n");
    if (ok)
    {
        ok = checked(cnor_qemu_arm_virtual_test(&physical, &paging),
                     "CNOR DB2010: virtual memory and exceptions OK\n") &&
             checked(cnor_qemu_arm_space_test(&physical, &paging),
                     "CNOR DB2010: independent spaces OK\n"
                     "CNOR DB2010: user mode, syscalls and IPC OK\n"
                     "CNOR DB2010: user continuation and blocking IPC OK\n"
                     "CNOR DB2010: user preemption OK\n"
                     "CNOR DB2010: ELF32 process lifecycle OK\n"
                     "CNOR DB2010: process cancellation OK\n"
#if defined(CNOR_DB2010_USE_MSTICK)
                     "CNOR DB2010: Memory Stick FAT32 LFN ELF file load OK\n"
#elif defined(CNOR_QEMU_USE_FAT32)
                     "CNOR DB2010: FAT32 LFN ELF file load OK\n"
#elif defined(CNOR_QEMU_USE_FAT16)
                     "CNOR DB2010: FAT16 ELF file load OK\n"

#endif /* defined(CNOR_DB2010_USE_MSTICK) */
#if defined(CNOR_QEMU_USE_VFS)
                     "CNOR DB2010: VFS ELF file load OK\n"
                     "CNOR DB2010: VFS user file ABI OK\n"
                     "CNOR DB2010: program launch OK\n"

#endif /* defined(CNOR_QEMU_USE_VFS) */
                     ) &&
             checked(cnor_qemu_task_probe(&physical, runtime.stack, runtime.tasks, runtime.hosts),
                     "CNOR DB2010: tasks OK\n") &&
             checked(cnor_qemu_preempt_probe(&physical, runtime.stack, runtime.mask, runtime.tasks,
                                             runtime.hosts, runtime.attach, runtime.detach),
                     "CNOR DB2010: preemption OK\n") &&
             checked(cnor_qemu_wait_probe(&physical, &runtime), "CNOR DB2010: wait/wake OK\n") &&
             checked(cnor_qemu_sleep_probe(&physical, &runtime), "CNOR DB2010: timed sleep OK\n");
        cnor_db2010_clock_stop(&clock);
    }
#if defined(CNOR_DB2010_USE_DYNAMIC_MODULE)
    if (ok)
    {
        ok = checked(cnor_db2010_module_probe(&boot, &paging), CNOR_SIGNED_MODULE_MESSAGE
                     "CNOR DB2010: module code write protection OK\n"
                     "CNOR DB2010: dynamic module load and unload OK\n"
                     "CNOR DB2010: module resource lifecycle and reload OK\n");
    }

#endif /* defined(CNOR_DB2010_USE_DYNAMIC_MODULE) */
    cnor_modules_stop(&session);
#if defined(CNOR_DB2010_USE_LCD)
    if (ok)
    {
        ok = checked(cnor_db2010_lcd_probe(), "CNOR DB2010: LCD service OK\n");
    }

#endif /* defined(CNOR_DB2010_USE_LCD) */
#if defined(CNOR_DB2010_USE_USER_SERVICES)
    if (ok)
    {
        ok = cnor_db2010_user_service_probe(&physical, &paging);
    }
#elif defined(CNOR_DB2010_USE_KEYPAD)
    if (ok)
    {
        ok = checked(cnor_db2010_keypad_probe(), "CNOR DB2010: keypad service OK\n");
    }

#endif /* defined(CNOR_DB2010_USE_USER_SERVICES) */
    if (ok)
    {
        cnor_arm_semihost_write("CNOR DB2010: smoke OK\n");
#if defined(CNOR_DB2010_USE_LCD) || defined(CNOR_DB2010_USE_KEYPAD) ||                             \
    defined(CNOR_DB2010_USE_MSTICK)
        /* Retain device state for the independent host observer. */
        for (;;)
        {
            cnor_arm_irq_wait();
        }

#endif /* DB2010 LCD, keypad or Memory Stick */
    }
    cnor_arm_semihost_exit(ok ? 0u : 1u);
}
