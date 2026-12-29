/**
 * @file
 * @brief IRQ-driven optional W810 keypad scanning and event delivery.
 */
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "cnor/device.h"
#include "adapters/hardware/db2010/irq/irq.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"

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
 * @brief Acknowledge the device first, then sample contacts with IRQs masked.
 * A later contact change can assert a fresh pending request during the scan.
 * @param[in,out] context Active keypad driver.
 * @param[in] source Normalized delivered IRQ.
 */
static void
keypad_irq(void *context, uint32_t source)
{
    cnor_db2010_keypad_t *keypad = context;
    if (source == CNOR_DB2010_IRQ_KEYPAD && keypad->active)
    {
        *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_IRQ_ACK;
        scan(keypad);
        ++keypad->deliveries;
    }
}

/**
 * @brief Drain only IRQ-produced events, preserving the caller's CPU IRQ mask.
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
    bool enabled = cnor_arm_irq_enabled();
    cnor_arm_irq_disable();
    cnor_input_status_t result = cnor_input_poll(&keypad->queue, event);
    if (enabled)
    {
        cnor_arm_irq_enable();
    }
    return result;
}

/**
 * @brief Bind the W810 register and interrupt resources while CPU IRQs are masked.
 * @param[in,out] context Inactive caller-owned keypad state.
 * @param[in] device Validated compatible resource description.
 * @return true on successful initialization.
 */
static bool
probe(void *context, const cnor_device_t *device)
{
    cnor_db2010_keypad_t *keypad = context;
    const cnor_resource_t *reg = cnor_device_resource(device, CNOR_RESOURCE_MMIO, "registers");
    const cnor_resource_t *irq = cnor_device_resource(device, CNOR_RESOURCE_IRQ, "interrupt");
    if (!keypad || keypad->active || cnor_arm_irq_enabled() || !keypad->dispatcher || !irq ||
        irq->value.irq.controller != CNOR_DB2010_IRQ_TERTIARY_DOMAIN ||
        irq->value.irq.line != CNOR_DB2010_IRQ_KEYPAD_LINE || !reg ||
        reg->value.range.base != CNOR_DB2010_KEYPAD_BASE ||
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
    keypad->deliveries = 0;
    if (!cnor_irq_bind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD, keypad_irq, keypad))
    {
        *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_DISABLE;
        return false;
    }
    if (!cnor_db2010_irq_keypad_route(keypad->dispatcher, true))
    {
        (void)cnor_irq_unbind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD);
        *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_DISABLE;
        return false;
    }
    keypad->active = true;
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) = CNOR_DB2010_KEYPAD_IRQ_ACK;
    /* Capture initial held keys once; subsequent reads never scan. */
    scan(keypad);
    return true;
}

/**
 * @brief Mask the route, disable the scanner and release its IRQ registration.
 * @param[in,out] context Active keypad driver.
 * @return true when stopped, false if not active.
 */
static bool
remove_keypad(void *context)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active || cnor_arm_irq_enabled() ||
        !cnor_db2010_irq_keypad_route(keypad->dispatcher, false))
    {
        return false;
    }
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX) = CNOR_DB2010_KEYPAD_ALL_ROWS;
    *(volatile uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) = CNOR_DB2010_KEYPAD_DISABLE;
    keypad->active = false;
    return cnor_irq_unbind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD);
}

const cnor_driver_t cnor_db2010_keypad_driver = {"cnor,db2010-w810-keypad", probe, remove_keypad};
