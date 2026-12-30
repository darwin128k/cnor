/**
 * @file
 * @brief Native W810i display driver and typed display provider.
 */
#ifndef CNOR_DB2010_LCD_H
#define CNOR_DB2010_LCD_H
#include "cnor/device/driver.h"
#include "cnor/display.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Caller-owned LCD instance; hardware access stays in the driver.
 */
struct cnor_db2010_lcd
{
    /**
     * @brief Mapped PDI register bank base.
     */
    uintptr_t base;
    /**
     * @brief Display interface advertised while the device is active.
     */
    cnor_display_t display;
    /**
     * @brief Whether the backend is active and transfer-ready.
     */
    bool active;
};
/**
 * @brief Alias for LCD driver instance.
 */
typedef struct cnor_db2010_lcd cnor_db2010_lcd_t;

/**
 * @brief Native driver descriptor for the supported modeled panel transport.
 */
extern const cnor_driver_t cnor_db2010_lcd_driver;
#endif
