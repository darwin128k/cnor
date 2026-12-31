/**
 * @file
 * @brief Borrowed user address-space and entry description.
 */
#ifndef CNOR_PROCESS_IMAGE_H
#define CNOR_PROCESS_IMAGE_H

#include "cnor/memory/virtual.h"
#include "cnor/process/interrupt.h"
#include "cnor/types/address.h"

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
    cnor_uintptr_t entry;
    /**
     * @brief Exclusive top of a writable user stack.
     */
    cnor_uintptr_t stack;
    /**
     * @brief Trusted caller state passed to system call handlers.
     */
    void *context;
    /**
     * @brief Exclusive caller-owned native register storage for this image.
     */
    void *continuation;
    /**
     * @brief Optional timer interrupt policy; NULL keeps user IRQs masked.
     */
    cnor_process_interrupt_fn_t interrupt;
    /**
     * @brief Trusted borrowed interrupt policy state.
     */
    void *interrupt_context;
};
/**
 * @brief Alias for prepared user-mode image.
 */
typedef struct cnor_process_image cnor_process_image_t;

#endif /* CNOR_PROCESS_IMAGE_H */
