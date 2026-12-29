/**
 * @file
 * @brief Synchronous optional W810 keypad scanning and event delivery.
 */
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "cnor/device.h"

/**
 * @brief Scan all supported rows using native 16-bit register accesses.
 * @param[in,out] keypad Active exclusive driver instance.
 */
static void
scan(cnor_db2010_keypad_t *keypad)
{
    volatile uint16_t *matrix = (volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX);
    uint8_t rows[CNOR_DB2010_KEYPAD_ROW_COUNT];
    *matrix = CNOR_DB2010_KEYPAD_ALL_ROWS;
    uint8_t grounded = (uint8_t)(*matrix >> CNOR_DB2010_KEYPAD_COLUMN_SHIFT);
    for (size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        *matrix = (uint16_t)(CNOR_DB2010_KEYPAD_ALL_ROWS & ~(1u << row));
        rows[row] = (uint8_t)(*matrix >> CNOR_DB2010_KEYPAD_COLUMN_SHIFT);
    }
    *matrix = CNOR_DB2010_KEYPAD_ALL_ROWS;
    cnor_db2010_keypad_update(&keypad->queue, keypad->previous, rows, grounded);
}

/**
 * @brief Drain existing events before sampling hardware again.
 * @param[in,out] context Active keypad driver.
 * @param[out] event Destination for one transition.
 * @return Normalized poll status.
 */
static cnor_input_status_t
poll(void *context, cnor_input_event_t *event)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active || !event)
    {
        return CNOR_INPUT_INVALID;
    }
    cnor_input_status_t result = cnor_input_poll(&keypad->queue, event);
    if (result == CNOR_INPUT_EMPTY)
    {
        scan(keypad);
        result = cnor_input_poll(&keypad->queue, event);
    }
    return result;
}

/**
 * @brief Bind the specific W810 matrix register bank, without enabling IRQs.
 * @param[in,out] context Inactive caller-owned keypad state.
 * @param[in] device Validated compatible resource description.
 * @return true on successful initialization.
 */
static bool
probe(void *context, const cnor_device_t *device)
{
    cnor_db2010_keypad_t *keypad = context;
    const cnor_resource_t *reg = cnor_device_resource(device, CNOR_RESOURCE_MMIO, "registers");
    if (!keypad || keypad->active || !reg || reg->value.range.base != CNOR_DB2010_KEYPAD_BASE ||
        reg->value.range.size < CNOR_DB2010_KEYPAD_EXTENT ||
        !cnor_input_init(&keypad->queue, keypad->slots, CNOR_DB2010_KEYPAD_EVENT_CAPACITY))
    {
        return false;
    }
    keypad->base = (uintptr_t)reg->value.range.base;
    for (size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        keypad->previous[row] = CNOR_DB2010_KEYPAD_COLUMN_MASK;
    }
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) = CNOR_DB2010_KEYPAD_ENABLE;
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX) = CNOR_DB2010_KEYPAD_ALL_ROWS;
    keypad->source = (cnor_input_source_t){poll, keypad};
    keypad->active = true;
    return true;
}

/**
 * @brief Stop the scanner and leave all row outputs high.
 * @param[in,out] context Active keypad driver.
 * @return true when stopped, false if not active.
 */
static bool
remove_keypad(void *context)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active)
    {
        return false;
    }
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX) = CNOR_DB2010_KEYPAD_ALL_ROWS;
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) = CNOR_DB2010_KEYPAD_DISABLE;
    keypad->active = false;
    return true;
}

const cnor_driver_t cnor_db2010_keypad_driver = {"cnor,db2010-w810-keypad", probe, remove_keypad};
