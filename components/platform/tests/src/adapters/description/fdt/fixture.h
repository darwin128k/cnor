/**
 * @file
 * @brief Reproducible compiled board fixture for parser tests.
 */
#ifndef CNOR_TEST_FDT_FIXTURE_H
#define CNOR_TEST_FDT_FIXTURE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Compiled version-17 board fixture.
 */
extern const lh_u8_t cnor_test_fdt[];
/**
 * @brief Length of the compiled fixture, in bytes.
 */
extern const lh_usize_t cnor_test_fdt_size;

#endif /* CNOR_TEST_FDT_FIXTURE_H */
