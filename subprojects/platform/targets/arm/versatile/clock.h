/**
 * @file
 * @brief ARM timer and deadline smoke composition.
 */
#ifndef CNOR_VERSATILE_CLOCK_H
#define CNOR_VERSATILE_CLOCK_H

#include "cnor/timer.h"
#include "cnor/device/binding.h"
#include "targets/arm/versatile/clock/descriptor.h"
#include "cnor/time/deadline.h"
#include "cnor/module/status.h"
#include "cnor/boot/info.h"
#include "adapters/hardware/arm/pl190/pl190.h"
#include "adapters/hardware/arm/pl190/register.h"
#include "adapters/hardware/arm/sp804/sp804.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned ARM timer integration state.
 */
struct cnor_versatile_clock
{
    /**
     * @brief Driver binding owned by this clock module.
     */
    cnor_device_binding_t binding;
    /**
     * @brief Normalized board timer description held until driver detach.
     */
    cnor_versatile_timer_description_t description;
    /**
     * @brief Portable IRQ dispatcher.
     */
    cnor_irq_dispatcher_t dispatcher;
    /**
     * @brief Controller source slots.
     */
    cnor_irq_slot_t slots[CNOR_PL190_SOURCES];
    /**
     * @brief Native PL190 IRQ adapter.
     */
    cnor_pl190_t controller;
    /**
     * @brief Native SP804 timer adapter.
     */
    cnor_sp804_t device;
    /**
     * @brief Portable timer backend binding.
     */
    cnor_timer_backend_t backend;
    /**
     * @brief Portable periodic timer state.
     */
    cnor_timer_t timer;
    /**
     * @brief Independent logical deadline queue.
     */
    cnor_deadline_queue_t deadline;
    /**
     * @brief Caller-owned one-shot deadline storage.
     */
    cnor_deadline_slot_t alarm;
    /**
     * @brief Whether the actual IRQ-driven deadline has fired.
     */
    volatile cnor_bool_t expired;
    /**
     * @brief Whether a timer or deadline operation failed.
     */
    volatile cnor_bool_t failed;
};
/**
 * @brief Alias for ARM timer smoke state.
 */
typedef struct cnor_versatile_clock cnor_versatile_clock_t;

/**
 * @brief Start the periodic timer module.
 * @param[in,out] context Writable clock state.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK on successful start, otherwise CNOR_START_FAILED.
 */
cnor_status_t
cnor_versatile_clock_start(void *context, const cnor_boot_info_t *boot);

/**
 * @brief Stop the timer module with IRQ delivery masked.
 * @param[in,out] context Active clock state.
 */
void
cnor_versatile_clock_stop(void *context);

/**
 * @brief Wait for the logical deadline to expire from real IRQ delivery.
 * @param[in,out] clock Active clock state with IRQs initially masked.
 * @return true on successful expiration with IRQs masked again.
 */
cnor_bool_t
cnor_versatile_clock_wait(cnor_versatile_clock_t *clock);

#endif /* CNOR_VERSATILE_CLOCK_H */
