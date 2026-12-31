/**
 * @file
 * @brief Normalize W810 contact samples without accessing hardware.
 */
#ifndef CNOR_DB2010_KEYPAD_MATRIX_H
#define CNOR_DB2010_KEYPAD_MATRIX_H

#include "adapters/hardware/db2010/keypad/register.h"
#include "cnor/dev/input.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Convert active-low contact changes into normalized transitions.
 * The state of column zero is retained while it is grounded by the power key;
 * the independent power contact and unsupported auxiliary keys are not reported.
 * @param[in,out] input Initialized serialized event queue.
 * @param[in,out] previous Five prior active-low row samples, initially all high.
 * @param[in] rows Five current active-low row samples.
 * @param[in] grounded Active-low all-rows-high sample for shared power detection.
 */
void
cnor_db2010_keypad_update(cnor_dev_input_t *input, lh_uint8_t *previous, const lh_uint8_t *rows,
                          lh_uint8_t grounded);

#endif /* CNOR_DB2010_KEYPAD_MATRIX_H */
