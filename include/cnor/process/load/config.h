/**
 * @file
 * @brief User address and stack policy for a static executable.
 */
#ifndef CNOR_PROCESS_LOAD_CONFIG_H
#define CNOR_PROCESS_LOAD_CONFIG_H
#include <stdint.h>

/**
 * @brief Loader constraints chosen by a trusted platform or process manager.
 */
struct cnor_process_load_config
{
    /**
     * @brief Required ELF machine identifier.
     */
    uint16_t machine;
    /**
     * @brief Required nonzero power-of-two entry alignment, in bytes.
     */
    uint32_t entry_alignment;
    /**
     * @brief Inclusive permitted user virtual base, page aligned.
     */
    uint64_t user_base;
    /**
     * @brief Exclusive permitted user virtual end, page aligned.
     */
    uint64_t user_end;
    /**
     * @brief First writable user stack page; preceding guard page remains unmapped.
     */
    uint64_t stack_base;
    /**
     * @brief Writable stack length in bytes, nonzero multiple of page size.
     */
    uint64_t stack_bytes;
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
#endif
