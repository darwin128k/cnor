/**
 * @file
 * @brief Shared bounded synthetic ELF32 fixture for hosted tests.
 */
#ifndef LH_TEST_ELF32_FIXTURE_H
#define LH_TEST_ELF32_FIXTURE_H

#include <stdint.h>
#include "lh/elf32/layout.h"
#include <stddef.h>

/**
 * @brief File length of the valid static fixture.
 */
#ifndef LH_TEST_ELF_BYTES
#    define LH_TEST_ELF_BYTES 0x2010u

#endif /* LH_TEST_ELF_BYTES */
/**
 * @brief Text virtual base.
 */
#ifndef LH_TEST_ELF_CODE
#    define LH_TEST_ELF_CODE 0x40000000u

#endif /* LH_TEST_ELF_CODE */
/**
 * @brief Writable data virtual base.
 */
#ifndef LH_TEST_ELF_DATA
#    define LH_TEST_ELF_DATA 0x40001000u

#endif /* LH_TEST_ELF_DATA */
/**
 * @brief File offset of text.
 */
#ifndef LH_TEST_ELF_CODE_OFFSET
#    define LH_TEST_ELF_CODE_OFFSET 0x1000u

#endif /* LH_TEST_ELF_CODE_OFFSET */
/**
 * @brief File offset of data.
 */
#ifndef LH_TEST_ELF_DATA_OFFSET
#    define LH_TEST_ELF_DATA_OFFSET 0x2000u

#endif /* LH_TEST_ELF_DATA_OFFSET */

/**
 * @brief Build the bounded valid test file.
 * @param[out] bytes Writable array of LH_TEST_ELF_BYTES bytes.
 */
void
lh_test_elf_fixture(uint8_t *bytes);

/**
 * @brief Encode a little-endian fixture halfword.
 * @param[out] bytes Two writable bytes.
 * @param[in] value Unsigned value.
 */
void
lh_test_elf_write16(uint8_t *bytes, uint16_t value);

/**
 * @brief Encode a little-endian fixture word.
 * @param[out] bytes Four writable bytes.
 * @param[in] value Unsigned value.
 */
void
lh_test_elf_write32(uint8_t *bytes, uint32_t value);

#endif /* LH_TEST_ELF32_FIXTURE_H */
