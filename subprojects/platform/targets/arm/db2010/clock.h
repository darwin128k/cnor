/**
 * @file
 * @brief DB2010 clock composition and actual IRQ verification.
 */
#ifndef CNOR_DB2010_TARGET_CLOCK_H
#define CNOR_DB2010_TARGET_CLOCK_H

#include "adapters/hardware/db2010/irq/irq.h"
#include "cnor/timer.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Board-owned timer and dispatcher storage.
 */
struct cnor_db2010_clock
{
    /**
     * @brief Portable interrupt dispatcher.
     */
    cnor_irq_dispatcher_t dispatcher;
    /**
     * @brief Supported timer and optional keypad source slots.
     */
    cnor_irq_slot_t slots[CNOR_DB2010_IRQ_SOURCES];
    /**
     * @brief Timer lifecycle.
     */
    cnor_timer_t timer;
    /**
     * @brief Borrowed timer operations.
     */
    cnor_timer_backend_t backend;
    /**
     * @brief Count of actual delivered notifications.
     */
    volatile cnor_uint32_t ticks;
};
/**
 * @brief Alias for board-owned clock storage.
 */
typedef struct cnor_db2010_clock cnor_db2010_clock_t;

/**
 * @brief Install the timer and wait for actual controller deliveries.
 * @param[out] clock Writable stable clock storage.
 * @return true on successful setup and delivered ticks, IRQs masked on return.
 */
cnor_bool_t
cnor_db2010_clock_start(cnor_db2010_clock_t *clock);

/**
 * @brief Stop the timer and detach the controller with IRQs masked.
 * @param[in,out] clock Live initialized clock.
 */
void
cnor_db2010_clock_stop(cnor_db2010_clock_t *clock);

#endif /* CNOR_DB2010_TARGET_CLOCK_H */
