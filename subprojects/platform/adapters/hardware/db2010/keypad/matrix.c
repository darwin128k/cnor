/**
 * @file
 * @brief Board-specific mapping from sensed contacts to generic input keys.
 */
#include "adapters/hardware/db2010/keypad/matrix.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief W810 matrix keys in physical row and column order.
 * Unsupported contacts remain unmapped rather than inventing generic key identities.
 */
static const cnor_input_key_t keys[CNOR_DB2010_KEYPAD_ROW_COUNT][CNOR_DB2010_KEYPAD_COLUMN_COUNT] =
    {{CNOR_KEY_3, CNOR_KEY_6, CNOR_KEY_9, CNOR_KEY_HASH, CNOR_KEY_UNKNOWN},
     {CNOR_KEY_SOFT_LEFT, CNOR_KEY_SOFT_RIGHT, CNOR_KEY_BACK, CNOR_KEY_UNKNOWN, CNOR_KEY_UNKNOWN},
     {CNOR_KEY_2, CNOR_KEY_5, CNOR_KEY_8, CNOR_KEY_0, CNOR_KEY_UNKNOWN},
     {CNOR_KEY_1, CNOR_KEY_4, CNOR_KEY_7, CNOR_KEY_STAR, CNOR_KEY_UNKNOWN},
     {CNOR_KEY_DOWN, CNOR_KEY_UP, CNOR_KEY_LEFT, CNOR_KEY_ENTER, CNOR_KEY_RIGHT}};

void
cnor_db2010_keypad_update(cnor_input_t *input, cnor_uint8_t *previous, const cnor_uint8_t *rows,
                          cnor_uint8_t grounded)
{
    if (!input || !previous || !rows)
    {
        return;
    }
    for (cnor_size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        cnor_uint8_t current = rows[row] & CNOR_DB2010_KEYPAD_COLUMN_MASK;
        if (!(grounded & CNOR_DB2010_KEYPAD_POWER_COLUMN))
        {
            current = (cnor_uint8_t)((current & ~CNOR_DB2010_KEYPAD_POWER_COLUMN) |
                                     (previous[row] & CNOR_DB2010_KEYPAD_POWER_COLUMN));
        }
        for (cnor_size_t column = 0; column < CNOR_DB2010_KEYPAD_COLUMN_COUNT; ++column)
        {
            cnor_uint8_t bit = (cnor_uint8_t)(1u << column);
            if (((current ^ previous[row]) & bit) && keys[row][column] != CNOR_KEY_UNKNOWN)
            {
                cnor_input_event_t event = {keys[row][column],
                                            current & bit ? CNOR_KEY_RELEASE : CNOR_KEY_PRESS};
                (void)cnor_input_push(input, &event);
            }
        }
        previous[row] = current;
    }
}
