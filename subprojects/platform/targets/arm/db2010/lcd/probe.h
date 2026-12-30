/**
 * @file
 * @brief Optional W810i panel service and native pixel transport probe.
 */
#ifndef CNOR_DB2010_LCD_PROBE_H
#define CNOR_DB2010_LCD_PROBE_H

#include "cnor/types/boolean.h"

/**
 * @brief Bind and publish the LCD, draw a full frame and an independent padded update.
 * @return true on successful transfer and clean service/driver teardown.
 * The model's host observer separately verifies every retained panel pixel.
 */
cnor_bool_t
cnor_db2010_lcd_probe(void);

#endif /* CNOR_DB2010_LCD_PROBE_H */
