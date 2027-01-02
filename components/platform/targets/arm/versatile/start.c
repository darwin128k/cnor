/**
 * @file
 * @brief Compose the same kernel and portable mechanisms on the Versatile/PB.
 */
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Required diagnostic after authenticated native module proof.
 */
#    ifndef CNOR_SIGNED_MODULE_MESSAGE
#        define CNOR_SIGNED_MODULE_MESSAGE                                                         \
            "CNOR ARM: signed module authentication OK\n"                                          \
            "CNOR ARM: signed driver catalog binding OK\n"                                         \
            "CNOR ARM: runtime dependency resolution OK\n"                                         \
            "CNOR ARM: simultaneous signed modules OK\n"

#    endif /* CNOR_SIGNED_MODULE_MESSAGE */
#else
/**
 * @brief No authentication marker in the explicitly unsigned smoke composition.
 */
#    ifndef CNOR_SIGNED_MODULE_MESSAGE
#        define CNOR_SIGNED_MODULE_MESSAGE ""
#    endif /* CNOR_SIGNED_MODULE_MESSAGE */

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
#if defined(CNOR_QEMU_USE_DYNAMIC_MODULE)
#    include "targets/arm/versatile/module.h"

#endif /* defined(CNOR_QEMU_USE_DYNAMIC_MODULE) */
#if defined(CNOR_QEMU_USE_SHELL)
#    include "targets/arm/versatile/shell.h"

#endif /* defined(CNOR_QEMU_USE_SHELL) */
#include "targets/arm/versatile/start.h"
#include "targets/arm/versatile/layout.h"
#include "targets/arm/versatile/clock.h"
#include "targets/arm/versatile/console.h"
#include "targets/arm/versatile/service.h"
#include "targets/arm/versatile/memory.h"
#include "targets/arm/versatile/paging.h"
#include "targets/qemu/arm/memory/virtual.h"
#include "targets/qemu/arm/memory/space.h"
#include "targets/arm/versatile/runtime.h"
#include "targets/qemu/task.h"
#include "targets/qemu/preempt.h"
#include "targets/qemu/wait.h"
#include "targets/qemu/sleep.h"
#include "targets/qemu/console.h"
#include "targets/qemu/arm/semihost.h"
#include "adapters/hardware/arm/pl011/pl011.h"
#include "adapters/boot/versatile/handoff.h"
#include "cnor/kernel.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Exclusive end of reserved low memory and the linked image.
 */
extern lh_u8_t cnor_arm_image_end[];

/**
 * @brief Report entry only through the portable module lifecycle.
 * @param[in,out] context Borrowed console writer.
 * @param[in] boot Valid normalized boot information.
 * @return CNOR_OK on output success, otherwise CNOR_START_FAILED.
 */
static cnor_status_t
report_start(void *context, const cnor_boot_info_t *boot)
{
    cnor_console_writer_t *writer = context;
    return boot->memory_count && writer->write(writer->context, CNOR_VERSATILE_ENTRY_MESSAGE,
                                               sizeof(CNOR_VERSATILE_ENTRY_MESSAGE) - 1)
               ? CNOR_OK
               : CNOR_START_FAILED;
}

void
cnor_arm_versatile_entry(void)
{
    cnor_pl011_t uart = {CNOR_VERSATILE_UART_BASE};
    cnor_pl011_init(&uart, CNOR_VERSATILE_UART_INTEGER, CNOR_VERSATILE_UART_FRACTION);
    cnor_console_writer_t writer = {cnor_pl011_write, &uart};
    cnor_memory_range_t ranges[CNOR_VERSATILE_BOOT_RANGES];
    cnor_boot_info_t boot;
    if (!cnor_versatile_handoff(CNOR_VERSATILE_RAM_SIZE, (lh_uaddr_t)cnor_arm_image_end, ranges,
                                &boot))
    {
        cnor_arm_semihost_exit(1u);
        return;
    }
    cnor_module_t report = {CNOR_MODULE_VERSION,
                            CNOR_VERSATILE_REPORT_MODULE,
                            lh_null,
                            0,
                            report_start,
                            lh_null,
                            &writer};
    cnor_versatile_clock_t clock;
    cnor_module_t timer = {CNOR_MODULE_VERSION,        CNOR_VERSATILE_CLOCK_MODULE, lh_null, 0,
                           cnor_versatile_clock_start, cnor_versatile_clock_stop,   &clock};
    const cnor_module_t *modules[] = {&report, &timer};
    const cnor_module_t *started[sizeof(modules) / sizeof(modules[0])];
    cnor_module_session_t session = {started, sizeof(started) / sizeof(started[0]), 0};
    cnor_status_t status =
        cnor_kernel_enter(&boot, &session, modules, sizeof(modules) / sizeof(modules[0]));
    cnor_physical_t physical;
    cnor_qemu_arm_runtime_t native_runtime;
    cnor_qemu_arm_runtime_init(&native_runtime);
    const cnor_qemu_runtime_t *runtime = &native_runtime.runtime;
    cnor_qemu_arm_memory_t paging;
    cnor_versatile_paging_layout(&paging);
    cnor_versatile_console_t console = {&uart, &clock, lh_null};
    cnor_qemu_serial_t serial = cnor_versatile_console_serial(&console);
    lh_bool_t ok =
        status == CNOR_OK && cnor_versatile_memory_test(&boot, &physical) &&
        writer.write(writer.context, CNOR_VERSATILE_MEMORY_MESSAGE,
                     sizeof(CNOR_VERSATILE_MEMORY_MESSAGE) - 1) &&
        cnor_qemu_arm_virtual_test(&physical, &paging) &&
        writer.write(writer.context, CNOR_VERSATILE_VIRTUAL_MESSAGE,
                     sizeof(CNOR_VERSATILE_VIRTUAL_MESSAGE) - 1) &&
        cnor_versatile_clock_wait(&clock) && cnor_qemu_arm_space_test(&physical, &paging) &&
        writer.write(writer.context, CNOR_ARM_TARGET_SPACE_MESSAGE,
                     sizeof(CNOR_ARM_TARGET_SPACE_MESSAGE) - 1) &&
        writer.write(writer.context, CNOR_VERSATILE_TIMER_MESSAGE,
                     sizeof(CNOR_VERSATILE_TIMER_MESSAGE) - 1) &&
        writer.write(writer.context, CNOR_VERSATILE_BINDING_MESSAGE,
                     sizeof(CNOR_VERSATILE_BINDING_MESSAGE) - 1) &&
#if defined(CNOR_VERSATILE_USE_DTB)
        writer.write(writer.context, CNOR_VERSATILE_DTB_MESSAGE,
                     sizeof(CNOR_VERSATILE_DTB_MESSAGE) - 1) &&

#endif /* defined(CNOR_VERSATILE_USE_DTB) */
        cnor_versatile_service_probe(&clock) &&
        writer.write(writer.context, CNOR_VERSATILE_SERVICE_MESSAGE,
                     sizeof(CNOR_VERSATILE_SERVICE_MESSAGE) - 1) &&
        cnor_qemu_task_probe(&physical, runtime->stack, runtime->tasks, runtime->hosts) &&
        writer.write(writer.context, CNOR_VERSATILE_TASK_MESSAGE,
                     sizeof(CNOR_VERSATILE_TASK_MESSAGE) - 1) &&
        cnor_qemu_preempt_probe(&physical, runtime->stack, runtime->mask, runtime->tasks,
                                runtime->hosts, runtime->attach, runtime->detach) &&
        writer.write(writer.context, CNOR_VERSATILE_PREEMPT_MESSAGE,
                     sizeof(CNOR_VERSATILE_PREEMPT_MESSAGE) - 1) &&
        cnor_qemu_wait_probe(&physical, runtime) &&
        writer.write(writer.context, CNOR_VERSATILE_WAIT_MESSAGE,
                     sizeof(CNOR_VERSATILE_WAIT_MESSAGE) - 1) &&
        cnor_qemu_sleep_probe(&physical, runtime) &&
        writer.write(writer.context, CNOR_VERSATILE_SLEEP_MESSAGE,
                     sizeof(CNOR_VERSATILE_SLEEP_MESSAGE) - 1) &&
#if defined(CNOR_QEMU_USE_SHELL)
        /* The shell replaces the console probe, which would swallow its input. */
        cnor_versatile_shell(&physical, &paging, runtime, &serial, &writer) &&
        writer.write(writer.context, CNOR_VERSATILE_SHELL_MESSAGE,
                     sizeof(CNOR_VERSATILE_SHELL_MESSAGE) - 1);
#else
        cnor_qemu_console_probe(&physical, runtime, &serial, &writer) &&
        writer.write(writer.context, CNOR_VERSATILE_CONSOLE_MESSAGE,
                     sizeof(CNOR_VERSATILE_CONSOLE_MESSAGE) - 1);

#endif /* defined(CNOR_QEMU_USE_SHELL) */
    cnor_modules_stop(&session);
#if defined(CNOR_QEMU_USE_DYNAMIC_MODULE)
    ok = ok && cnor_versatile_module_probe(&boot, &paging, &clock) &&
         writer.write(
             writer.context,
             CNOR_SIGNED_MODULE_MESSAGE
             "CNOR ARM: module code write protection OK\nCNOR ARM: dynamic module load "
             "and unload OK\nCNOR ARM: module resource lifecycle and reload OK\n"
             "CNOR ARM: module hardware IRQ and timer OK\n"
             "CNOR ARM: module native stack task OK\n",
             sizeof(CNOR_SIGNED_MODULE_MESSAGE
                    "CNOR ARM: module code write protection OK\nCNOR ARM: dynamic module "
                    "load and unload OK\nCNOR ARM: module resource lifecycle and reload OK\n"
                    "CNOR ARM: module hardware IRQ and timer OK\n"
                    "CNOR ARM: module native stack task OK\n") -
                 1u);

#endif /* defined(CNOR_QEMU_USE_DYNAMIC_MODULE) */
    if (ok && clock.binding.driver)
    {
        ok = lh_bool_false;
    }
    if (ok)
    {
        ok = writer.write(writer.context, CNOR_VERSATILE_SUCCESS_MESSAGE,
                          sizeof(CNOR_VERSATILE_SUCCESS_MESSAGE) - 1);
    }
    cnor_arm_semihost_exit(ok ? 0u : 1u);
}
