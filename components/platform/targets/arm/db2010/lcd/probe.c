/**
 * @file
 * @brief Firmware-free LCD smoke fixture using the common display service contract.
 */
#include "targets/arm/db2010/lcd/probe.h"
#include "targets/arm/db2010/lcd/pattern.h"
#include "adapters/hardware/db2010/lcd/lcd.h"
#include "adapters/hardware/db2010/lcd/layout.h"
#include "adapters/hardware/db2010/pdi/register.h"
#include "cnor/dev/binding.h"
#include "cnor/dev/display/contract.h"
#include "cnor/service.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"
#include "lh/null.h"

/**
 * @brief Full-screen test source; no frame allocation is required by the driver.
 */
static lh_uint8_t
    frame[CNOR_DB2010_LCD_WIDTH * CNOR_DB2010_LCD_HEIGHT * LH_DRAW_PIXEL_RGB565_BYTES];

/**
 * @brief Independent padded source rows for a small partial update.
 */
static lh_uint8_t
    overlay[(CNOR_DB2010_LCD_OVERLAY_WIDTH * LH_DRAW_PIXEL_RGB565_BYTES + CNOR_DB2010_LCD_PADDING) *
            CNOR_DB2010_LCD_OVERLAY_HEIGHT];

/**
 * @brief Store one canonical little-endian RGB565 pixel.
 * @param[out] destination Writable two-byte pixel.
 * @param[in] color Encoded RGB565 word.
 */
static void
pixel(lh_uint8_t *destination, lh_uint16_t color)
{
    destination[0] = (lh_uint8_t)color;
    destination[1] = (lh_uint8_t)(color >> CNOR_DB2010_PDI_BYTE_BITS);
}

/**
 * @brief Present diagnostic quadrants, then a smaller yellow rectangle.
 * @param[in] display Live typed display provider.
 * @return true only when both transfers succeed.
 */
static lh_bool_t
draw(const cnor_dev_display_t *display)
{
    lh_size_t stride = CNOR_DB2010_LCD_WIDTH * LH_DRAW_PIXEL_RGB565_BYTES;
    for (lh_uint32_t y = 0; y < CNOR_DB2010_LCD_HEIGHT; ++y)
    {
        for (lh_uint32_t x = 0; x < CNOR_DB2010_LCD_WIDTH; ++x)
        {
            lh_uint16_t color =
                y < CNOR_DB2010_LCD_HEIGHT / 2u
                    ? (x < CNOR_DB2010_LCD_WIDTH / 2u ? CNOR_DB2010_LCD_RED : CNOR_DB2010_LCD_GREEN)
                    : (x < CNOR_DB2010_LCD_WIDTH / 2u ? CNOR_DB2010_LCD_BLUE
                                                      : CNOR_DB2010_LCD_WHITE);
            pixel(frame + y * stride + x * LH_DRAW_PIXEL_RGB565_BYTES, color);
        }
    }
    cnor_dev_display_region_t whole = {0, 0, CNOR_DB2010_LCD_WIDTH, CNOR_DB2010_LCD_HEIGHT};
    cnor_dev_display_image_t image = {frame, sizeof(frame), stride, LH_DRAW_PIXEL_RGB565};
    if (!cnor_dev_display_present(display, &whole, &image))
    {
        return LH_FALSE;
    }
    stride = CNOR_DB2010_LCD_OVERLAY_WIDTH * LH_DRAW_PIXEL_RGB565_BYTES + CNOR_DB2010_LCD_PADDING;
    for (lh_uint32_t y = 0; y < CNOR_DB2010_LCD_OVERLAY_HEIGHT; ++y)
    {
        for (lh_uint32_t x = 0; x < CNOR_DB2010_LCD_OVERLAY_WIDTH; ++x)
        {
            pixel(overlay + y * stride + x * LH_DRAW_PIXEL_RGB565_BYTES, CNOR_DB2010_LCD_YELLOW);
        }
    }
    cnor_dev_display_region_t tile = {CNOR_DB2010_LCD_OVERLAY_X, CNOR_DB2010_LCD_OVERLAY_Y,
                                      CNOR_DB2010_LCD_OVERLAY_WIDTH,
                                      CNOR_DB2010_LCD_OVERLAY_HEIGHT};
    image = (cnor_dev_display_image_t){overlay, sizeof(overlay), stride, LH_DRAW_PIXEL_RGB565};
    return cnor_dev_display_present(display, &tile, &image);
}

lh_bool_t
cnor_db2010_lcd_probe(void)
{
    const char *compatible[] = {"cnor,db2010-w810-pio"};
    cnor_dev_resource_t resource = {"registers",
                                    CNOR_DEV_RESOURCE_MMIO,
                                    {.range = {CNOR_DB2010_PDI_BASE, CNOR_DB2010_PDI_EXTENT}}};
    cnor_dev_t device = {CNOR_DB2010_LCD_DEVICE, compatible, 1, &resource, 1};
    const cnor_dev_driver_t *drivers[] = {&cnor_db2010_lcd_driver};
    cnor_dev_binding_t binding = {0};
    cnor_db2010_lcd_t lcd = {0};
    if (cnor_dev_bind(&binding, &device, drivers, 1, &lcd) != CNOR_DEV_BINDING_OK)
    {
        return LH_FALSE;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *slots[2];
    cnor_service_t board = {CNOR_DB2010_LCD_BOARD_SERVICE, 0, LH_NULL, 0, LH_NULL, 0};
    cnor_service_capability_t capability = {CNOR_DEV_DISPLAY_CONTRACT, CNOR_DEV_DISPLAY_VERSION,
                                            &lcd.display};
    cnor_service_t screen = {CNOR_DB2010_LCD_DISPLAY_SERVICE, board.id, LH_NULL, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    if (!cnor_service_init(&registry, slots, sizeof(slots) / sizeof(slots[0])) ||
        cnor_service_publish(&registry, &board) != CNOR_SERVICE_OK)
    {
        (void)cnor_dev_unbind(&binding);
        return LH_FALSE;
    }
    if (cnor_service_publish(&registry, &screen) != CNOR_SERVICE_OK)
    {
        (void)cnor_service_withdraw(&registry, board.id);
        (void)cnor_dev_unbind(&binding);
        return LH_FALSE;
    }
    lh_bool_t ok = cnor_service_acquire(&registry, screen.id, CNOR_DEV_DISPLAY_CONTRACT,
                                        CNOR_DEV_DISPLAY_VERSION, &lease) == CNOR_SERVICE_OK;
    if (ok)
    {
        const cnor_dev_display_t *display = cnor_service_interface(&lease);
        ok = display && draw(display) &&
             cnor_service_withdraw(&registry, screen.id) == CNOR_SERVICE_BUSY;
    }
    if (!cnor_service_release(&lease) ||
        cnor_service_withdraw(&registry, screen.id) != CNOR_SERVICE_OK ||
        cnor_service_withdraw(&registry, board.id) != CNOR_SERVICE_OK)
    {
        return LH_FALSE;
    }
    lh_bool_t stopped = cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK;
    return ok && stopped;
}
