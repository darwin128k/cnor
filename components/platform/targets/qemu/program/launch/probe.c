/**
 * @file
 * @brief Kernel side of the launch fixture: two process slots over two native roots.
 */
#include "targets/qemu/program/launch/probe.h"
#include "targets/qemu/program/launch/layout.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/slot.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/fs/vfs.h"
#include "cnor/sys/process/launch.h"
#include "cnor/sys/user/process.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Maximum scheduler intervals of the whole proof.
 */
#ifndef CNOR_QEMU_LAUNCH_STEPS
#    define CNOR_QEMU_LAUNCH_STEPS 64u
#endif /* CNOR_QEMU_LAUNCH_STEPS */
/**
 * @brief Expected processes in the second slot: child, fault and sleeper.
 */
#ifndef CNOR_QEMU_LAUNCH_CHILDREN
#    define CNOR_QEMU_LAUNCH_CHILDREN 3u
#endif /* CNOR_QEMU_LAUNCH_CHILDREN */
/**
 * @brief Mount points: one per program path.
 */
#ifndef CNOR_QEMU_LAUNCH_MOUNTS
#    define CNOR_QEMU_LAUNCH_MOUNTS 5u
#endif /* CNOR_QEMU_LAUNCH_MOUNTS */

/**
 * @brief Complete independently linked ELF byte range.
 */
extern lh_u8_t cnor_qemu_program_elf[];
/**
 * @brief Exclusive end of ELF file bytes.
 */
extern lh_u8_t cnor_qemu_program_elf_end[];

/**
 * @brief Everything that a new process may do, chosen by the kernel for its path.
 */
struct cnor_qemu_launch_rights
{
    /**
     * @brief Role reported to the program.
     */
    lh_u32_t role;
    /**
     * @brief Programs it may run.
     */
    const cnor_sys_user_process_grant_t *grants;
    /**
     * @brief Number of programs it may run.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for the policy of one program.
 */
typedef struct cnor_qemu_launch_rights cnor_qemu_launch_rights_t;

/**
 * @brief Storage of one process over a board-owned root.
 */
struct cnor_qemu_launch_slot
{
    /**
     * @brief Pages and process of the program.
     */
    cnor_qemu_program_slot_t program;
    /**
     * @brief Launch permissions of the process.
     */
    cnor_sys_user_process_t programs;
    /**
     * @brief Role of the process.
     */
    lh_u32_t role;
    /**
     * @brief Number of processes created here.
     */
    lh_u32_t starts;
};
/**
 * @brief Alias for one process slot.
 */
typedef struct cnor_qemu_launch_slot cnor_qemu_launch_slot_t;

/**
 * @brief Trusted native creation state.
 */
struct cnor_qemu_launch_owner
{
    /**
     * @brief Slots of the first program and of its children.
     */
    cnor_qemu_launch_slot_t slots[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Launcher shared by all processes.
     */
    cnor_sys_process_launch_t launch;
    /**
     * @brief Files, system calls and scheduler of every process.
     */
    cnor_qemu_program_host_t host;
    /**
     * @brief Frames of the first process of each slot, in allocation order.
     */
    lh_u64_t frames[CNOR_QEMU_PROGRAM_PAGES * CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Number of remembered frames.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for the trusted creation state.
 */
typedef struct cnor_qemu_launch_owner cnor_qemu_launch_owner_t;

/**
 * @brief Serve role, yield and exit next to the launch system calls.
 * @param[in,out] context Process slot.
 * @param[in] request Untrusted register arguments.
 * @return Scalar result and native disposition.
 */
static cnor_syscall_result_t
call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_launch_slot_t *slot = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK, 0};
    switch (request->number)
    {
    case CNOR_QEMU_PROGRAM_ROLE:
        result.value = slot->role;
        return result;
    case CNOR_QEMU_PROGRAM_YIELD:
        result.action = CNOR_SYSCALL_YIELD;
        return result;
    case CNOR_QEMU_PROGRAM_EXIT:
        result.action = CNOR_SYSCALL_EXIT;
        result.value = request->first;
        return result;
    default:
        return cnor_sys_user_process_call(&slot->programs, request);
    }
}

/**
 * @brief Give up the children of a process before its frames are released.
 * @param[in,out] context Process slot.
 * @param[in] image Inactive terminal image.
 * @return true on success.
 */
static lh_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_launch_slot_t *slot = context;
    return slot->program.cpu->active != image->native &&
           cnor_sys_user_process_close_all(&slot->programs);
}

/**
 * @brief Create the process of one launch job.
 * @param[in,out] context Trusted creation state.
 * @param[in] index Slot index.
 * @param[in] path Permitted path.
 * @param[in] argument Terminated argument of the job.
 * @param[in] rights Policy of the program.
 * @return Registered process, or NULL with released pages.
 */
static cnor_process_instance_t *
start(void *context, lh_usize_t index, const char *path, const char *argument, const void *rights)
{
    cnor_qemu_launch_owner_t *owner = context;
    cnor_qemu_launch_slot_t *slot = &owner->slots[index];
    const cnor_qemu_launch_rights_t *policy = rights;
    slot->role = policy->role;
    if (!cnor_sys_user_process_init(&slot->programs, &owner->launch, policy->grants, policy->count,
                                    argument, &slot->program.access))
    {
        return lh_null;
    }
    cnor_process_instance_t *instance =
        cnor_qemu_program_slot_start(&slot->program, &owner->host, path, slot);
    if (!instance)
    {
        return lh_null;
    }
    if (!slot->starts++)
    {
        for (lh_usize_t i = 0; i < slot->program.pages.count; ++i)
        {
            owner->frames[owner->count++] = slot->program.pages.slots[i].physical;
        }
    }
    return instance;
}

/**
 * @brief Run the first program and everything that it launches.
 * @param[in,out] owner Initialized creation state with mounted files.
 * @param[in] jobs Launch jobs for inspection.
 * @param[in] rights Policy of the first program.
 * @return true when the kernel loop ends with the expected records.
 */
static lh_bool_t
execute(cnor_qemu_launch_owner_t *owner, const cnor_sys_process_launch_job_t *jobs,
        const cnor_qemu_launch_rights_t *rights)
{
    lh_u32_t token = cnor_sys_process_launch_request(&owner->launch, owner, CNOR_QEMU_LAUNCH_PARENT,
                                                     lh_null, rights);
    cnor_scheduler_result_t result = CNOR_SCHEDULER_PROGRESS;
    lh_bool_t clean = token != 0;
    for (lh_usize_t i = 0; i < CNOR_QEMU_LAUNCH_STEPS && result == CNOR_SCHEDULER_PROGRESS; ++i)
    {
        clean = cnor_sys_process_launch_serve(&owner->launch) && clean;
        result = cnor_scheduler_step(&owner->host.scheduler);
    }
    const cnor_sys_process_launch_job_t *job =
        cnor_sys_process_launch_find(&owner->launch, owner, token);
    lh_bool_t ok = clean && result == CNOR_SCHEDULER_IDLE && job &&
                   job->status == CNOR_SYS_PROCESS_LAUNCH_EXITED &&
                   job->code == CNOR_QEMU_PROGRAM_SUCCESS && owner->slots[0].starts == 1u &&
                   owner->slots[1].starts == CNOR_QEMU_LAUNCH_CHILDREN &&
                   cnor_process_instance_session(&owner->slots[1].program.instance)->outcome ==
                       CNOR_PROCESS_CANCELLED &&
                   jobs[1].status == CNOR_SYS_PROCESS_LAUNCH_FREE;
    /* Also take down whatever an unexpected result has left behind. */
    return cnor_sys_process_launch_abandon(&owner->launch, owner) &&
           cnor_sys_process_launch_serve(&owner->launch) && !owner->host.scheduler.count &&
           !owner->host.cpu.active && !owner->slots[0].program.pages.count &&
           !owner->slots[1].program.pages.count && ok;
}

lh_bool_t
cnor_qemu_program_launch_probe(cnor_physical_t *physical, const cnor_qemu_program_native_t *native)
{
    static cnor_qemu_launch_owner_t owner;
    static const cnor_qemu_launch_rights_t child = {CNOR_QEMU_PROGRAM_EXIT_ONLY, lh_null, 0};
    static const cnor_qemu_launch_rights_t fault = {CNOR_QEMU_PROGRAM_FAULT, lh_null, 0};
    static const cnor_qemu_launch_rights_t sleeper = {CNOR_QEMU_PROGRAM_SUSPEND, lh_null, 0};
    static const cnor_sys_user_process_grant_t grants[] = {{CNOR_QEMU_LAUNCH_CHILD, &child},
                                                           {CNOR_QEMU_LAUNCH_FAULT, &fault},
                                                           {CNOR_QEMU_LAUNCH_SLEEP, &sleeper},
                                                           {CNOR_QEMU_LAUNCH_BROKEN, &child}};
    static const cnor_qemu_launch_rights_t parent = {CNOR_QEMU_PROGRAM_LAUNCH, grants,
                                                     sizeof(grants) / sizeof(grants[0])};
    static const cnor_syscall_entry_t entries[] = {
        {CNOR_QEMU_PROGRAM_ROLE, call},       {CNOR_QEMU_PROGRAM_YIELD, call},
        {CNOR_QEMU_PROGRAM_EXIT, call},       {CNOR_SYS_USER_PROCESS_RUN, call},
        {CNOR_SYS_USER_PROCESS_WAIT, call},   {CNOR_SYS_USER_PROCESS_STATUS, call},
        {CNOR_SYS_USER_PROCESS_COLLECT, call}};
    /* The files lie on a read-only disk made of the ELF itself. The broken one
     * lacks the first byte. One mount per path separates the permissions. */
    static const char *const names[CNOR_QEMU_LAUNCH_MOUNTS] = {"parent", "child", "fault", "sleep",
                                                               "broken"};
    lh_usize_t size = (lh_uaddr_t)cnor_qemu_program_elf_end - (lh_uaddr_t)cnor_qemu_program_elf;
    cnor_fs_extent_entry_t whole = {"program", 0, size, size, lh_bool_false};
    cnor_fs_extent_entry_t cut = {"program", 1u, size - 1u, size - 1u, lh_bool_false};
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t good, broken;
    lh_u8_t sector;
    cnor_fs_vfs_mount_t mounts[CNOR_QEMU_LAUNCH_MOUNTS], *mounted[CNOR_QEMU_LAUNCH_MOUNTS];
    cnor_task_slot_t tasks[CNOR_QEMU_PROGRAM_INSTANCES];
    cnor_sys_process_launch_job_t jobs[CNOR_QEMU_PROGRAM_INSTANCES];

    owner.host.native = native;
    owner.host.ticks = 0;
    owner.host.detach = detach;
    owner.count = 0;
    if (!cnor_fs_ramdisk_init(&disk, cnor_qemu_program_elf, size, 1u, lh_bool_false) ||
        !cnor_fs_extent_init(&good, &disk.block, &whole, 1u, &sector, sizeof(sector)) ||
        !cnor_fs_extent_init(&broken, &disk.block, &cut, 1u, &sector, sizeof(sector)) ||
        !cnor_fs_vfs_init(&owner.host.vfs, mounted, CNOR_QEMU_LAUNCH_MOUNTS) ||
        !cnor_space_init(&owner.host.cpu, native->select) ||
        !cnor_syscall_init(&owner.host.calls, entries, sizeof(entries) / sizeof(entries[0])) ||
        !cnor_scheduler_init(&owner.host.scheduler, tasks, CNOR_QEMU_PROGRAM_INSTANCES) ||
        !cnor_sys_process_launch_init(&owner.launch, &owner.host.scheduler, jobs,
                                      CNOR_QEMU_PROGRAM_INSTANCES, start, &owner))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        cnor_qemu_launch_slot_t *slot = &owner.slots[i];
        slot->starts = 0;
        if (!cnor_qemu_program_slot_init(&slot->program, physical, &native->images[i],
                                         &owner.host.cpu))
        {
            return lh_bool_false;
        }
    }
    lh_usize_t live = 0;
    while (live < CNOR_QEMU_LAUNCH_MOUNTS)
    {
        mounts[live].owner = lh_null;
        if (!cnor_fs_vfs_mount(&owner.host.vfs, &mounts[live], names[live],
                               live + 1u < CNOR_QEMU_LAUNCH_MOUNTS ? &good.fs : &broken.fs))
        {
            break;
        }
        ++live;
    }
    lh_bool_t ok = live == CNOR_QEMU_LAUNCH_MOUNTS && execute(&owner, jobs, &parent) &&
                   cnor_qemu_program_reuse(physical, owner.frames, owner.count);
    while (live)
    {
        ok = cnor_fs_vfs_unmount(&mounts[--live]) && ok;
    }
    return ok;
}
