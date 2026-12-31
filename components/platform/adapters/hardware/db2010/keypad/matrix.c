/**
 * @file
 * @brief Board-specific mapping from sensed contacts to generic input keys.
 */
#include "adapters/hardware/db2010/keypad/matrix.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief W810 matrix keys in physical row and column order.
 * Unsupported contacts remain unmapped rather than inventing generic key identities.
 */
static const cnor_dev_input_key_t
    keys[CNOR_DB2010_KEYPAD_ROW_COUNT][CNOR_DB2010_KEYPAD_COLUMN_COUNT] = {
        {CNOR_DEV_INPUT_KEY_3, CNOR_DEV_INPUT_KEY_6, CNOR_DEV_INPUT_KEY_9, CNOR_DEV_INPUT_KEY_HASH,
         CNOR_DEV_INPUT_KEY_UNKNOWN},
        {CNOR_DEV_INPUT_KEY_SOFT_LEFT, CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_KEY_BACK,
         CNOR_DEV_INPUT_KEY_UNKNOWN, CNOR_DEV_INPUT_KEY_UNKNOWN},
        {CNOR_DEV_INPUT_KEY_2, CNOR_DEV_INPUT_KEY_5, CNOR_DEV_INPUT_KEY_8, CNOR_DEV_INPUT_KEY_0,
         CNOR_DEV_INPUT_KEY_UNKNOWN},
        {CNOR_DEV_INPUT_KEY_1, CNOR_DEV_INPUT_KEY_4, CNOR_DEV_INPUT_KEY_7, CNOR_DEV_INPUT_KEY_STAR,
         CNOR_DEV_INPUT_KEY_UNKNOWN},
        {CNOR_DEV_INPUT_KEY_DOWN, CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_KEY_LEFT,
         CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_KEY_RIGHT}};

void
cnor_db2010_keypad_update(cnor_dev_input_t *input, lh_uint8_t *previous, const lh_uint8_t *rows,
                          lh_uint8_t grounded)
{
    if (!input || !previous || !rows)
    {
        return;
    }
    for (lh_size_t row = 0; row < CNOR_DB2010_KEYPAD_ROW_COUNT; ++row)
    {
        lh_uint8_t current = rows[row] & CNOR_DB2010_KEYPAD_COLUMN_MASK;
        if (!(grounded & CNOR_DB2010_KEYPAD_POWER_COLUMN))
        {
            current = (lh_uint8_t)((current & ~CNOR_DB2010_KEYPAD_POWER_COLUMN) |
                                   (previous[row] & CNOR_DB2010_KEYPAD_POWER_COLUMN));
        }
        for (lh_size_t column = 0; column < CNOR_DB2010_KEYPAD_COLUMN_COUNT; ++column)
        {
            lh_uint8_t bit = (lh_uint8_t)(1u << column);
            if (((current ^ previous[row]) & bit) &&
                keys[row][column] != CNOR_DEV_INPUT_KEY_UNKNOWN)
            {
                cnor_dev_input_event_t event = {keys[row][column],
                                                current & bit ? CNOR_DEV_INPUT_ACTION_RELEASE
                                                              : CNOR_DEV_INPUT_ACTION_PRESS};
                (void)cnor_dev_input_push(input, &event);
            }
        }
        previous[row] = current;
    }
}
