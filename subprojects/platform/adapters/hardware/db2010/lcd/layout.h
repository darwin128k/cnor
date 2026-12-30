/**
 * @file
 * @brief Geometry and panel command vocabulary of the modeled W810i LCD.
 */
#ifndef CNOR_DB2010_LCD_LAYOUT_H
#define CNOR_DB2010_LCD_LAYOUT_H

/**
 * @brief Visible panel width in pixels.
 */
#ifndef CNOR_DB2010_LCD_WIDTH
#    define CNOR_DB2010_LCD_WIDTH 176u

#endif /* CNOR_DB2010_LCD_WIDTH */

/**
 * @brief Visible panel height in pixels.
 */
#ifndef CNOR_DB2010_LCD_HEIGHT
#    define CNOR_DB2010_LCD_HEIGHT 220u

#endif /* CNOR_DB2010_LCD_HEIGHT */

/**
 * @brief Command selecting the start of the window.
 */
#ifndef CNOR_DB2010_LCD_START
#    define CNOR_DB2010_LCD_START 0x15u

#endif /* CNOR_DB2010_LCD_START */

/**
 * @brief Command selecting the inclusive end of the window.
 */
#ifndef CNOR_DB2010_LCD_END
#    define CNOR_DB2010_LCD_END 0x75u

#endif /* CNOR_DB2010_LCD_END */

/**
 * @brief Command selecting the panel RAM write stream.
 */
#ifndef CNOR_DB2010_LCD_WRITE
#    define CNOR_DB2010_LCD_WRITE 0x5cu

#endif /* CNOR_DB2010_LCD_WRITE */

/**
 * @brief Two data bytes after the command byte.
 */
#ifndef CNOR_DB2010_LCD_WINDOW_DATA_BITS
#    define CNOR_DB2010_LCD_WINDOW_DATA_BITS 6u

#endif /* CNOR_DB2010_LCD_WINDOW_DATA_BITS */

/**
 * @brief Command and two coordinate bytes.
 */
#ifndef CNOR_DB2010_LCD_WINDOW_BYTES
#    define CNOR_DB2010_LCD_WINDOW_BYTES 3u

#endif /* CNOR_DB2010_LCD_WINDOW_BYTES */

#if CNOR_DB2010_LCD_WIDTH != 176u || CNOR_DB2010_LCD_HEIGHT != 220u
#    error "The W810 model panel dimensions are immutable"

#endif /* CNOR_DB2010_LCD_WIDTH != 176u || CNOR_DB2010_LCD_HEIGHT != 220u */

#endif /* CNOR_DB2010_LCD_LAYOUT_H */
