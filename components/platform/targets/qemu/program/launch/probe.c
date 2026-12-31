/**
 * @file
 * @brief Kernel side of the launch fixture: two process slots over two native roots.
 */
#include "targets/qemu/program/launch/probe.h"
#include "targets/qemu/program/launch/layout.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/image.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/sys/process/launch.h"
#include "cnor/sys/process/load/file.h"
#include "cnor/sys/user/process.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Largest executable of the fixture in bytes.
 */
#ifndef CNOR_QEMU_LAUNCH_BYTES
#    define CNOR_QEMU_LAUNCH_BYTES 131072u
#endif /* CNOR_QEMU_LAUNCH_BYTES */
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
 * @brief Bounded executable read buffer.
 */
static lh_u8_t executable[CNOR_QEMU_LAUNCH_BYTES];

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
     * @brief Borrowed native root and continuation.
     */
    const cnor_process_image_t *native;
    /**
     * @brief Trusted address-space selector.
     */
    cnor_space_t *cpu;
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
     * @brief Mounted program files.
     */
    cnor_fs_vfs_t vfs;
    /**
     * @brief Address-space selector.
     */
    cnor_space_t cpu;
    /**
     * @brief System calls of every process.
     */
    cnor_syscall_t calls;
    /**
     * @brief Scheduler of every process.
     */
    cnor_scheduler_t scheduler;
    /**
     * @brief Native user execution.
     */
    cnor_process_enter_fn_t enter;
    /**
     * @brief Expected ELF machine.
     */
    lh_u16_t machine;
    /**
     * @brief Entry alignment in bytes.
     */
    lh_u32_t alignment;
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
 * @brief Read checked user bytes of the running process.
 * @param[in,out] context Process slot.
 * @param[in] address Checked user address.
 * @param[out] data Kernel destination.
 * @param[in] size Checked byte count.
 * @return true only in the address space of this process.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    cnor_qemu_launch_slot_t *slot = context;
    if (slot->cpu->active != slot->native->native)
    {
        return lh_bool_false;
    }
    const volatile lh_u8_t *source = (const volatile lh_u8_t *)(lh_uaddr_t)address;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        data[i] = source[i];
    }
    return lh_bool_true;
}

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
    return slot->cpu->active != image->native && cnor_sys_user_process_close_all(&slot->programs);
}

/**
 * @brief Load a program file into the pages of a slot.
 * @param[in,out] owner Trusted creation state.
 * @param[in,out] slot Free slot without pages.
 * @param[in] path Permitted path.
 * @param[out] image Prepared process image.
 * @return true on success; otherwise no page is left behind.
 */
static lh_bool_t
load(cnor_qemu_launch_owner_t *owner, cnor_qemu_launch_slot_t *slot, const char *path,
     cnor_process_image_t *image)
{
    cnor_process_load_config_t config = {owner->machine,
                                         owner->alignment,
                                         CNOR_QEMU_PROGRAM_CODE,
                                         CNOR_QEMU_PROGRAM_USER_END,
                                         CNOR_QEMU_PROGRAM_STACK,
                                         CNOR_QEMU_PROGRAM_PAGE,
                                         slot->native->native,
                                         slot->native->continuation,
                                         slot};
    cnor_fs_vfs_file_t file;
    file.mount = lh_null;
    if (!cnor_fs_vfs_open(&owner->vfs, path, CNOR_FS_READ, &file))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = cnor_sys_process_load_elf_file(&slot->pages, &file, executable,
                                                  sizeof(executable), &config, image);
    return cnor_fs_vfs_close(&file) && ok;
}

/**
 * @brief Create the process of one launch job.
 * @param[in,out] context Trusted creation state.
 * @param[in] index Slot index.
 * @param[in] path Permitted path.
 * @param[in] rights Policy of the program.
 * @return Registered process, or NULL with released pages.
 */
static cnor_process_instance_t *
start(void *context, lh_usize_t index, const char *path, const void *rights)
{
    cnor_qemu_launch_owner_t *owner = context;
    cnor_qemu_launch_slot_t *slot = &owner->slots[index];
    const cnor_qemu_launch_rights_t *policy = rights;
    cnor_process_image_t image;
    /* A failed release of an earlier attempt is retried here. */
    if (slot->pages.count && !cnor_process_pages_release(&slot->pages))
    {
        return lh_null;
    }
    slot->role = policy->role;
    cnor_process_instance_config_t config = {&owner->cpu, &owner->calls, owner->enter, 0,
                                             lh_null,     slot,          detach};
    if (!load(owner, slot, path, &image) ||
        !cnor_sys_user_process_init(&slot->programs, &owner->launch, policy->grants, policy->count,
                                    &slot->pages, read_user, slot) ||
        !cnor_process_instance_init(&slot->instance, &slot->pages, &image, &config) ||
        !cnor_process_instance_register(&slot->instance, &owner->scheduler))
    {
        (void)cnor_process_pages_release(&slot->pages);
        return lh_null;
    }
    if (!slot->starts++)
    {
        for (lh_usize_t i = 0; i < slot->pages.count; ++i)
        {
            owner->frames[owner->count++] = slot->pages.slots[i].physical;
        }
    }
    return &slot->instance;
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
    lh_u32_t token =
        cnor_sys_process_launch_request(&owner->launch, owner, CNOR_QEMU_LAUNCH_PARENT, rights);
    cnor_scheduler_result_t result = CNOR_SCHEDULER_PROGRESS;
    lh_bool_t clean = token != 0;
    for (lh_usize_t i = 0; i < CNOR_QEMU_LAUNCH_STEPS && result == CNOR_SCHEDULER_PROGRESS; ++i)
    {
        clean = cnor_sys_process_launch_serve(&owner->launch) && clean;
        result = cnor_scheduler_step(&owner->scheduler);
    }
    const cnor_sys_process_launch_job_t *job =
        cnor_sys_process_launch_find(&owner->launch, owner, token);
    lh_bool_t ok = clean && result == CNOR_SCHEDULER_IDLE && job &&
                   job->status == CNOR_SYS_PROCESS_LAUNCH_EXITED &&
                   job->code == CNOR_QEMU_PROGRAM_SUCCESS && owner->slots[0].starts == 1u &&
                   owner->slots[1].starts == CNOR_QEMU_LAUNCH_CHILDREN &&
                   cnor_process_instance_session(&owner->slots[1].instance)->outcome ==
                       CNOR_PROCESS_CANCELLED &&
                   jobs[1].status == CNOR_SYS_PROCESS_LAUNCH_FREE;
    /* Also take down whatever an unexpected result has left behind. */
    return cnor_sys_process_launch_abandon(&owner->launch, owner) &&
           cnor_sys_process_launch_serve(&owner->launch) && !owner->scheduler.count &&
           !owner->cpu.active && !owner->slots[0].pages.count && !owner->slots[1].pages.count && ok;
}

lh_bool_t
cnor_qemu_program_launch_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                               const cnor_process_image_t *second, cnor_space_select_fn_t select,
                               cnor_process_enter_fn_t enter, lh_u16_t machine, lh_u32_t alignment)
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
    const cnor_process_image_t *const native[CNOR_QEMU_PROGRAM_INSTANCES] = {first, second};

    owner.enter = enter;
    owner.machine = machine;
    owner.alignment = alignment;
    owner.count = 0;
    if (!first || !second || first->native == second->native ||
        !cnor_fs_ramdisk_init(&disk, cnor_qemu_program_elf, size, 1u, lh_bool_false) ||
        !cnor_fs_extent_init(&good, &disk.block, &whole, 1u, &sector, sizeof(sector)) ||
        !cnor_fs_extent_init(&broken, &disk.block, &cut, 1u, &sector, sizeof(sector)) ||
        !cnor_fs_vfs_init(&owner.vfs, mounted, CNOR_QEMU_LAUNCH_MOUNTS) ||
        !cnor_space_init(&owner.cpu, select) ||
        !cnor_syscall_init(&owner.calls, entries, sizeof(entries) / sizeof(entries[0])) ||
        !cnor_scheduler_init(&owner.scheduler, tasks, CNOR_QEMU_PROGRAM_INSTANCES) ||
        !cnor_sys_process_launch_init(&owner.launch, &owner.scheduler, jobs,
                                      CNOR_QEMU_PROGRAM_INSTANCES, start, &owner))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        cnor_qemu_launch_slot_t *slot = &owner.slots[i];
        slot->native = native[i];
        slot->cpu = &owner.cpu;
        slot->starts = 0;
        if (!cnor_process_pages_init(&slot->pages, physical, native[i]->space, slot->records,
                                     CNOR_QEMU_PROGRAM_PAGES, cnor_qemu_program_fill, lh_null))
        {
            return lh_bool_false;
        }
    }
    lh_usize_t live = 0;
    while (live < CNOR_QEMU_LAUNCH_MOUNTS)
    {
        mounts[live].owner = lh_null;
        if (!cnor_fs_vfs_mount(&owner.vfs, &mounts[live], names[live],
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
