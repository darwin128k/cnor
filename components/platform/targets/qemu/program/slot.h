/**
 * @file
 * @brief Reusable storage for one program at a time over one board root.
 */
#ifndef CNOR_QEMU_PROGRAM_SLOT_H
#define CNOR_QEMU_PROGRAM_SLOT_H

#include "targets/qemu/program/slot/host.h"
#include "targets/qemu/program/image.h"
#include "cnor/memory/physical.h"
#include "cnor/process/instance.h"
#include "cnor/user/memory/access.h"
#include "lh/core/bool.h"

/**
 * @brief Pages, process and checked memory access of one program.
 */
struct cnor_qemu_program_slot
{
    /**
     * @brief Borrowed native root and continuation.
     */
    const cnor_process_image_t *image;
    /**
     * @brief Borrowed address-space selector.
     */
    const cnor_space_t *cpu;
    /**
     * @brief Page ownership records.
     */
    cnor_process_page_t records[CNOR_QEMU_PROGRAM_PAGES];
    /**
     * @brief Owned private pages.
     */
    cnor_process_pages_t pages;
    /**
     * @brief Managed process.
     */
    cnor_process_instance_t instance;
    /**
     * @brief Checked user memory for the system calls of the program.
     */
    cnor_user_memory_access_t access;
};
/**
 * @brief Alias for one program slot.
 */
typedef struct cnor_qemu_program_slot cnor_qemu_program_slot_t;

/**
 * @brief Prepare an empty slot.
 * @param[out] slot Stable storage, live as long as its programs.
 * @param[in,out] physical Initialized allocator of identity-accessible frames.
 * @param[in] image Prepared inactive native image, not used by another slot.
 * @param[in] cpu Address-space selector of the host.
 * @return true on valid input.
 */
lh_bool_t
cnor_qemu_program_slot_init(cnor_qemu_program_slot_t *slot, cnor_physical_t *physical,
                            const cnor_process_image_t *image, const cnor_space_t *cpu);

/**
 * @brief Load a program file, create its process and register it.
 * @param[in,out] slot Initialized slot whose previous program was reaped.
 * @param[in,out] host Initialized shared mechanisms.
 * @param[in] path Trusted absolute path.
 * @param[in,out] context Borrowed state for the system calls and the cleanup.
 * @return Registered process, or NULL with released pages.
 */
cnor_process_instance_t *
cnor_qemu_program_slot_start(cnor_qemu_program_slot_t *slot, cnor_qemu_program_host_t *host,
                             const char *path, void *context);

#endif /* CNOR_QEMU_PROGRAM_SLOT_H */
