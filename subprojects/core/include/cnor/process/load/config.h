/**
 * @file
 * @brief User address and stack policy for a static executable.
 */
#ifndef CNOR_PROCESS_LOAD_CONFIG_H
#define CNOR_PROCESS_LOAD_CONFIG_H

#include "cnor/types/numeric.h"

/**
 * @brief Loader constraints chosen by a trusted platform or process manager.
 */
struct cnor_process_load_config
{
    /**
     * @brief Required ELF machine identifier.
     */
    cnor_uint16_t machine;
    /**
     * @brief Required nonzero power-of-two entry alignment, in bytes.
     */
    cnor_uint32_t entry_alignment;
    /**
     * @brief Inclusive permitted user virtual base, page aligned.
     */
    cnor_uint64_t user_base;
    /**
     * @brief Exclusive permitted user virtual end, page aligned.
     */
    cnor_uint64_t user_end;
    /**
     * @brief First writable user stack page; preceding guard page remains unmapped.
     */
    cnor_uint64_t stack_base;
    /**
     * @brief Writable stack length in bytes, nonzero multiple of page size.
     */
    cnor_uint64_t stack_bytes;
    /**
     * @brief Borrowed exclusive native root.
     */
    void *native;
    /**
     * @brief Borrowed exclusive native continuation storage.
     */
    void *continuation;
    /**
     * @brief Trusted syscall caller state.
     */
    void *context;
};
/**
 * @brief Alias for trusted load policy.
 */
typedef struct cnor_process_load_config cnor_process_load_config_t;

#endif /* CNOR_PROCESS_LOAD_CONFIG_H */
