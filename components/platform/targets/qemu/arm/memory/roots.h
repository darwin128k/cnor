/**
 * @file
 * @brief Two independent ARM926 page-table roots over board-owned tables.
 */
#ifndef CNOR_QEMU_ARM_MEMORY_ROOTS_H
#define CNOR_QEMU_ARM_MEMORY_ROOTS_H

#include "targets/qemu/arm/memory/layout.h"
#include "targets/qemu/program/native.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/process/process.h"
#include "cnor/memory/virtual.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Stable storage behind the native images; it refers to itself, never copy it.
 */
struct cnor_qemu_arm_roots
{
    /**
     * @brief Native table states.
     */
    cnor_arm_paging_t paging[CNOR_QEMU_PROGRAM_INSTANCES];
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
    cnor_arm_process_context_t contexts[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Images and operations for the common compositions.
     */
    cnor_qemu_program_native_t native;
};
/**
 * @brief Alias for the ARM926 page-table roots.
 */
typedef struct cnor_qemu_arm_roots cnor_qemu_arm_roots_t;

/**
 * @brief Clear the board tables and map the kernel image into both roots.
 * @param[out] roots Stable storage; no earlier roots may still be in use.
 * @param[in] layout Board-specific identity ranges and tables.
 * @return true on success.
 */
lh_bool_t
cnor_qemu_arm_roots_init(cnor_qemu_arm_roots_t *roots, const cnor_qemu_arm_memory_t *layout);

/**
 * @brief Map one device page for the supervisor into both roots.
 * @param[in,out] roots Initialized inactive roots.
 * @param[in] base Page-aligned device base.
 * @return true on success.
 *
 * An interrupt or a system call finds its device only through the root of the
 * running program.
 */
lh_bool_t
cnor_qemu_arm_roots_map_device(cnor_qemu_arm_roots_t *roots, lh_uaddr_t base);

#endif /* CNOR_QEMU_ARM_MEMORY_ROOTS_H */
