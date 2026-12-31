/**
 * @file
 * @brief Decoded static ELF32 program segment, independent of host alignment.
 */
#ifndef CNOR_ELF32_SEGMENT_H
#define CNOR_ELF32_SEGMENT_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validated loadable segment.
 */
struct cnor_elf32_segment
{
    /**
     * @brief Byte offset in the executable file.
     */
    cnor_uint32_t offset;
    /**
     * @brief First virtual byte address.
     */
    cnor_uint32_t address;
    /**
     * @brief Number of initialized bytes from the file.
     */
    cnor_uint32_t file_bytes;
    /**
     * @brief Number of virtual bytes including zero-filled tail.
     */
    cnor_uint32_t memory_bytes;
    /**
     * @brief Whether writes are permitted.
     */
    cnor_bool_t writable;
    /**
     * @brief Whether this segment is declared executable.
     */
    cnor_bool_t executable;
};
/**
 * @brief Alias for one decoded loadable segment.
 */
typedef struct cnor_elf32_segment cnor_elf32_segment_t;

#endif /* CNOR_ELF32_SEGMENT_H */
