/**
 * @file
 * @brief Optional bounded ELF32 little-endian static image parser.
 */
#ifndef LH_ELF32_H
#define LH_ELF32_H

#include "lh/elf32/state.h"
#include "lh/elf32/segment.h"

/**
 * @brief Validate a bounded static executable for an explicitly selected target.
 * @param[out] image Writable view, unchanged on failure.
 * @param[in] bytes Borrowed immutable file, live until image is discarded.
 * @param[in] size File length in bytes.
 * @param[in] machine Required target ELF machine identifier, independent of host.
 * @return true for a supported well-formed static executable.
 *
 * Supports little-endian ELF32 ET_EXEC with PT_LOAD and PT_NULL only.
 * Rejects conflicting/overlapping ranges, writable-executable segments,
 * truncated tables, overflowing addresses and entry outside executable file bytes.
 * No sections, relocations, interpreter, TLS or dynamic linking are used.
 */
lh_bool_t
lh_elf32_open(lh_elf32_t *image, const lh_uint8_t *bytes, lh_size_t size, lh_uint16_t machine);

/**
 * @brief Obtain a loadable program header by its original table index.
 * @param[in] image Validated immutable view.
 * @param[in] index Program header index.
 * @param[out] segment Writable decoded segment, unchanged on failure.
 * @return true for a validated loadable entry; false for PT_NULL or invalid arguments.
 */
lh_bool_t
lh_elf32_segment(const lh_elf32_t *image, lh_size_t index, lh_elf32_segment_t *segment);

#endif /* LH_ELF32_H */
