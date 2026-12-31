/**
 * @file
 * @brief Optional bounded ELF32 little-endian static image parser.
 */
#ifndef CNOR_ELF32_H
#define CNOR_ELF32_H

#include "cnor/elf32/state.h"
#include "cnor/elf32/segment.h"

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
cnor_bool_t
cnor_elf32_open(cnor_elf32_t *image, const cnor_uint8_t *bytes, cnor_size_t size,
                cnor_uint16_t machine);

/**
 * @brief Obtain a loadable program header by its original table index.
 * @param[in] image Validated immutable view.
 * @param[in] index Program header index.
 * @param[out] segment Writable decoded segment, unchanged on failure.
 * @return true for a validated loadable entry; false for PT_NULL or invalid arguments.
 */
cnor_bool_t
cnor_elf32_segment(const cnor_elf32_t *image, cnor_size_t index, cnor_elf32_segment_t *segment);

#endif /* CNOR_ELF32_H */
