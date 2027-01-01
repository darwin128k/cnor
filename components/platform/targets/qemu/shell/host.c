/**
 * @file
 * @brief Give the shell its files, console and programs, then schedule until it exits.
 */
#include "targets/qemu/shell/host.h"
#include "targets/qemu/shell/layout.h"
#include "targets/qemu/shell/rights.h"
#include "targets/qemu/console/source.h"
#include "targets/qemu/program/slot.h"
#include "cnor/fs/extent.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
#include "cnor/scheduler.h"
#include "cnor/sys/process/launch.h"
#include "cnor/sys/user/clock.h"
#include "cnor/sys/user/clock/abi.h"
#include "cnor/sys/user/directory.h"
#include "cnor/sys/user/directory/abi.h"
#include "cnor/sys/user/file.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/sys/user/process.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/user/console.h"
#include "cnor/user/console/abi.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Files that one program can hold open.
 */
#ifndef CNOR_QEMU_SHELL_FILES
#    define CNOR_QEMU_SHELL_FILES 2u
#endif /* CNOR_QEMU_SHELL_FILES */
/**
 * @brief Largest file transfer of one system call in bytes.
 */
#ifndef CNOR_QEMU_SHELL_SCRATCH_BYTES
#    define CNOR_QEMU_SHELL_SCRATCH_BYTES 256u
#endif /* CNOR_QEMU_SHELL_SCRATCH_BYTES */
/**
 * @brief Interrupts after which a program gives way to the other one.
 */
#ifndef CNOR_QEMU_SHELL_TICKS
#    define CNOR_QEMU_SHELL_TICKS 2u
#endif /* CNOR_QEMU_SHELL_TICKS */
/**
 * @brief Volumes that can be mounted: the kernel image and the native disk.
 */
#ifndef CNOR_QEMU_SHELL_VOLUMES
#    define CNOR_QEMU_SHELL_VOLUMES 2u
#endif /* CNOR_QEMU_SHELL_VOLUMES */
/**
 * @brief Path of the shell itself.
 */
#ifndef CNOR_QEMU_SHELL_PROGRAM
#    define CNOR_QEMU_SHELL_PROGRAM CNOR_QEMU_SHELL_ROOT "/bin/shell"
#endif /* CNOR_QEMU_SHELL_PROGRAM */

/**
 * @brief First file of the volume, the shell program.
 */
extern lh_u8_t cnor_qemu_shell_volume[];
/**
 * @brief Greeting program and end of the shell program.
 */
extern lh_u8_t cnor_qemu_shell_volume_hello[];
/**
 * @brief Faulting program and end of the greeting program.
 */
extern lh_u8_t cnor_qemu_shell_volume_crash[];
/**
 * @brief Readable text and end of the faulting program.
 */
extern lh_u8_t cnor_qemu_shell_volume_readme[];
/**
 * @brief Text that no program may read and end of the readable one.
 */
extern lh_u8_t cnor_qemu_shell_volume_secret[];
/**
 * @brief Exclusive end of the volume.
 */
extern lh_u8_t cnor_qemu_shell_volume_end[];

/**
 * @brief Storage of one program and of everything that it holds.
 */
struct cnor_qemu_shell_process
{
    /**
     * @brief Pages and process.
     */
    cnor_qemu_program_slot_t program;
    /**
     * @brief Programs that it may run.
     */
    cnor_sys_user_process_t programs;
    /**
     * @brief Files that it may open.
     */
    cnor_sys_user_file_t files;
    /**
     * @brief Open files.
     */
    cnor_sys_user_file_slot_t open[CNOR_QEMU_SHELL_FILES];
    /**
     * @brief Checked user memory for file transfers.
     */
    cnor_sys_user_file_access_t transfer;
    /**
     * @brief Kernel buffer for file transfers.
     */
    lh_u8_t scratch[CNOR_QEMU_SHELL_SCRATCH_BYTES];
    /**
     * @brief Directories that it may list.
     */
    cnor_sys_user_directory_t directories;
    /**
     * @brief Kernel buffer for a directory entry.
     */
    cnor_fs_entry_t entry;
    /**
     * @brief Console directions that it may use.
     */
    cnor_user_console_t console;
    /**
     * @brief Wall clock that it may read.
     */
    cnor_sys_user_clock_t clock;
};
/**
 * @brief Alias for the storage of one program.
 */
typedef struct cnor_qemu_shell_process cnor_qemu_shell_process_t;

/**
 * @brief State of the composition.
 */
struct cnor_qemu_shell_owner
{
    /**
     * @brief The shell and the program that it runs.
     */
    cnor_qemu_shell_process_t processes[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Files, system calls and scheduler of both.
     */
    cnor_qemu_program_host_t host;
    /**
     * @brief Launcher of both.
     */
    cnor_sys_process_launch_t launch;
    /**
     * @brief Console input.
     */
    cnor_qemu_source_t source;
    /**
     * @brief Storage of the input queue.
     */
    char queue[CNOR_QEMU_SHELL_QUEUE_BYTES];
    /**
     * @brief Borrowed console output.
     */
    const cnor_console_writer_t *writer;
    /**
     * @brief Borrowed wall clock.
     */
    const cnor_fs_clock_t *clock;
};
/**
 * @brief Alias for the state of the composition.
 */
typedef struct cnor_qemu_shell_owner cnor_qemu_shell_owner_t;

/**
 * @brief End the calling program.
 * @param[in,out] context Unused.
 * @param[in] request Untrusted exit code.
 * @return Exit disposition with the code.
 */
static cnor_syscall_result_t
exit_call(void *context, const cnor_syscall_request_t *request)
{
    (void)context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    return result;
}

/**
 * @brief Serve the program calls of the calling program.
 * @param[in,out] context Program storage.
 * @param[in] request Untrusted request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
process_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_shell_process_t *process = context;
    return cnor_sys_user_process_call(&process->programs, request);
}

/**
 * @brief Serve the file calls of the calling program.
 * @param[in,out] context Program storage.
 * @param[in] request Untrusted request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
file_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_shell_process_t *process = context;
    return cnor_sys_user_file_call(&process->files, request);
}

/**
 * @brief Serve the directory call of the calling program.
 * @param[in,out] context Program storage.
 * @param[in] request Untrusted request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
directory_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_shell_process_t *process = context;
    return cnor_sys_user_directory_call(&process->directories, request);
}

/**
 * @brief Serve the console calls of the calling program.
 * @param[in,out] context Program storage.
 * @param[in] request Untrusted request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
console_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_shell_process_t *process = context;
    return cnor_user_console_call(&process->console, request);
}

/**
 * @brief Serve the clock call of the calling program.
 * @param[in,out] context Program storage.
 * @param[in] request Untrusted request.
 * @return Scalar result.
 */
static cnor_syscall_result_t
clock_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_shell_process_t *process = context;
    return cnor_sys_user_clock_call(&process->clock, request);
}

/**
 * @brief Close the files of an ended program and give up what it has started.
 * @param[in,out] context Program storage.
 * @param[in] image Inactive terminal image.
 * @return true on success; a repeated call is harmless.
 */
static lh_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_shell_process_t *process = context;
    lh_bool_t closed = process->program.cpu->active != image->native &&
                       cnor_sys_user_file_close_all(&process->files);
    return cnor_sys_user_process_close_all(&process->programs) && closed;
}

/**
 * @brief Create the process of one launch job with exactly its rights.
 * @param[in,out] context State of the composition.
 * @param[in] index Storage index.
 * @param[in] path Permitted path.
 * @param[in] argument Terminated argument.
 * @param[in] rights Policy of the program.
 * @return Registered process, or NULL with released pages.
 */
static cnor_process_instance_t *
start(void *context, lh_usize_t index, const char *path, const char *argument, const void *rights)
{
    cnor_qemu_shell_owner_t *owner = context;
    cnor_qemu_shell_process_t *process = &owner->processes[index];
    const cnor_qemu_shell_rights_t *policy = rights;
    const cnor_user_memory_access_t *access = &process->program.access;
    cnor_sys_user_file_access_t transfer = {access->pages,    access->read,
                                            access->write,    access->context,
                                            process->scratch, sizeof(process->scratch)};
    cnor_user_console_t console = {policy->input ? &owner->source.reader : lh_null,
                                   &owner->source.readable, &owner->host.scheduler, owner->writer,
                                   access};
    process->transfer = transfer;
    process->console = console;
    if (!cnor_sys_user_process_init(&process->programs, &owner->launch, policy->programs,
                                    policy->program_count, argument, access) ||
        !cnor_sys_user_file_init(&process->files, &owner->host.vfs, policy->files,
                                 policy->file_count, process->open, CNOR_QEMU_SHELL_FILES,
                                 &process->transfer) ||
        !cnor_sys_user_directory_init(&process->directories, &owner->host.vfs, policy->directories,
                                      policy->directory_count, access, &process->entry) ||
        !cnor_sys_user_clock_init(&process->clock, policy->clock ? owner->clock : lh_null,
                                  access) ||
        !cnor_user_console_valid(&process->console))
    {
        return lh_null;
    }
    return cnor_qemu_program_slot_start(&process->program, &owner->host, path, process);
}

/**
 * @brief Run the shell and whatever it starts until nothing is left.
 * @param[in,out] owner Complete composition with a running receiver.
 * @param[in] runtime Native idle operation and interrupt mask.
 * @param[in] rights Policy of the shell.
 * @return true if the shell reported success and every page was returned.
 */
static lh_bool_t
serve(cnor_qemu_shell_owner_t *owner, const cnor_qemu_runtime_t *runtime,
      const cnor_qemu_shell_rights_t *rights)
{
    lh_u32_t token = cnor_sys_process_launch_request(&owner->launch, owner, CNOR_QEMU_SHELL_PROGRAM,
                                                     lh_null, rights);
    cnor_scheduler_result_t result = CNOR_SCHEDULER_FAILURE;
    while (token && cnor_sys_process_launch_serve(&owner->launch) && !owner->source.failed)
    {
        result = cnor_scheduler_step(&owner->host.scheduler);
        if (result == CNOR_SCHEDULER_WAITING)
        {
            runtime->idle();
        }
        else if (result != CNOR_SCHEDULER_PROGRESS)
        {
            break;
        }
    }
    const cnor_sys_process_launch_job_t *job =
        cnor_sys_process_launch_find(&owner->launch, owner, token);
    lh_bool_t ok = result == CNOR_SCHEDULER_IDLE && job &&
                   job->status == CNOR_SYS_PROCESS_LAUNCH_EXITED &&
                   job->code == CNOR_QEMU_SHELL_SUCCESS;
    ok = cnor_sys_process_launch_abandon(&owner->launch, owner) &&
         cnor_sys_process_launch_serve(&owner->launch) && !owner->host.scheduler.count && ok;
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        ok = !owner->processes[i].program.pages.count && ok;
    }
    return ok;
}

/**
 * @brief Describe one file of the volume.
 * @param[in] path Borrowed mount-relative path.
 * @param[in] start First byte of the file.
 * @param[in] end Exclusive end of the file.
 * @return Read-only entry.
 */
static cnor_fs_extent_entry_t
entry(const char *path, const lh_u8_t *start, const lh_u8_t *end)
{
    lh_uaddr_t size = (lh_uaddr_t)end - (lh_uaddr_t)start;
    cnor_fs_extent_entry_t result = {path, (lh_uaddr_t)start - (lh_uaddr_t)cnor_qemu_shell_volume,
                                     size, size, lh_bool_false};
    return result;
}

lh_bool_t
cnor_qemu_shell(cnor_physical_t *physical, const cnor_qemu_program_native_t *native,
                const cnor_qemu_runtime_t *runtime, const cnor_qemu_serial_t *serial,
                const cnor_console_writer_t *writer, const cnor_fs_t *disk,
                const cnor_fs_clock_t *clock)
{
    static cnor_qemu_shell_owner_t owner;
    static const cnor_sys_user_directory_grant_t directories[] = {
        {CNOR_QEMU_SHELL_ROOT, lh_bool_true}, {CNOR_QEMU_SHELL_DISK, lh_bool_true}};
    static const cnor_sys_user_file_grant_t files[] = {
        {CNOR_QEMU_SHELL_ROOT "/readme.txt", CNOR_FS_READ, lh_bool_false},
        {CNOR_QEMU_SHELL_DISK, CNOR_FS_READ_WRITE, lh_bool_true}};
    /* A program that only prints: no file, no directory, no program, no input, no clock. */
    static const cnor_qemu_shell_rights_t plain = {lh_null, 0, lh_null,       0,
                                                   lh_null, 0, lh_bool_false, lh_bool_false};
    static const cnor_sys_user_process_grant_t programs[] = {
        {CNOR_QEMU_SHELL_ROOT "/bin/hello", &plain},
        {CNOR_QEMU_SHELL_ROOT "/bin/crash", &plain},
        {CNOR_QEMU_SHELL_DISK "/bin/hello", &plain}};
    static const cnor_qemu_shell_rights_t rights = {
        files,        sizeof(files) / sizeof(files[0]),
        directories,  sizeof(directories) / sizeof(directories[0]),
        programs,     sizeof(programs) / sizeof(programs[0]),
        lh_bool_true, lh_bool_true};
    static const cnor_syscall_entry_t calls[] = {{CNOR_QEMU_PROGRAM_EXIT, exit_call},
                                                 {CNOR_SYS_USER_PROCESS_RUN, process_call},
                                                 {CNOR_SYS_USER_PROCESS_WAIT, process_call},
                                                 {CNOR_SYS_USER_PROCESS_STATUS, process_call},
                                                 {CNOR_SYS_USER_PROCESS_COLLECT, process_call},
                                                 {CNOR_SYS_USER_PROCESS_ARGUMENT, process_call},
                                                 {CNOR_SYS_USER_FILE_OPEN, file_call},
                                                 {CNOR_SYS_USER_FILE_READ, file_call},
                                                 {CNOR_SYS_USER_FILE_WRITE, file_call},
                                                 {CNOR_SYS_USER_FILE_SEEK, file_call},
                                                 {CNOR_SYS_USER_FILE_CLOSE, file_call},
                                                 {CNOR_SYS_USER_FILE_SIZE, file_call},
                                                 {CNOR_SYS_USER_FILE_CREATE, file_call},
                                                 {CNOR_SYS_USER_FILE_RESIZE, file_call},
                                                 {CNOR_SYS_USER_FILE_REMOVE, file_call},
                                                 {CNOR_SYS_USER_FILE_MKDIR, file_call},
                                                 {CNOR_SYS_USER_FILE_RENAME, file_call},
                                                 {CNOR_SYS_USER_DIRECTORY_READ, directory_call},
                                                 {CNOR_USER_CONSOLE_READ, console_call},
                                                 {CNOR_USER_CONSOLE_WAIT, console_call},
                                                 {CNOR_USER_CONSOLE_WRITE, console_call},
                                                 {CNOR_SYS_USER_CLOCK_NOW, clock_call}};
    cnor_fs_extent_entry_t entries[] = {
        entry("readme.txt", cnor_qemu_shell_volume_readme, cnor_qemu_shell_volume_secret),
        entry("secret.txt", cnor_qemu_shell_volume_secret, cnor_qemu_shell_volume_end),
        entry("bin/shell", cnor_qemu_shell_volume, cnor_qemu_shell_volume_hello),
        entry("bin/hello", cnor_qemu_shell_volume_hello, cnor_qemu_shell_volume_crash),
        entry("bin/crash", cnor_qemu_shell_volume_crash, cnor_qemu_shell_volume_readme)};
    cnor_fs_ramdisk_t image;
    cnor_fs_extent_t volume;
    lh_u8_t sector;
    cnor_fs_vfs_mount_t mount, disk_mount, *mounted[CNOR_QEMU_SHELL_VOLUMES];
    cnor_task_slot_t tasks[CNOR_QEMU_PROGRAM_INSTANCES];
    cnor_sys_process_launch_job_t jobs[CNOR_QEMU_PROGRAM_INSTANCES];

    mount.owner = lh_null;
    disk_mount.owner = lh_null;
    owner.writer = writer;
    owner.clock = clock;
    owner.host.native = native;
    owner.host.ticks = CNOR_QEMU_SHELL_TICKS;
    owner.host.detach = detach;
    if (runtime->mask->enabled() ||
        !cnor_fs_ramdisk_init(&image, cnor_qemu_shell_volume,
                              (lh_uaddr_t)cnor_qemu_shell_volume_end -
                                  (lh_uaddr_t)cnor_qemu_shell_volume,
                              1u, lh_bool_false) ||
        !cnor_fs_extent_init(&volume, &image.block, entries, sizeof(entries) / sizeof(entries[0]),
                             &sector, sizeof(sector)) ||
        !cnor_space_init(&owner.host.cpu, native->select) ||
        !cnor_syscall_init(&owner.host.calls, calls, sizeof(calls) / sizeof(calls[0])) ||
        !cnor_scheduler_init(&owner.host.scheduler, tasks, CNOR_QEMU_PROGRAM_INSTANCES) ||
        !cnor_sys_process_launch_init(&owner.launch, &owner.host.scheduler, jobs,
                                      CNOR_QEMU_PROGRAM_INSTANCES, start, &owner) ||
        !cnor_qemu_source_init(&owner.source, owner.queue, sizeof(owner.queue),
                               &owner.host.scheduler, runtime->mask) ||
        !cnor_qemu_program_slot_init(&owner.processes[0].program, physical, &native->images[0],
                                     &owner.host.cpu) ||
        !cnor_qemu_program_slot_init(&owner.processes[1].program, physical, &native->images[1],
                                     &owner.host.cpu) ||
        !cnor_fs_vfs_init(&owner.host.vfs, mounted, CNOR_QEMU_SHELL_VOLUMES) ||
        !cnor_fs_vfs_mount(&owner.host.vfs, &mount, CNOR_QEMU_SHELL_MOUNT, &volume.fs) ||
        (disk &&
         !cnor_fs_vfs_mount(&owner.host.vfs, &disk_mount, CNOR_QEMU_SHELL_DISK_MOUNT, disk)))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = lh_bool_false;
    if (serial->start(serial->context, &owner.source.sink))
    {
        ok = serve(&owner, runtime, &rights);
        serial->stop(serial->context);
    }
    ok = (!disk || cnor_fs_vfs_unmount(&disk_mount)) && ok;
    return cnor_fs_vfs_unmount(&mount) && ok;
}
