/**
 * @file
 * @brief Mechanisms shared by all program slots of one composition.
 */
#ifndef CNOR_QEMU_PROGRAM_SLOT_HOST_H
#define CNOR_QEMU_PROGRAM_SLOT_HOST_H

#include "targets/qemu/program/native.h"
#include "cnor/fs/vfs/state.h"
#include "cnor/memory/space.h"
#include "cnor/process/instance/detach.h"
#include "cnor/scheduler/state.h"
#include "cnor/syscall.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Initialized by the composition before the first program starts.
 */
struct cnor_qemu_program_host
{
    /**
     * @brief Borrowed board operations.
     */
    const cnor_qemu_program_native_t *native;
    /**
     * @brief Files that programs are loaded from.
     */
    cnor_fs_vfs_t vfs;
    /**
     * @brief Address-space selector.
     */
    cnor_space_t cpu;
    /**
     * @brief System calls of every program.
     */
    cnor_syscall_t calls;
    /**
     * @brief Scheduler of every program.
     */
    cnor_scheduler_t scheduler;
    /**
     * @brief Interrupts per interval, or zero for cooperative programs.
     */
    lh_u32_t ticks;
    /**
     * @brief Required cleanup of what an ended program still holds.
     */
    cnor_process_detach_fn_t detach;
};
/**
 * @brief Alias for the shared mechanisms.
 */
typedef struct cnor_qemu_program_host cnor_qemu_program_host_t;

#endif /* CNOR_QEMU_PROGRAM_SLOT_HOST_H */
