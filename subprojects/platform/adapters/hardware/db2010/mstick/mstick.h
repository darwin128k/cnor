/**
 * @file
 * @brief Read-only W810 Memory Stick host driver attached by device resources.
 */
#ifndef CNOR_DB2010_MSTICK_H
#define CNOR_DB2010_MSTICK_H

#include "adapters/storage/mstick/pro.h"
#include "cnor/device/driver.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned exclusive controller and card instance.
 */
struct cnor_db2010_mstick
{
    /**
     * @brief Native controller register base.
     */
    cnor_uintptr_t base;
    /**
     * @brief Native GPIO register base.
     */
    cnor_uintptr_t gpio;
    /**
     * @brief Saved GPIO power register for restoration.
     */
    cnor_uint16_t power;
    /**
     * @brief Saved GPIO detect direction register for restoration.
     */
    cnor_uint16_t direction;
    /**
     * @brief True only while powered and owned by this binding.
     */
    cnor_bool_t active;
    /**
     * @brief Controller-dependent packet transport.
     */
    cnor_mstick_transport_t transport;
    /**
     * @brief Controller-independent card and native block provider.
     */
    cnor_mstick_pro_t card;
};
/**
 * @brief Alias for one bound controller.
 */
typedef struct cnor_db2010_mstick cnor_db2010_mstick_t;

/**
 * @brief Driver for the W810 DB2010 Memory Stick PRO host controller.
 * PIO polling only; no IRQ delivery, DMA or physical-phone verification yet.
 */
extern const cnor_driver_t cnor_db2010_mstick_driver;

#endif /* CNOR_DB2010_MSTICK_H */
