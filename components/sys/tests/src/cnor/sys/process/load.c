/**
 * @file
 * @brief Hosted process loader rollback and managed terminal reclamation.
 */
#include "cnor/process/load.h"
#include "cnor/sys/process/load/file.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "cnor/event.h"
#include "fixture.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Test physical and virtual page size in bytes.
 */
#ifndef CNOR_TEST_PAGE
#    define CNOR_TEST_PAGE 4096u
#endif /* CNOR_TEST_PAGE */
/**
 * @brief Physical frame count of the mock arena.
 */
#ifndef CNOR_TEST_FRAMES
#    define CNOR_TEST_FRAMES 8u
#endif /* CNOR_TEST_FRAMES */
/**
 * @brief First mock physical frame.
 */
#ifndef CNOR_TEST_BASE
#    define CNOR_TEST_BASE 0x1000u
#endif /* CNOR_TEST_BASE */
/**
 * @brief Writable test stack base.
 */
#ifndef CNOR_TEST_STACK
#    define CNOR_TEST_STACK 0x40008000u
#endif /* CNOR_TEST_STACK */

/**
 * @brief One mock installed mapping.
 */
struct cnor_test_mapping
{
    /**
     * @brief Mapped virtual address.
     */
    lh_u64_t address;
    /**
     * @brief Backing physical frame.
     */
    lh_u64_t frame;
    /**
     * @brief User write permission.
     */
    lh_bool_t writable;
    /**
     * @brief User visibility.
     */
    lh_bool_t user;
    /**
     * @brief Present entry.
     */
    lh_bool_t present;
};
/**
 * @brief Alias for one mock mapping.
 */
typedef struct cnor_test_mapping cnor_test_mapping_t;

/**
 * @brief Mock physical frame access and mapping backend.
 */
struct cnor_test_memory
{
    /**
     * @brief Physical bytes with initial nonzero contents.
     */
    lh_u8_t frames[CNOR_TEST_FRAMES][CNOR_TEST_PAGE];
    /**
     * @brief Mapping records.
     */
    cnor_test_mapping_t maps[CNOR_TEST_FRAMES];
    /**
     * @brief Number of frame initialization attempts.
     */
    lh_usize_t fills;
    /**
     * @brief Fail initialization on this attempt, or zero.
     */
    lh_usize_t fail_fill;
    /**
     * @brief Number of mapping attempts.
     */
    lh_usize_t maps_tried;
    /**
     * @brief Fail mapping on this attempt, or zero.
     */
    lh_usize_t fail_map;
    /**
     * @brief Fail unmap while true.
     */
    lh_bool_t fail_unmap;
    /**
     * @brief Native reclaim attempt count.
     */
    lh_usize_t reclaims;
    /**
     * @brief Simulate one native reclaim failure.
     */
    lh_bool_t fail_reclaim;
    /**
     * @brief Native execution interval counter.
     */
    lh_usize_t intervals;
    /**
     * @brief Native fixture should terminate with fault.
     */
    lh_bool_t fault;
    /**
     * @brief Mock scheduler used by a blocking syscall.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Private wait notification.
     */
    cnor_event_t event;
    /**
     * @brief Whether the mock syscall blocks.
     */
    lh_bool_t block;
    /**
     * @brief Whether the mock syscall yields voluntarily.
     */
    lh_bool_t suspend;
    /**
     * @brief Inject terminal notification-detach failure.
     */
    lh_bool_t fail_detach;
    /**
     * @brief Number of detach invocations.
     */
    lh_usize_t detaches;
};
/**
 * @brief Alias for mock memory.
 */
typedef struct cnor_test_memory cnor_test_memory_t;
/**
 * @brief Selected native mock root.
 */
static void *active;

/**
 * @brief Find an installed mapping.
 * @param[in,out] memory Mock backend state.
 * @param[in] address Virtual byte page base.
 * @return Mapping or NULL.
 */
static cnor_test_mapping_t *
find(cnor_test_memory_t *memory, lh_u64_t address)
{
    for (lh_usize_t i = 0; i < CNOR_TEST_FRAMES; ++i)
    {
        if (memory->maps[i].present && memory->maps[i].address == address)
        {
            return &memory->maps[i];
        }
    }
    return NULL;
}

/**
 * @brief Mock native map.
 * @param[in,out] context Mock state.
 * @param[in] address Virtual page base.
 * @param[in] frame Physical page base.
 * @param[in] writable Write permission.
 * @param[in] user User visibility.
 * @return true on successful insertion.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t frame, lh_bool_t writable, lh_bool_t user)
{
    cnor_test_memory_t *memory = context;
    if (++memory->maps_tried == memory->fail_map || find(memory, address))
    {
        return false;
    }
    for (lh_usize_t i = 0; i < CNOR_TEST_FRAMES; ++i)
    {
        if (!memory->maps[i].present)
        {
            cnor_test_mapping_t entry = {address, frame, writable, user, true};
            memory->maps[i] = entry;
            return true;
        }
    }
    return false;
}

/**
 * @brief Mock native unmap.
 * @param[in,out] context Mock state.
 * @param[in] address Virtual page base.
 * @return true when removed.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    cnor_test_memory_t *memory = context;
    cnor_test_mapping_t *entry = find(memory, address);
    if (!entry || memory->fail_unmap)
    {
        return false;
    }
    entry->present = false;
    return true;
}

/**
 * @brief Mock native lookup.
 * @param[in] context Mock state.
 * @param[in] address Virtual page base.
 * @param[out] mapping Decoded present mapping.
 * @return true when found.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    cnor_test_mapping_t *entry = find(context, address);
    if (!entry)
    {
        return false;
    }
    mapping->physical = entry->frame;
    mapping->writable = entry->writable;
    mapping->user = entry->user;
    return true;
}

/**
 * @brief Initialize a mock frame.
 * @param[in,out] context Mock memory.
 * @param[in] physical Owned frame base.
 * @param[in] page_bytes Physical page length.
 * @param[in] offset Destination byte offset.
 * @param[in] source File bytes or NULL for zero count.
 * @param[in] count Number of bytes to copy.
 * @return true after initialization.
 */
static lh_bool_t
fill(void *context, lh_u64_t physical, lh_usize_t page_bytes, lh_usize_t offset,
     const lh_u8_t *source, lh_usize_t count)
{
    cnor_test_memory_t *memory = context;
    if (++memory->fills == memory->fail_fill || page_bytes != CNOR_TEST_PAGE ||
        physical < CNOR_TEST_BASE || physical >= CNOR_TEST_BASE + CNOR_TEST_FRAMES * CNOR_TEST_PAGE)
    {
        return false;
    }
    lh_usize_t index = (lh_usize_t)((physical - CNOR_TEST_BASE) / CNOR_TEST_PAGE);
    memset(memory->frames[index], 0, page_bytes);
    if (count)
    {
        memcpy(memory->frames[index] + offset, source, count);
    }
    return true;
}

/**
 * @brief Translate selector changes in the mock CPU.
 * @param[in,out] previous Previously selected root.
 * @param[in,out] next Requested root.
 * @return true for consistent selection.
 */
static lh_bool_t
select_root(void *previous, void *next)
{
    if (previous != active)
    {
        return false;
    }
    active = next;
    return true;
}

/**
 * @brief Return a terminal scalar result from the mock syscall.
 * @param[in,out] context Trusted memory state.
 * @param[in] request User exit code.
 * @return Terminal result.
 */
static cnor_syscall_result_t
exit_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_test_memory_t *memory = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_EXIT, CNOR_SYSCALL_OK, request->first};
    if (memory->suspend)
    {
        result.action = CNOR_SYSCALL_YIELD;
    }
    else if (memory->block)
    {
        if (cnor_scheduler_wait(memory->scheduler, &memory->event) == CNOR_WAIT_BLOCKED)
        {
            result.action = CNOR_SYSCALL_BLOCK;
        }
    }
    return result;
}

/**
 * @brief Mock a user execution interval ending in exit or fault.
 * @param[in,out] session Running session.
 * @param[in] entry Virtual entry address.
 * @param[in] stack Exclusive stack top.
 * @param[in] resume Whether a native continuation is restored.
 * @return true after accepted native return.
 */
static lh_bool_t
enter(cnor_process_session_t *session, lh_uaddr_t entry, lh_uaddr_t stack, lh_bool_t resume)
{
    cnor_test_memory_t *memory = session->image->context;
    if (active != session->image->native || entry != CNOR_TEST_ELF_CODE ||
        stack != CNOR_TEST_STACK + CNOR_TEST_PAGE || resume)
    {
        return false;
    }
    ++memory->intervals;
    if (memory->fault)
    {
        return cnor_process_fault(session, entry, CNOR_EXCEPTION_PROTECTION);
    }
    cnor_syscall_request_t request = {1, 42, 0};
    cnor_syscall_result_t result;
    return !cnor_process_trap(session, &request, &result);
}

/**
 * @brief Return native resources only after private mappings have vanished.
 * @param[in,out] context Mock trusted memory.
 * @param[in] image Inactive prepared image.
 * @return true on successful return, false to simulate a retry.
 */
static lh_bool_t
reclaim(void *context, const cnor_process_image_t *image)
{
    cnor_test_memory_t *memory = context;
    cnor_virtual_mapping_t mapping;
    ++memory->reclaims;
    return !memory->fail_reclaim && active != image->native &&
           !cnor_virtual_lookup(image->space, image->entry, &mapping);
}

/**
 * @brief Detach the private event before frame reclamation.
 * @param[in,out] context Mock notification owner.
 * @param[in] image Inactive prepared image.
 * @return true when detached, false to simulate a retry.
 */
static lh_bool_t
detach(void *context, const cnor_process_image_t *image)
{
    cnor_test_memory_t *memory = context;
    ++memory->detaches;
    cnor_virtual_mapping_t mapping;
    if (memory->fail_detach || cnor_scheduler_has_waiter(memory->scheduler, &memory->event) ||
        !cnor_virtual_lookup(image->space, image->entry, &mapping))
    {
        return false;
    }
    (void)cnor_event_take(&memory->event);
    return true;
}

/**
 * @brief Force short successful reads through the actual extent backend.
 * @param[in,out] context Live extent volume.
 * @param[in] file Native cookie.
 * @param[in] offset File byte offset.
 * @param[out] data Writable destination.
 * @param[in] size Requested size.
 * @param[out] actual Actual transferred bytes.
 * @return true on successful bounded transfer.
 */
static lh_bool_t
short_read(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
           lh_usize_t *actual)
{
    cnor_fs_extent_t *volume = context;
    return volume->fs.read(context, file, offset, data, size > 512u ? 512u : size, actual);
}

/**
 * @brief Simulate a provider returning unexpected EOF before its advertised size.
 * @param[in,out] context Unused test context.
 * @param[in] file Native cookie.
 * @param[in] offset File offset.
 * @param[out] data Unmodified output buffer.
 * @param[in] size Requested bytes.
 * @param[out] actual Zero byte result.
 * @return true to model successful EOF.
 */
static lh_bool_t
early_eof(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
          lh_usize_t *actual)
{
    (void)context;
    (void)file;
    (void)offset;
    (void)data;
    (void)size;
    *actual = 0;
    return true;
}

/**
 * @brief Run selected loader or reclamation test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_memory_t memory;
    memset(&memory, 0, sizeof(memory));
    memset(memory.frames, 0xa5, sizeof(memory.frames));
    lh_u8_t bytes[CNOR_TEST_ELF_BYTES];
    cnor_test_elf_fixture(bytes);
    cnor_physical_t physical;
    cnor_physical_page_t frame_slots[CNOR_TEST_FRAMES];
    cnor_memory_range_t range = {CNOR_TEST_BASE, CNOR_TEST_FRAMES * CNOR_TEST_PAGE,
                                 CNOR_MEMORY_AVAILABLE};
    cnor_physical_config_t arena = {
        {CNOR_TEST_BASE, CNOR_TEST_FRAMES * CNOR_TEST_PAGE}, CNOR_TEST_PAGE, &range, 1, NULL, 0};
    cnor_virtual_backend_t backend = {map, unmap, lookup, &memory};
    cnor_virtual_t space;
    cnor_process_page_t slots[CNOR_TEST_FRAMES];
    cnor_process_pages_t pages;
    cnor_process_image_t image = {0};
    int native, continuation;
    cnor_process_load_config_t config = {
        CNOR_ELF32_MACHINE_X86, 1,       CNOR_TEST_ELF_CODE, 0x40100000, CNOR_TEST_STACK,
        CNOR_TEST_PAGE,         &native, &continuation,      &memory};
    lh_test_require(test, cnor_physical_init(&physical, frame_slots, CNOR_TEST_FRAMES, &arena));
    lh_test_require(test, cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
    lh_test_require(test, cnor_process_pages_init(&pages, &physical, &space, slots,
                                                  CNOR_TEST_FRAMES, fill, &memory));
    if (!strncmp(selected, "file_", 5))
    {
        lh_u8_t media[CNOR_TEST_PAGE * 3u], scratch[512], executable[CNOR_TEST_ELF_BYTES];
        cnor_fs_ramdisk_t disk;
        cnor_fs_extent_t volume;
        cnor_fs_extent_entry_t extent = {"probe.elf", 0, sizeof(media), 0, true};
        cnor_fs_vfs_t vfs;
        cnor_fs_vfs_mount_t mount = {0};
        cnor_fs_vfs_mount_t *mounts[1];
        cnor_fs_vfs_file_t file = {0};
        lh_test_require(test,
                        cnor_fs_ramdisk_init(&disk, media, sizeof(media), sizeof(scratch), true));
        lh_test_require(
            test, cnor_fs_extent_init(&volume, &disk.block, &extent, 1, scratch, sizeof(scratch)));
        cnor_fs_t provider = volume.fs;
        if (!strcmp(selected, "file_short"))
        {
            provider.read = short_read;
        }
        else if (!strcmp(selected, "file_eof"))
        {
            provider.read = early_eof;
        }
        else if (!strcmp(selected, "file_bad"))
        {
            bytes[0] = 0;
        }
        lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1) &&
                                  cnor_fs_vfs_mount(&vfs, &mount, "ram", &provider));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/probe.elf", CNOR_FS_WRITE, &file));
        lh_usize_t actual;
        lh_test_require(test, cnor_fs_vfs_write(&file, bytes, sizeof(bytes), &actual) &&
                                  actual == sizeof(bytes));
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/probe.elf", CNOR_FS_READ, &file));
        lh_usize_t capacity = sizeof(executable) - (!strcmp(selected, "file_capacity") ? 1u : 0u);
        lh_bool_t success = !strcmp(selected, "file_success") || !strcmp(selected, "file_short");
        lh_test_require(test, cnor_sys_process_load_elf_file(&pages, &file, executable, capacity,
                                                             &config, &image) == success);
        if (success)
        {
            lh_test_require(test, pages.count == 4 && image.entry == CNOR_TEST_ELF_CODE);
            lh_test_require(test, cnor_process_pages_release(&pages));
        }
        else
        {
            lh_test_require(test, !pages.count && !memory.fills);
        }
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        return;
    }
    else if (!strcmp(selected, "capacity"))
    {
        lh_test_require(
            test, cnor_process_pages_init(&pages, &physical, &space, slots, 3, fill, &memory));
    }
    else if (!strcmp(selected, "guard"))
    {
        lh_test_require(test, cnor_virtual_map(&space, CNOR_TEST_STACK - CNOR_TEST_PAGE,
                                               CNOR_TEST_BASE, false));
    }
    else if (!strcmp(selected, "fill_failure"))
    {
        memory.fail_fill = 3;
    }
    else if (!strcmp(selected, "map_failure") || !strcmp(selected, "rollback_retry"))
    {
        memory.fail_map = 3;
        memory.fail_unmap = !strcmp(selected, "rollback_retry");
    }
    else if (!strcmp(selected, "bad_file"))
    {
        bytes[0] = 0;
    }
    else if (!strcmp(selected, "entry_alignment"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 1);
        config.entry_alignment = 4;
    }
    else if (!strcmp(selected, "page_overlap"))
    {
        lh_u8_t *data = bytes + CNOR_ELF32_HEADER_BYTES + CNOR_ELF32_PROGRAM_BYTES;
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE + 0x20);
        cnor_test_elf_write32(data + CNOR_ELF32_P_FILESZ, 0);
        cnor_test_elf_write32(data + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_CODE_OFFSET + 0x20);
    }
    else if (!strcmp(selected, "exhaustion"))
    {
        for (lh_usize_t i = 0; i < CNOR_TEST_FRAMES - 2; ++i)
        {
            lh_u64_t frame;
            lh_test_require(test, cnor_physical_allocate(&physical, &frame));
        }
    }
    else if (!strcmp(selected, "partial"))
    {
        lh_u8_t *text = bytes + CNOR_ELF32_HEADER_BYTES;
        cnor_test_elf_write32(text + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE + 4);
        cnor_test_elf_write32(text + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_CODE_OFFSET + 4);
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 4);
        cnor_test_elf_write32(bytes + CNOR_TEST_ELF_CODE_OFFSET + 4, 0x11223344);
        lh_test_require(test,
                        cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        lh_test_require(test, image.entry == CNOR_TEST_ELF_CODE + 4 && memory.frames[0][0] == 0 &&
                                  memory.frames[0][3] == 0 && memory.frames[0][4] == 0x44 &&
                                  memory.frames[0][7] == 0x11 && memory.frames[0][8] == 0);
        lh_test_require(test, cnor_process_pages_release(&pages));
        return;
    }
    else if (!strcmp(selected, "foreign_mapping"))
    {
        lh_test_require(test,
                        cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        lh_test_require(test, cnor_process_pages_owns(&pages, image.entry));
        cnor_test_mapping_t *entry = find(&memory, image.entry);
        lh_test_require(test, entry);
        lh_u64_t owned = entry->frame;
        entry->frame = CNOR_TEST_BASE + 7 * CNOR_TEST_PAGE;
        lh_test_require(test, !cnor_process_pages_owns(&pages, image.entry));
        lh_test_require(test,
                        !cnor_process_pages_release(&pages) && pages.count == 1 && entry->present);
        entry->frame = owned;
        lh_test_require(test, cnor_process_pages_release(&pages) && !pages.count);
        return;
    }
    else if (!strcmp(selected, "cancel_ready") || !strcmp(selected, "cancel_waiting") ||
             !strcmp(selected, "cancel_detach_retry") || !strcmp(selected, "cancel_suspended"))
    {
        lh_test_require(test,
                        cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        cnor_space_t cpu;
        cnor_syscall_t calls;
        cnor_syscall_entry_t entry = {1, exit_call};
        cnor_scheduler_t scheduler;
        cnor_task_slot_t slot;
        cnor_process_instance_t instance;
        cnor_process_instance_config_t run = {&cpu, &calls, enter, 0, reclaim, &memory, detach};
        lh_test_require(test,
                        cnor_space_init(&cpu, select_root) && cnor_syscall_init(&calls, &entry, 1));
        lh_test_require(test, cnor_scheduler_init(&scheduler, &slot, 1) &&
                                  cnor_event_init(&memory.event));
        memory.scheduler = &scheduler;
        memory.suspend = !strcmp(selected, "cancel_suspended");
        memory.block = !memory.suspend && strcmp(selected, "cancel_ready") != 0;
        lh_test_require(test, cnor_process_instance_init(&instance, &pages, &image, &run));
        lh_test_require(test, cnor_process_instance_register(&instance, &scheduler));
        lh_test_require(test, !cnor_process_instance_register(&instance, &scheduler));
        if (memory.block || memory.suspend)
        {
            lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
            lh_test_require(test,
                            slot.status == (memory.block ? CNOR_TASK_WAITING : CNOR_TASK_READY) &&
                                memory.intervals == 1);
            lh_test_require(test,
                            cnor_process_instance_session(&instance)->outcome ==
                                (memory.block ? CNOR_PROCESS_BLOCKED : CNOR_PROCESS_SUSPENDED));
        }
        memory.fail_detach = !strcmp(selected, "cancel_detach_retry");
        lh_test_require(test, cnor_process_instance_cancel(&instance) == !memory.fail_detach);
        lh_test_require(test, !scheduler.count && !slot.resume && !slot.context && !slot.event);
        lh_test_require(test, cnor_process_instance_session(&instance)->outcome ==
                                      CNOR_PROCESS_CANCELLED &&
                                  !active && memory.detaches == 1);
        lh_test_require(test,
                        cnor_scheduler_signal(&scheduler, &memory.event) && memory.event.pending);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        lh_test_require(test, cnor_process_instance_resume(&instance) == CNOR_TASK_ERROR);
        if (memory.fail_detach)
        {
            lh_test_require(test, pages.count == 4 && !memory.reclaims && !instance.reaped);
            memory.fail_detach = false;
            lh_test_require(test, cnor_process_instance_reap(&instance) && memory.detaches == 2);
        }
        lh_test_require(test, instance.reaped && !pages.count && memory.reclaims == 1 &&
                                  cnor_process_instance_cancel(&instance));
        lh_test_require(test, memory.reclaims == 1 &&
                                  memory.intervals == (memory.block || memory.suspend ? 1u : 0u));
        return;
    }
    else if (!strcmp(selected, "success") || !strcmp(selected, "exit") ||
             !strcmp(selected, "fault") || !strcmp(selected, "reclaim_retry"))
    {
        lh_test_require(test,
                        cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        lh_test_require(test, pages.count == 4 && image.entry == CNOR_TEST_ELF_CODE &&
                                  image.stack == CNOR_TEST_STACK + CNOR_TEST_PAGE);
        cnor_virtual_mapping_t mapping;
        lh_test_require(test, cnor_virtual_lookup(&space, CNOR_TEST_ELF_CODE, &mapping) &&
                                  mapping.user && !mapping.writable);
        lh_test_require(test, cnor_virtual_lookup(&space, CNOR_TEST_ELF_DATA, &mapping) &&
                                  mapping.user && mapping.writable);
        lh_test_require(test,
                        !cnor_virtual_lookup(&space, CNOR_TEST_STACK - CNOR_TEST_PAGE, &mapping));
        lh_test_require(test, memory.frames[0][0] == 0xcd && memory.frames[1][0] == 0x90);
        for (lh_usize_t i = 4; i < CNOR_TEST_PAGE; ++i)
        {
            lh_test_require(test, memory.frames[0][i] == 0 && memory.frames[1][i] == 0);
        }
        for (lh_usize_t i = 0; i < CNOR_TEST_PAGE; ++i)
        {
            lh_test_require(test, memory.frames[2][i] == 0 && memory.frames[3][i] == 0);
        }
        if (!strcmp(selected, "success"))
        {
            lh_test_require(test, cnor_process_pages_release(&pages));
        }
        else
        {
            cnor_space_t cpu;
            cnor_syscall_t calls;
            cnor_syscall_entry_t entry = {1, exit_call};
            cnor_process_instance_t instance;
            cnor_process_instance_config_t run = {&cpu, &calls, enter, 0, reclaim, &memory, NULL};
            lh_test_require(test, cnor_space_init(&cpu, select_root) &&
                                      cnor_syscall_init(&calls, &entry, 1));
            lh_test_require(test, cnor_process_instance_init(&instance, &pages, &image, &run));
            lh_test_require(test, !cnor_process_instance_reap(&instance));
            memory.fault = !strcmp(selected, "fault");
            memory.fail_reclaim = !strcmp(selected, "reclaim_retry");
            lh_test_require(test, cnor_process_instance_resume(&instance) ==
                                      (memory.fail_reclaim ? CNOR_TASK_ERROR : CNOR_TASK_FINISHED));
            const cnor_process_session_t *session = cnor_process_instance_session(&instance);
            lh_test_require(test, !active && !pages.count && memory.intervals == 1 &&
                                      memory.reclaims == 1);
            lh_test_require(test, session->outcome ==
                                      (memory.fault ? CNOR_PROCESS_FAULTED : CNOR_PROCESS_EXITED));
            if (memory.fail_reclaim)
            {
                memory.fail_reclaim = false;
                lh_test_require(test,
                                cnor_process_instance_reap(&instance) && memory.reclaims == 2);
            }
            lh_usize_t reclaims = memory.reclaims;
            lh_test_require(test,
                            cnor_process_instance_reap(&instance) && memory.reclaims == reclaims);
            lh_test_require(test, cnor_process_instance_resume(&instance) == CNOR_TASK_ERROR);
            lh_test_require(test, !cnor_process_instance_cancel(&instance));
        }
        lh_test_require(test, !pages.count);
        for (lh_usize_t i = 0; i < 4; ++i)
        {
            lh_u64_t frame;
            lh_test_require(test, cnor_physical_allocate(&physical, &frame) &&
                                      frame == CNOR_TEST_BASE + i * CNOR_TEST_PAGE);
        }
        return;
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    image.entry = 123;
    lh_test_require(test, !cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
    lh_test_require(test, image.entry == 123);
    if (!strcmp(selected, "rollback_retry"))
    {
        lh_test_require(test, pages.count == 2);
        lh_u64_t frame;
        lh_test_require(test, cnor_physical_allocate(&physical, &frame) &&
                                  frame == CNOR_TEST_BASE + 2 * CNOR_TEST_PAGE);
        lh_test_require(test, cnor_physical_release(&physical, frame));
        memory.fail_unmap = false;
        lh_test_require(test, cnor_process_pages_release(&pages));
    }
    lh_test_require(test, !pages.count);
    if (strcmp(selected, "exhaustion"))
    {
        lh_u64_t frame;
        lh_test_require(test, cnor_physical_allocate(&physical, &frame) && frame == CNOR_TEST_BASE);
    }
    else
    {
        lh_u64_t frame;
        lh_test_require(test,
                        cnor_physical_allocate(&physical, &frame) &&
                            frame == CNOR_TEST_BASE + (CNOR_TEST_FRAMES - 2) * CNOR_TEST_PAGE);
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.process_load", "success", run_case),
    lh_test_entry_initializer("sys.process_load", "capacity", run_case),
    lh_test_entry_initializer("sys.process_load", "guard", run_case),
    lh_test_entry_initializer("sys.process_load", "fill_failure", run_case),
    lh_test_entry_initializer("sys.process_load", "map_failure", run_case),
    lh_test_entry_initializer("sys.process_load", "rollback_retry", run_case),
    lh_test_entry_initializer("sys.process_load", "bad_file", run_case),
    lh_test_entry_initializer("sys.process_load", "entry_alignment", run_case),
    lh_test_entry_initializer("sys.process_load", "page_overlap", run_case),
    lh_test_entry_initializer("sys.process_load", "exhaustion", run_case),
    lh_test_entry_initializer("sys.process_load", "partial", run_case),
    lh_test_entry_initializer("sys.process_load", "foreign_mapping", run_case),
    lh_test_entry_initializer("sys.process_load", "exit", run_case),
    lh_test_entry_initializer("sys.process_load", "fault", run_case),
    lh_test_entry_initializer("sys.process_load", "reclaim_retry", run_case),
    lh_test_entry_initializer("sys.process_load", "cancel_ready", run_case),
    lh_test_entry_initializer("sys.process_load", "cancel_waiting", run_case),
    lh_test_entry_initializer("sys.process_load", "cancel_detach_retry", run_case),
    lh_test_entry_initializer("sys.process_load", "cancel_suspended", run_case),
    lh_test_entry_initializer("sys.process_load", "file_success", run_case),
    lh_test_entry_initializer("sys.process_load", "file_short", run_case),
    lh_test_entry_initializer("sys.process_load", "file_capacity", run_case),
    lh_test_entry_initializer("sys.process_load", "file_eof", run_case),
    lh_test_entry_initializer("sys.process_load", "file_bad", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
