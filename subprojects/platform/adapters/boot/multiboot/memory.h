/**
 * @file
 * @brief Decode the Multiboot v1 memory map.
 *
 * The parser works with bytes and caller-owned storage, independent of CPU mode.
 */
#ifndef CNOR_MULTIBOOT_MEMORY_H
#define CNOR_MULTIBOOT_MEMORY_H
#include "cnor/memory/range.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Read an unaligned 32-bit little-endian value.
 * @param[in] data Four readable bytes.
 * @return Decoded unsigned value.
 */
uint32_t
cnor_multiboot_read_u32(const uint8_t *data);

/**
 * @brief Translate memory map records into normalized CNOR ranges.
 * @param[in] data Readable map byte array.
 * @param[in] length Length of the array in bytes.
 * @param[out] ranges Caller-owned writable range storage.
 * @param[in] capacity Number of range slots.
 * @param[out] count Number of valid ranges; zero on failure.
 * @return true on success, false for invalid or overlapping records or inadequate capacity.
 *
 * Records are sorted before returning. Unknown classifications are reserved.
 * This is a physical map, not an allocator's free-list.
 */
bool
cnor_multiboot_memory_decode(const uint8_t *data, size_t length, cnor_memory_range_t *ranges,
                             size_t capacity, size_t *count);
#endif
