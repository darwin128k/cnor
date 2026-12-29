/**
 * @file
 * @brief Borrowed user address-space and entry description.
 */
#ifndef CNOR_PROCESS_IMAGE_H
#define CNOR_PROCESS_IMAGE_H
#include "cnor/memory/virtual.h"

/**
 * @brief One prepared user-mode image with a distinct native address space.
 */
struct cnor_process_image
{
    /**
     * @brief Borrowed virtual mapping contract.
     */
    cnor_virtual_t *space;
    /**
     * @brief Borrowed initialized native address-space context.
     */
    void *native;
    /**
     * @brief Entry address in a user-readable, user-read-only mapping.
     */
    uintptr_t entry;
    /**
     * @brief Exclusive top of a writable user stack.
     */
    uintptr_t stack;
    /**
     * @brief Trusted caller state passed to system call handlers.
     */
    void *context;
    /**
     * @brief Exclusive caller-owned native register storage for this image.
     */
    void *continuation;
};
/**
 * @brief Alias for prepared user-mode image.
 */
typedef struct cnor_process_image cnor_process_image_t;
#endif
