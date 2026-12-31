/**
 * @file
 * @brief Native protected file API proof shared by x86 and ARM.
 */
#include "targets/qemu/program/file/probe.h"
#include "targets/qemu/program/file/layout.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/image.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/sys/user/file.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Three separate 32-byte file regions in a small test disk.
 */
#ifndef CNOR_QEMU_FILE_REGION
#    define CNOR_QEMU_FILE_REGION 32u
#endif /* CNOR_QEMU_FILE_REGION */
/**
 * @brief Logical block size of the file proof disk.
 */
#ifndef CNOR_QEMU_FILE_BLOCK
#    define CNOR_QEMU_FILE_BLOCK 16u
#endif /* CNOR_QEMU_FILE_BLOCK */
/**
 * @brief Maximum simultaneous open file tokens.
 */
#ifndef CNOR_QEMU_FILE_SLOTS
#    define CNOR_QEMU_FILE_SLOTS 2u
#endif /* CNOR_QEMU_FILE_SLOTS */

/**
 * @brief Writable volatile media, independent of the embedded ELF fixture volume.
 */
static lh_u8_t media[CNOR_QEMU_FILE_REGION * 3u];
/**
 * @brief Exclusive logical sector scratch.
 */
static lh_u8_t sector[CNOR_QEMU_FILE_BLOCK];
/**
 * @brief Disjoint kernel transfer buffer for the user file ABI.
 */
static lh_u8_t scratch[CNOR_QEMU_FILE_REGION];

/**
 * @brief Trusted caller state for one native execution.
 */
struct cnor_qemu_file_caller
{
    /**
     * @brief Private file descriptor namespace.
     */
    cnor_sys_user_file_t files;
    /**
     * @brief Trusted selected address-space state.
     */
    cnor_space_t *cpu;
    /**
     * @brief Expected native root.
     */
    void *native;
};
/**
 * @brief Alias for one trusted caller.
 */
typedef struct cnor_qemu_file_caller cnor_qemu_file_caller_t;

/**
 * @brief Read only after complete private page preflight.
 * @param[in,out] context Trusted caller state.
 * @param[in] address Checked user address.
 * @param[out] data Writable kernel destination.
 * @param[in] size Validated byte count.
 * @return true only in the expected active address space.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    cnor_qemu_file_caller_t *caller = context;
    if (caller->cpu->active != caller->native)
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
 * @brief Write only after complete writable private page preflight.
 * @param[in,out] context Trusted caller state.
 * @param[in] address Checked writable user address.
 * @param[in] data Readable kernel source.
 * @param[in] size Validated byte count.
 * @return true only in the expected active address space.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    cnor_qemu_file_caller_t *caller = context;
    if (caller->cpu->active != caller->native)
    {
        return lh_bool_false;
    }
    volatile lh_u8_t *destination = (volatile lh_u8_t *)(lh_uaddr_t)address;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        destination[i] = data[i];
    }
    return lh_bool_true;
}

/**
 * @brief Execute trusted role/exit and the actual user file syscall namespace.
 * @param[in,out] context Trusted caller state.
 * @param[in] request Untrusted register arguments.
 * @return Scalar result and native disposition.
 */
static cnor_syscall_result_t
call(void *context, const cnor_syscall_request_t *request)
{
    cnor_qemu_file_caller_t *caller = context;
    if (request->number == CNOR_QEMU_PROGRAM_ROLE)
    {
        return (cnor_syscall_result_t){CNOR_SYSCALL_RETURN, CNOR_SYSCALL_OK,
                                       CNOR_QEMU_PROGRAM_FILE};
    }
    if (request->number == CNOR_QEMU_PROGRAM_EXIT)
    {
        return (cnor_syscall_result_t){CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    }
    return cnor_sys_user_file_call(&caller->files, request);
}

/**
 * @brief Revoke all file handles before process frames are reclaimed.
 * @param[in,out] context Trusted terminal caller state.
 * @param[in] image Inactive terminal image.
 * @return true on successful detach.
 */
static lh_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_qemu_file_caller_t *caller = context;
    return caller->cpu->active != image->native && cnor_sys_user_file_close_all(&caller->files);
}

/**
 * @brief Execute one native user file application with a fresh process table.
 * @param[in,out] physical Initialized allocator.
 * @param[in] native Prepared inactive root.
 * @param[in] select Native address-space selector.
 * @param[in] enter Native user execution backend.
 * @param[in] machine Expected ELF machine.
 * @param[in] alignment Native entry alignment in bytes.
 * @param[in,out] vfs Live serialized test namespace.
 * @return true after normal exit, terminal cleanup and frame reuse.
 */
static lh_bool_t
run(cnor_physical_t *physical, const cnor_process_image_t *native, cnor_space_select_fn_t select,
    cnor_process_enter_fn_t enter, lh_u16_t machine, lh_u32_t alignment, cnor_fs_vfs_t *vfs)
{
    cnor_process_pages_t pages;
    cnor_process_page_t records[CNOR_QEMU_PROGRAM_PAGES];
    cnor_process_image_t image;
    cnor_space_t cpu;
    cnor_qemu_file_caller_t caller;
    caller.cpu = &cpu;
    caller.native = native->native;
    cnor_sys_user_file_access_t access = {&pages,  read_user, write_user,
                                          &caller, scratch,   sizeof(scratch)};
    static const cnor_sys_user_file_grant_t grants[] = {{CNOR_QEMU_FILE_PATH, CNOR_FS_READ_WRITE},
                                                        {CNOR_QEMU_FILE_READONLY, CNOR_FS_READ}};
    cnor_sys_user_file_slot_t handles[CNOR_QEMU_FILE_SLOTS];
    cnor_syscall_t calls;
    static const cnor_syscall_entry_t entries[] = {
        {CNOR_QEMU_PROGRAM_ROLE, call},   {CNOR_QEMU_PROGRAM_EXIT, call},
        {CNOR_SYS_USER_FILE_OPEN, call},  {CNOR_SYS_USER_FILE_READ, call},
        {CNOR_SYS_USER_FILE_WRITE, call}, {CNOR_SYS_USER_FILE_SEEK, call},
        {CNOR_SYS_USER_FILE_CLOSE, call}, {CNOR_SYS_USER_FILE_SIZE, call}};
    if (!cnor_space_init(&cpu, select) ||
        !cnor_process_pages_init(&pages, physical, native->space, records, CNOR_QEMU_PROGRAM_PAGES,
                                 cnor_qemu_program_fill, lh_null) ||
        !cnor_sys_user_file_init(&caller.files, vfs, grants, sizeof(grants) / sizeof(grants[0]),
                                 handles, CNOR_QEMU_FILE_SLOTS, &access) ||
        !cnor_syscall_init(&calls, entries, sizeof(entries) / sizeof(entries[0])))
    {
        return lh_bool_false;
    }
    if (!cnor_qemu_program_load(&pages, native, machine, alignment, &caller, &image))
    {
        (void)cnor_process_pages_release(&pages);
        return lh_bool_false;
    }
    lh_u64_t frames[CNOR_QEMU_PROGRAM_PAGES];
    lh_usize_t count = pages.count;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        frames[i] = pages.slots[i].physical;
    }
    cnor_process_instance_t process;
    cnor_process_instance_config_t config = {&cpu, &calls, enter, 0, lh_null, &caller, detach};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slot;
    if (!cnor_process_instance_init(&process, &pages, &image, &config) ||
        !cnor_scheduler_init(&scheduler, &slot, 1) ||
        !cnor_process_instance_register(&process, &scheduler))
    {
        (void)cnor_process_pages_release(&pages);
        return lh_bool_false;
    }
    cnor_scheduler_result_t result = cnor_scheduler_step(&scheduler);
    const cnor_process_session_t *session = cnor_process_instance_session(&process);
    lh_bool_t ok = result == CNOR_SCHEDULER_PROGRESS && process.reaped && !pages.count &&
                   !cpu.active && caller.files.sealed && session->outcome == CNOR_PROCESS_EXITED &&
                   session->exit_code == CNOR_QEMU_PROGRAM_SUCCESS &&
                   cnor_process_instance_unregister(&process) &&
                   cnor_qemu_program_reuse(physical, frames, count);
    if (!ok && !process.finished)
    {
        (void)cnor_process_instance_cancel(&process);
    }
    return ok;
}

lh_bool_t
cnor_qemu_program_file_probe(cnor_physical_t *physical, const cnor_process_image_t *native,
                             cnor_space_select_fn_t select, cnor_process_enter_fn_t enter,
                             lh_u16_t machine, lh_u32_t alignment)
{
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t volume;
    static cnor_fs_extent_entry_t entries[] = {
        {"data", 0, CNOR_QEMU_FILE_REGION, 0, lh_bool_true},
        {"secret", CNOR_QEMU_FILE_REGION, CNOR_QEMU_FILE_REGION, 1, lh_bool_true},
        {"readonly", CNOR_QEMU_FILE_REGION * 2u, CNOR_QEMU_FILE_REGION, 1, lh_bool_false}};
    entries[0].size = 0;
    media[CNOR_QEMU_FILE_REGION] = 0x5au;
    media[CNOR_QEMU_FILE_REGION * 2u] = 0x6bu;
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount;
    mount.owner = lh_null;
    cnor_fs_vfs_mount_t *slots[1];
    if (!cnor_fs_ramdisk_init(&disk, media, sizeof(media), CNOR_QEMU_FILE_BLOCK, lh_bool_true) ||
        !cnor_fs_extent_init(&volume, &disk.block, entries, sizeof(entries) / sizeof(entries[0]),
                             sector, sizeof(sector)) ||
        !cnor_fs_vfs_init(&vfs, slots, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "ram", &volume.fs))
    {
        return lh_bool_false;
    }
    lh_bool_t ok = run(physical, native, select, enter, machine, alignment, &vfs);
    /* Independent kernel observation of actual bytes on the block-backed volume. */
    ok = ok && entries[0].size == CNOR_QEMU_FILE_BYTES && media[CNOR_QEMU_FILE_REGION] == 0x5au &&
         media[CNOR_QEMU_FILE_REGION * 2u] == 0x6bu;
    for (lh_u32_t i = 0; i < CNOR_QEMU_FILE_BYTES; ++i)
    {
        ok = ok && media[i] == CNOR_QEMU_FILE_FIRST + i;
    }
    return cnor_fs_vfs_unmount(&mount) && ok;
}
