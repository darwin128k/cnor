/**
 * @file
 * @brief IRQ-driven optional W810 keypad scanning and event delivery.
 */
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "cnor/device.h"
#include "adapters/hardware/db2010/irq/irq.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Scan all supported rows using native 16-bit register accesses.
 * @param[in,out] keypad Active exclusive driver instance.
 */
static void
scan(cnor_db2010_keypad_t *keypad)
{
    volatile cnor_uint16_t *matrix =
        (volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX);
    cnor_uint8_t rows[CNOR_DB2010_KEYPAD_ROW_COUNT];
    *matrix = CNOR_DB2010_KEYPAD_ALL_ROWS;
    cnor_uint8_t grounded = (cnor_uint8_t)(*matrix >> CNOR_DB2010_KEYPAD_COLUMN_SHIFT);
    for (cnor_size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        *matrix = (cnor_uint16_t)(CNOR_DB2010_KEYPAD_ALL_ROWS & ~(1u << row));
        rows[row] = (cnor_uint8_t)(*matrix >> CNOR_DB2010_KEYPAD_COLUMN_SHIFT);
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
keypad_irq(void *context, cnor_uint32_t source)
{
    cnor_db2010_keypad_t *keypad = context;
    if (source == CNOR_DB2010_IRQ_KEYPAD && keypad->active)
    {
        *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_IRQ_ACK;
        scan(keypad);
        ++keypad->deliveries;
        if (keypad->notify && cnor_input_ready(&keypad->queue))
        {
            keypad->notify(keypad->subscriber);
        }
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
    cnor_bool_t enabled = cnor_arm_irq_enabled();
    cnor_arm_irq_disable();
    cnor_input_status_t result = cnor_input_poll(&keypad->queue, event);
    if (enabled)
    {
        cnor_arm_irq_enable();
    }
    return result;
}

/**
 * @brief Query queued input without consuming it or scanning hardware.
 * @param[in,out] context Active keypad driver with CPU IRQs masked.
 * @return true if an event or loss indication is available.
 */
static cnor_bool_t
ready(void *context)
{
    cnor_db2010_keypad_t *keypad = context;
    return keypad && keypad->active && !cnor_arm_irq_enabled() && cnor_input_ready(&keypad->queue);
}

/**
 * @brief Install a single readiness notification subscriber.
 * @param[in,out] context Active keypad driver with CPU IRQs masked.
 * @param[in] notify Required subscriber callback.
 * @param[in,out] subscriber Borrowed subscriber state.
 * @return true if attached, false if already subscribed or invalid.
 */
static cnor_bool_t
attach(void *context, cnor_input_notify_fn_t notify, void *subscriber)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active || cnor_arm_irq_enabled() || !notify || keypad->notify)
    {
        return CNOR_FALSE;
    }
    keypad->notify = notify;
    keypad->subscriber = subscriber;
    return CNOR_TRUE;
}

/**
 * @brief Unsubscribe exactly the installed binding before freeing its storage.
 * @param[in,out] context Active keypad driver with CPU IRQs masked.
 * @param[in] notify Matching callback.
 * @param[in,out] subscriber Matching subscriber state.
 * @return true if detached, false for a foreign binding.
 */
static cnor_bool_t
detach(void *context, cnor_input_notify_fn_t notify, void *subscriber)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active || cnor_arm_irq_enabled() || !notify ||
        keypad->notify != notify || keypad->subscriber != subscriber)
    {
        return CNOR_FALSE;
    }
    keypad->notify = CNOR_NULL;
    keypad->subscriber = CNOR_NULL;
    return CNOR_TRUE;
}

/**
 * @brief Bind the W810 register and interrupt resources while CPU IRQs are masked.
 * @param[in,out] context Inactive caller-owned keypad state.
 * @param[in] device Validated compatible resource description.
 * @return true on successful initialization.
 */
static cnor_bool_t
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
        return CNOR_FALSE;
    }
    keypad->base = (cnor_uintptr_t)reg->value.range.base;
    for (cnor_size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        keypad->previous[row] = CNOR_DB2010_KEYPAD_COLUMN_MASK;
    }
    *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
        CNOR_DB2010_KEYPAD_ENABLE;
    *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX) =
        CNOR_DB2010_KEYPAD_ALL_ROWS;
    keypad->source = (cnor_input_source_t){poll, keypad};
    keypad->notification =
        (cnor_input_notification_t){&keypad->source, ready, attach, detach, keypad};
    keypad->notify = CNOR_NULL;
    keypad->subscriber = CNOR_NULL;
    keypad->deliveries = 0;
    if (!cnor_irq_bind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD, keypad_irq, keypad))
    {
        *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_DISABLE;
        return CNOR_FALSE;
    }
    if (!cnor_db2010_irq_keypad_route(keypad->dispatcher, CNOR_TRUE))
    {
        (void)cnor_irq_unbind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD);
        *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
            CNOR_DB2010_KEYPAD_DISABLE;
        return CNOR_FALSE;
    }
    keypad->active = CNOR_TRUE;
    *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
        CNOR_DB2010_KEYPAD_IRQ_ACK;
    /* Capture initial held keys once; subsequent reads never scan. */
    scan(keypad);
    return CNOR_TRUE;
}

/**
 * @brief Mask the route, disable the scanner and release its IRQ registration.
 * @param[in,out] context Active keypad driver.
 * @return true when stopped, false if not active.
 */
static cnor_bool_t
remove_keypad(void *context)
{
    cnor_db2010_keypad_t *keypad = context;
    if (!keypad || !keypad->active || keypad->notify || cnor_arm_irq_enabled() ||
        !cnor_db2010_irq_keypad_route(keypad->dispatcher, CNOR_FALSE))
    {
        return CNOR_FALSE;
    }
    *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_MATRIX) =
        CNOR_DB2010_KEYPAD_ALL_ROWS;
    *(volatile cnor_uint16_t *)(keypad->base + CNOR_DB2010_KEYPAD_CONTROL) =
        CNOR_DB2010_KEYPAD_DISABLE;
    keypad->active = CNOR_FALSE;
    return cnor_irq_unbind(keypad->dispatcher, CNOR_DB2010_IRQ_KEYPAD);
}

const cnor_driver_t cnor_db2010_keypad_driver = {"cnor,db2010-w810-keypad", probe, remove_keypad};
