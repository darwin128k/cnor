/**
 * @file
 * @brief QEMU PC smoke-test composition.
 *
 * All boot protocol and hardware references remain here, outside the core.
 */
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Required diagnostic after authenticated native module proof.
 */
#    ifndef CNOR_SIGNED_MODULE_MESSAGE
#        define CNOR_SIGNED_MODULE_MESSAGE                                                         \
            "CNOR: signed module authentication OK\n"                                              \
            "CNOR: signed driver catalog binding OK\n"                                             \
            "CNOR: runtime dependency resolution OK\n"                                             \
            "CNOR: simultaneous signed modules OK\n"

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
#    include "targets/x86/multiboot/module.h"

#endif /* defined(CNOR_QEMU_USE_DYNAMIC_MODULE) */
#if defined(CNOR_QEMU_USE_SHELL)
#    include "targets/x86/multiboot/shell.h"

#endif /* defined(CNOR_QEMU_USE_SHELL) */
#include "targets/x86/multiboot/start.h"
#include "targets/x86/multiboot/layout.h"
#include "targets/x86/multiboot/clock.h"
#include "targets/x86/multiboot/console.h"
#include "targets/x86/multiboot/memory.h"
#include "targets/x86/multiboot/virtual.h"
#include "targets/x86/multiboot/space.h"
#include "targets/x86/multiboot/runtime.h"
#include "targets/qemu/task.h"
#include "targets/qemu/preempt.h"
#include "targets/qemu/wait.h"
#include "targets/qemu/sleep.h"
#include "targets/qemu/console.h"
#include "adapters/boot/multiboot/handoff.h"
#include "adapters/hardware/x86/port.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include "adapters/hardware/x86/uart.h"
#include "cnor/kernel.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/null.h"

/**
 * @brief Emit a diagnostic only after the portable lifecycle starts the module.
 * @param[in,out] context Borrowed console writer.
 * @param[in] boot Valid, borrowed normalized boot information.
 * @return CNOR_OK on successful writing, otherwise CNOR_START_FAILED.
 */
static cnor_status_t
report_start(void *context, const cnor_boot_info_t *boot)
{
    cnor_console_writer_t *writer = context;
    if (!boot->memory_count || !writer->write(writer->context, CNOR_QEMU_ENTRY_MESSAGE,
                                              sizeof(CNOR_QEMU_ENTRY_MESSAGE) - 1))
    {
        return CNOR_START_FAILED;
    }
    return CNOR_OK;
}

void
cnor_qemu_entry(lh_u32_t magic, lh_u32_t information)
{
    cnor_x86_uart_t uart = {CNOR_QEMU_UART_PORT};
    cnor_x86_uart_init(&uart);
    cnor_console_writer_t writer = {cnor_x86_uart_write, &uart};

    cnor_memory_range_t ranges[CNOR_QEMU_MEMORY_CAPACITY];
    cnor_boot_info_t boot;
    cnor_multiboot_storage_t storage;
    if (!cnor_multiboot_handoff(magic, information, ranges, CNOR_QEMU_MEMORY_CAPACITY, &boot,
                                &storage))
    {
        cnor_x86_port_write32(CNOR_QEMU_EXIT_PORT, CNOR_QEMU_EXIT_FAILURE);
        return;
    }
    cnor_x86_interrupt_prepare();
    cnor_module_t module = {
        CNOR_MODULE_VERSION, CNOR_QEMU_REPORT_MODULE, lh_null, 0, report_start, lh_null, &writer};
    cnor_qemu_clock_t clock;
    cnor_module_t timer_module = {CNOR_MODULE_VERSION,   CNOR_QEMU_CLOCK_MODULE, lh_null, 0,
                                  cnor_qemu_clock_start, cnor_qemu_clock_stop,   &clock};
    const cnor_module_t *modules[] = {&module, &timer_module};
    const cnor_module_t *started[sizeof(modules) / sizeof(modules[0])];
    cnor_module_session_t session = {started, sizeof(started) / sizeof(started[0]), 0};
    cnor_status_t status =
        cnor_kernel_enter(&boot, &session, modules, sizeof(modules) / sizeof(modules[0]));
    if (status == CNOR_OK)
    {
        cnor_qemu_clock_wait(&clock, CNOR_QEMU_CLOCK_TICKS);
        if (!writer.write(writer.context, CNOR_QEMU_CLOCK_MESSAGE,
                          sizeof(CNOR_QEMU_CLOCK_MESSAGE) - 1))
        {
            status = CNOR_START_FAILED;
        }
    }
    cnor_physical_t physical;
    cnor_qemu_x86_runtime_t native_runtime;
    cnor_qemu_x86_runtime_init(&native_runtime);
    const cnor_qemu_runtime_t *runtime = &native_runtime.runtime;
    if (status == CNOR_OK && (!cnor_qemu_memory_test(&boot, &storage, &physical) ||
                              !writer.write(writer.context, CNOR_QEMU_MEMORY_MESSAGE,
                                            sizeof(CNOR_QEMU_MEMORY_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK && (!cnor_qemu_virtual_test(&physical) ||
                              !writer.write(writer.context, CNOR_QEMU_VIRTUAL_MESSAGE,
                                            sizeof(CNOR_QEMU_VIRTUAL_MESSAGE) - 1) ||
                              !writer.write(writer.context, CNOR_QEMU_EXCEPTION_MESSAGE,
                                            sizeof(CNOR_QEMU_EXCEPTION_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK && (!cnor_qemu_space_test(&physical) ||
                              !writer.write(writer.context, CNOR_X86_TARGET_SPACE_MESSAGE,
                                            sizeof(CNOR_X86_TARGET_SPACE_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK &&
        (!cnor_qemu_task_probe(&physical, runtime->stack, runtime->tasks, runtime->hosts) ||
         !writer.write(writer.context, CNOR_QEMU_TASK_MESSAGE, sizeof(CNOR_QEMU_TASK_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK &&
        (!cnor_qemu_preempt_probe(&physical, runtime->stack, runtime->mask, runtime->tasks,
                                  runtime->hosts, runtime->attach, runtime->detach) ||
         !writer.write(writer.context, CNOR_QEMU_PREEMPT_MESSAGE,
                       sizeof(CNOR_QEMU_PREEMPT_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK &&
        (!cnor_qemu_wait_probe(&physical, runtime) ||
         !writer.write(writer.context, CNOR_QEMU_WAIT_MESSAGE, sizeof(CNOR_QEMU_WAIT_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    if (status == CNOR_OK && (!cnor_qemu_sleep_probe(&physical, runtime) ||
                              !writer.write(writer.context, CNOR_QEMU_SLEEP_MESSAGE,
                                            sizeof(CNOR_QEMU_SLEEP_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
    cnor_qemu_x86_console_t console = {&uart, &clock, lh_null};
    cnor_qemu_serial_t serial = cnor_qemu_x86_console_serial(&console);
#if defined(CNOR_QEMU_USE_SHELL)
    /* The shell replaces the console probe, which would swallow its input. */
    if (status == CNOR_OK && (!cnor_qemu_x86_shell(&physical, runtime, &serial, &writer) ||
                              !writer.write(writer.context, CNOR_QEMU_SHELL_MESSAGE,
                                            sizeof(CNOR_QEMU_SHELL_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }
#else
    if (status == CNOR_OK && (!cnor_qemu_console_probe(&physical, runtime, &serial, &writer) ||
                              !writer.write(writer.context, CNOR_QEMU_CONSOLE_MESSAGE,
                                            sizeof(CNOR_QEMU_CONSOLE_MESSAGE) - 1)))
    {
        status = CNOR_START_FAILED;
    }

#endif /* defined(CNOR_QEMU_USE_SHELL) */
    cnor_modules_stop(&session);
#if defined(CNOR_QEMU_USE_DYNAMIC_MODULE)
    if (status == CNOR_OK &&
        (!cnor_qemu_x86_module_probe(&boot, &clock) ||
         !writer.write(
             writer.context,
             CNOR_SIGNED_MODULE_MESSAGE
             "CNOR: module code write protection OK\nCNOR: dynamic module load and unload OK\n"
             "CNOR: module resource lifecycle and reload OK\n"
             "CNOR: module hardware IRQ and timer OK\n"
             "CNOR: module native stack task OK\n",
             sizeof(CNOR_SIGNED_MODULE_MESSAGE
                    "CNOR: module code write protection OK\nCNOR: dynamic module load and unload "
                    "OK\nCNOR: module resource lifecycle and reload OK\n"
                    "CNOR: module hardware IRQ and timer OK\n"
                    "CNOR: module native stack task OK\n") -
                 1u)))
    {
        status = CNOR_START_FAILED;
    }

#endif /* defined(CNOR_QEMU_USE_DYNAMIC_MODULE) */
    cnor_x86_port_write32(CNOR_QEMU_EXIT_PORT,
                          status == CNOR_OK ? CNOR_QEMU_EXIT_SUCCESS : CNOR_QEMU_EXIT_FAILURE);
}
