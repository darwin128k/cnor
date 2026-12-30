/**
 * @file
 * @brief RGB565 rectangle transfer through the modeled W810i PDI/GRAM path.
 */
#include "adapters/hardware/db2010/lcd/lcd.h"
#include "adapters/hardware/db2010/lcd/layout.h"
#include "adapters/hardware/db2010/pdi/register.h"
#include "adapters/hardware/db2010/pdi/pdi.h"
#include "cnor/device.h"

/**
 * @brief Send the inclusive window boundary command and coordinates.
 * @param[in] base Live PDI register bank.
 * @param[in] command Window command selector.
 * @param[in] x Horizontal coordinate in pixels.
 * @param[in] y Vertical coordinate in pixels.
 * @return true on synchronous completion.
 */
static bool
window(uintptr_t base, uint8_t command, uint32_t x, uint32_t y)
{
    uint8_t packet[CNOR_DB2010_LCD_WINDOW_BYTES] = {command, (uint8_t)x, (uint8_t)y};
    return cnor_db2010_pdi_send(base, packet, sizeof(packet), CNOR_DB2010_LCD_WINDOW_DATA_BITS);
}

/**
 * @brief Transfer validated packed pixels to a panel RAM rectangle.
 * @param[in,out] context Active LCD state.
 * @param[in] region Validated destination rectangle.
 * @param[in] image Validated RGB565 little-endian source rows.
 * @return true once all pixels have been sent, false on transport failure.
 */
static bool
present(void *context, const cnor_display_region_t *region, const cnor_display_image_t *image)
{
    cnor_db2010_lcd_t *lcd = context;
    uint8_t command = CNOR_DB2010_LCD_WRITE;
    if (!lcd->active || !window(lcd->base, CNOR_DB2010_LCD_START, region->x, region->y) ||
        !window(lcd->base, CNOR_DB2010_LCD_END, region->x + region->width - 1u,
                region->y + region->height - 1u) ||
        !cnor_db2010_pdi_send(lcd->base, &command, sizeof(command), 0))
    {
        return false;
    }
    uint8_t packet[CNOR_DB2010_PDI_PACKET_BYTES];
    for (uint32_t y = 0; y < region->height; ++y)
    {
        const uint8_t *row = image->pixels + y * image->stride;
        uint32_t x = 0;
        while (x < region->width)
        {
            size_t n = 0;
            while (x < region->width && n < sizeof(packet))
            {
                size_t pixel = (size_t)x * CNOR_PIXEL_RGB565_BYTES;
                /* The core's RGB565 is little-endian; the panel receives high byte first. */
                packet[n++] = row[pixel + 1u];
                packet[n++] = row[pixel];
                ++x;
            }
            if (!cnor_db2010_pdi_send(lcd->base, packet, n, ((uint32_t)1u << n) - 1u))
            {
                return false;
            }
        }
    }
    return true;
}

/**
 * @brief Activate the native PDI provider from an explicit resource description.
 * @param[in,out] context Writable driver instance, inactive before invocation.
 * @param[in] device Validated compatible device description.
 * @return true when the register bank and transport are ready.
 */
static bool
probe(void *context, const cnor_device_t *device)
{
    cnor_db2010_lcd_t *lcd = context;
    const cnor_resource_t *reg = cnor_device_resource(device, CNOR_RESOURCE_MMIO, "registers");
    if (!lcd || !reg || reg->value.range.base != CNOR_DB2010_PDI_BASE ||
        reg->value.range.size < CNOR_DB2010_PDI_EXTENT || lcd->active)
    {
        return false;
    }
    lcd->base = (uintptr_t)reg->value.range.base;
    if (!cnor_db2010_pdi_init(lcd->base))
    {
        return false;
    }
    lcd->display = (cnor_display_t){
        {CNOR_DB2010_LCD_WIDTH, CNOR_DB2010_LCD_HEIGHT, CNOR_PIXEL_RGB565}, present, lcd};
    lcd->active = true;
    return true;
}

/**
 * @brief Quiesce the packet transport, leaving the last panel image intact.
 * @param[in,out] context Active driver state.
 * @return true on idle, false if teardown must be retried.
 */
static bool
remove_lcd(void *context)
{
    cnor_db2010_lcd_t *lcd = context;
    if (!lcd || !lcd->active || !cnor_db2010_pdi_wait(lcd->base))
    {
        return false;
    }
    lcd->active = false;
    return true;
}

const cnor_driver_t cnor_db2010_lcd_driver = {"cnor,db2010-w810-pio", probe, remove_lcd};
