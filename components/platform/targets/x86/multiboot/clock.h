/**
 * @file
 * @brief Composition of the portable IRQ and timer contracts for QEMU.
 */
#ifndef CNOR_QEMU_CLOCK_H
#define CNOR_QEMU_CLOCK_H

#include "adapters/hardware/x86/irq/register.h"
#include "cnor/irq.h"
#include "cnor/timer.h"
#include "cnor/module/status.h"
#include "cnor/boot/info.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Number of source slots, one for every line of the master controller.
 */
#ifndef CNOR_QEMU_CLOCK_SOURCES
#    define CNOR_QEMU_CLOCK_SOURCES CNOR_X86_PIC_SOURCES
#endif /* CNOR_QEMU_CLOCK_SOURCES */

/**
 * @brief Caller-owned QEMU demonstration state.
 *
 * On this single CPU, the main path reads ticks only with interrupts masked.
 */
struct cnor_qemu_clock
{
    /**
     * @brief Portable controller dispatcher.
     */
    cnor_irq_dispatcher_t dispatcher;
    /**
     * @brief Caller-owned source registration slots.
     */
    cnor_irq_slot_t slots[CNOR_QEMU_CLOCK_SOURCES];
    /**
     * @brief Selected native timer backend.
     */
    cnor_timer_backend_t backend;
    /**
     * @brief Portable periodic timer state.
     */
    cnor_timer_t timer;
    /**
     * @brief Number of actual timer notifications, visible to interrupt and main paths.
     */
    volatile lh_u32_t ticks;
};

/**
 * @brief Alias for the named smoke-test clock state.
 */
typedef struct cnor_qemu_clock cnor_qemu_clock_t;

/**
 * @brief Start the timer demonstration through the kernel module lifecycle.
 * @param[in,out] context Writable clock state.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK on success, otherwise CNOR_START_FAILED.
 */
cnor_status_t
cnor_qemu_clock_start(void *context, const cnor_boot_info_t *boot);

/**
 * @brief Stop delivery and remove the demonstration's registration.
 * @param[in,out] context Valid active clock state.
 */
void
cnor_qemu_clock_stop(void *context);

/**
 * @brief Wait for the requested number of actual timer notifications.
 * @param[in,out] clock Live clock state, with interrupts disabled on entry.
 * @param[in] ticks Number of notifications required.
 */
void
cnor_qemu_clock_wait(cnor_qemu_clock_t *clock, lh_u32_t ticks);

#endif /* CNOR_QEMU_CLOCK_H */
