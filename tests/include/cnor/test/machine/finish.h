/**
 * @file
 * @brief Contract for the end of a test run on a machine.
 */
#ifndef CNOR_TEST_MACHINE_FINISH_H
#define CNOR_TEST_MACHINE_FINISH_H

#include "lh/core/bool.h"

/**
 * @brief Tell the outside world the result and end the machine.
 *
 * It may return on a board that cannot be switched off.
 * @param[in,out] context Board state.
 * @param[in] passed Whether at least one case ran and none failed.
 */
typedef void (*cnor_test_machine_finish_fn_t)(void *context, lh_bool_t passed);

#endif /* CNOR_TEST_MACHINE_FINISH_H */
