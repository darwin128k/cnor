/**
 * @file
 * @brief Native W810 keypad provider using explicit MMIO and IRQ resources.
 */
#ifndef CNOR_DB2010_KEYPAD_H
#define CNOR_DB2010_KEYPAD_H

#include "adapters/hardware/db2010/keypad/matrix.h"
#include "cnor/dev/driver.h"
#include "cnor/irq.h"
#include "cnor/dev/input/source.h"
#include "cnor/dev/input/notification.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned keypad driver state; consumers borrow only its interfaces.
 */
struct cnor_db2010_keypad
{
    /**
     * @brief Mapped keypad register bank.
     */
    lh_uaddr_t base;
    /**
     * @brief Borrowed attached dispatcher, initialized by the board before binding.
     */
    cnor_irq_dispatcher_t *dispatcher;
    /**
     * @brief Number of actual device IRQ handler deliveries, for diagnostics.
     */
    volatile lh_u32_t deliveries;
    /**
     * @brief Most recent active-low row samples.
     */
    lh_u8_t previous[CNOR_DB2010_KEYPAD_ROW_COUNT];
    /**
     * @brief Serialized transition storage.
     */
    cnor_dev_input_event_t slots[CNOR_DB2010_KEYPAD_EVENT_CAPACITY];
    /**
     * @brief Normalized transition FIFO.
     */
    cnor_dev_input_t queue;
    /**
     * @brief Provider interface exposed through the service tree.
     */
    cnor_dev_input_source_t source;
    /**
     * @brief Optional readiness provider, independent of the scheduler.
     */
    cnor_dev_input_notification_t notification;
    /**
     * @brief Exclusive subscriber callback; null when detached.
     */
    cnor_dev_input_notify_fn_t notify;
    /**
     * @brief Borrowed subscriber state.
     */
    void *subscriber;
    /**
     * @brief True only while bound to the hardware.
     */
    lh_bool_t active;
};
/**
 * @brief Alias for the keypad driver instance.
 */
typedef struct cnor_db2010_keypad cnor_db2010_keypad_t;

/**
 * @brief Driver descriptor for the W810 modeled matrix.
 */
extern const cnor_dev_driver_t cnor_db2010_keypad_driver;

#endif /* CNOR_DB2010_KEYPAD_H */
