/**
 * @file
 * @brief Native W810 keypad provider using explicit MMIO and IRQ resources.
 */
#ifndef CNOR_DB2010_KEYPAD_H
#define CNOR_DB2010_KEYPAD_H

#include "adapters/hardware/db2010/keypad/matrix.h"
#include "cnor/device/driver.h"
#include "cnor/irq.h"
#include "cnor/input/source.h"
#include "cnor/input/notification.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned keypad driver state; consumers borrow only its interfaces.
 */
struct cnor_db2010_keypad
{
    /**
     * @brief Mapped keypad register bank.
     */
    cnor_uintptr_t base;
    /**
     * @brief Borrowed attached dispatcher, initialized by the board before binding.
     */
    cnor_irq_dispatcher_t *dispatcher;
    /**
     * @brief Number of actual device IRQ handler deliveries, for diagnostics.
     */
    volatile cnor_uint32_t deliveries;
    /**
     * @brief Most recent active-low row samples.
     */
    cnor_uint8_t previous[CNOR_DB2010_KEYPAD_ROW_COUNT];
    /**
     * @brief Serialized transition storage.
     */
    cnor_input_event_t slots[CNOR_DB2010_KEYPAD_EVENT_CAPACITY];
    /**
     * @brief Normalized transition FIFO.
     */
    cnor_input_t queue;
    /**
     * @brief Provider interface exposed through the service tree.
     */
    cnor_input_source_t source;
    /**
     * @brief Optional readiness provider, independent of the scheduler.
     */
    cnor_input_notification_t notification;
    /**
     * @brief Exclusive subscriber callback; null when detached.
     */
    cnor_input_notify_fn_t notify;
    /**
     * @brief Borrowed subscriber state.
     */
    void *subscriber;
    /**
     * @brief True only while bound to the hardware.
     */
    cnor_bool_t active;
};
/**
 * @brief Alias for the keypad driver instance.
 */
typedef struct cnor_db2010_keypad cnor_db2010_keypad_t;

/**
 * @brief Driver descriptor for the W810 modeled matrix.
 */
extern const cnor_driver_t cnor_db2010_keypad_driver;

#endif /* CNOR_DB2010_KEYPAD_H */
