/**
 * @file
 * @brief Distinct RGB565 smoke-test image and padded overlay geometry.
 */
#ifndef CNOR_DB2010_LCD_PATTERN_H
#define CNOR_DB2010_LCD_PATTERN_H

/**
 * @brief Red quadrant RGB565 word.
 */
#ifndef CNOR_DB2010_LCD_RED
#    define CNOR_DB2010_LCD_RED 0xf800u

#endif /* CNOR_DB2010_LCD_RED */

/**
 * @brief Green quadrant RGB565 word.
 */
#ifndef CNOR_DB2010_LCD_GREEN
#    define CNOR_DB2010_LCD_GREEN 0x07e0u

#endif /* CNOR_DB2010_LCD_GREEN */

/**
 * @brief Blue quadrant RGB565 word.
 */
#ifndef CNOR_DB2010_LCD_BLUE
#    define CNOR_DB2010_LCD_BLUE 0x001fu

#endif /* CNOR_DB2010_LCD_BLUE */

/**
 * @brief White quadrant RGB565 word.
 */
#ifndef CNOR_DB2010_LCD_WHITE
#    define CNOR_DB2010_LCD_WHITE 0xffffu

#endif /* CNOR_DB2010_LCD_WHITE */

/**
 * @brief Yellow overlay RGB565 word.
 */
#ifndef CNOR_DB2010_LCD_YELLOW
#    define CNOR_DB2010_LCD_YELLOW 0xffe0u

#endif /* CNOR_DB2010_LCD_YELLOW */

/**
 * @brief Overlay left edge in pixels.
 */
#ifndef CNOR_DB2010_LCD_OVERLAY_X
#    define CNOR_DB2010_LCD_OVERLAY_X 72u

#endif /* CNOR_DB2010_LCD_OVERLAY_X */

/**
 * @brief Overlay top edge in pixels.
 */
#ifndef CNOR_DB2010_LCD_OVERLAY_Y
#    define CNOR_DB2010_LCD_OVERLAY_Y 98u

#endif /* CNOR_DB2010_LCD_OVERLAY_Y */

/**
 * @brief Overlay width in pixels.
 */
#ifndef CNOR_DB2010_LCD_OVERLAY_WIDTH
#    define CNOR_DB2010_LCD_OVERLAY_WIDTH 32u

#endif /* CNOR_DB2010_LCD_OVERLAY_WIDTH */

/**
 * @brief Overlay height in pixels.
 */
#ifndef CNOR_DB2010_LCD_OVERLAY_HEIGHT
#    define CNOR_DB2010_LCD_OVERLAY_HEIGHT 24u

#endif /* CNOR_DB2010_LCD_OVERLAY_HEIGHT */

/**
 * @brief Deliberate extra source row padding in bytes.
 */
#ifndef CNOR_DB2010_LCD_PADDING
#    define CNOR_DB2010_LCD_PADDING 4u

#endif /* CNOR_DB2010_LCD_PADDING */

/**
 * @brief Probe provider service identity.
 */
#ifndef CNOR_DB2010_LCD_BOARD_SERVICE
#    define CNOR_DB2010_LCD_BOARD_SERVICE 1u

#endif /* CNOR_DB2010_LCD_BOARD_SERVICE */

/**
 * @brief Probe display service identity.
 */
#ifndef CNOR_DB2010_LCD_DISPLAY_SERVICE
#    define CNOR_DB2010_LCD_DISPLAY_SERVICE 2u

#endif /* CNOR_DB2010_LCD_DISPLAY_SERVICE */

/**
 * @brief Board LCD device description identity.
 */
#ifndef CNOR_DB2010_LCD_DEVICE
#    define CNOR_DB2010_LCD_DEVICE 1u

#endif /* CNOR_DB2010_LCD_DEVICE */

#endif /* CNOR_DB2010_LCD_PATTERN_H */
