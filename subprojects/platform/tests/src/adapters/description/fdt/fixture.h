/**
 * @file
 * @brief Reproducible compiled board fixture for parser tests.
 */
#ifndef CNOR_TEST_FDT_FIXTURE_H
#define CNOR_TEST_FDT_FIXTURE_H

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Compiled version-17 board fixture.
 */
extern const uint8_t cnor_test_fdt[];
/**
 * @brief Length of the compiled fixture, in bytes.
 */
extern const size_t cnor_test_fdt_size;

#endif /* CNOR_TEST_FDT_FIXTURE_H */
