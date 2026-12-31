/**
 * @file
 * @brief Two independent page-table roots over the static multiboot tables.
 */
#ifndef CNOR_X86_TARGET_ROOTS_H
#define CNOR_X86_TARGET_ROOTS_H

#include "targets/qemu/program/native.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/process/process.h"
#include "cnor/memory/virtual.h"
#include "lh/core/bool.h"

/**
 * @brief Stable storage behind the native images; it refers to itself, never copy it.
 */
struct cnor_qemu_x86_roots
{
    /**
     * @brief Native table states.
     */
    cnor_x86_paging_t paging[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Table operations of the virtual spaces.
     */
    cnor_virtual_backend_t backends[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Virtual spaces with the kernel mapped for the supervisor.
     */
    cnor_virtual_t spaces[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Native user continuations.
     */
    cnor_x86_process_context_t contexts[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Images and operations for the common compositions.
     */
    cnor_qemu_program_native_t native;
};
/**
 * @brief Alias for the multiboot page-table roots.
 */
typedef struct cnor_qemu_x86_roots cnor_qemu_x86_roots_t;

/**
 * @brief Clear the static tables and map the kernel image into both roots.
 * @param[out] roots Stable storage; no earlier roots may still be in use.
 * @return true on success.
 */
lh_bool_t
cnor_qemu_x86_roots_init(cnor_qemu_x86_roots_t *roots);

#endif /* CNOR_X86_TARGET_ROOTS_H */
