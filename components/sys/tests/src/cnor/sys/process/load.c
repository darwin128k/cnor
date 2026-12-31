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
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Return failure at the assertion site.
 * @param[in] condition Assertion expression.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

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
    uint8_t frames[CNOR_TEST_FRAMES][CNOR_TEST_PAGE];
    /**
     * @brief Mapping records.
     */
    cnor_test_mapping_t maps[CNOR_TEST_FRAMES];
    /**
     * @brief Number of frame initialization attempts.
     */
    size_t fills;
    /**
     * @brief Fail initialization on this attempt, or zero.
     */
    size_t fail_fill;
    /**
     * @brief Number of mapping attempts.
     */
    size_t maps_tried;
    /**
     * @brief Fail mapping on this attempt, or zero.
     */
    size_t fail_map;
    /**
     * @brief Fail unmap while true.
     */
    lh_bool_t fail_unmap;
    /**
     * @brief Native reclaim attempt count.
     */
    size_t reclaims;
    /**
     * @brief Simulate one native reclaim failure.
     */
    lh_bool_t fail_reclaim;
    /**
     * @brief Native execution interval counter.
     */
    size_t intervals;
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
    size_t detaches;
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
    for (size_t i = 0; i < CNOR_TEST_FRAMES; ++i)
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
    for (size_t i = 0; i < CNOR_TEST_FRAMES; ++i)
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
fill(void *context, lh_u64_t physical, size_t page_bytes, size_t offset, const uint8_t *source,
     size_t count)
{
    cnor_test_memory_t *memory = context;
    if (++memory->fills == memory->fail_fill || page_bytes != CNOR_TEST_PAGE ||
        physical < CNOR_TEST_BASE || physical >= CNOR_TEST_BASE + CNOR_TEST_FRAMES * CNOR_TEST_PAGE)
    {
        return false;
    }
    size_t index = (size_t)((physical - CNOR_TEST_BASE) / CNOR_TEST_PAGE);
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
short_read(void *context, uint32_t file, lh_u64_t offset, uint8_t *data, size_t size,
           size_t *actual)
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
early_eof(void *context, uint32_t file, lh_u64_t offset, uint8_t *data, size_t size, size_t *actual)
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
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for failed checks, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    cnor_test_memory_t memory;
    memset(&memory, 0, sizeof(memory));
    memset(memory.frames, 0xa5, sizeof(memory.frames));
    uint8_t bytes[CNOR_TEST_ELF_BYTES];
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
    CHECK(cnor_physical_init(&physical, frame_slots, CNOR_TEST_FRAMES, &arena));
    CHECK(cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
    CHECK(
        cnor_process_pages_init(&pages, &physical, &space, slots, CNOR_TEST_FRAMES, fill, &memory));
    if (!strncmp(argv[1], "file_", 5))
    {
        uint8_t media[CNOR_TEST_PAGE * 3u], scratch[512], executable[CNOR_TEST_ELF_BYTES];
        cnor_fs_ramdisk_t disk;
        cnor_fs_extent_t volume;
        cnor_fs_extent_entry_t extent = {"probe.elf", 0, sizeof(media), 0, true};
        cnor_fs_vfs_t vfs;
        cnor_fs_vfs_mount_t mount = {0};
        cnor_fs_vfs_mount_t *mounts[1];
        cnor_fs_vfs_file_t file = {0};
        CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), sizeof(scratch), true));
        CHECK(cnor_fs_extent_init(&volume, &disk.block, &extent, 1, scratch, sizeof(scratch)));
        cnor_fs_t provider = volume.fs;
        if (!strcmp(argv[1], "file_short"))
        {
            provider.read = short_read;
        }
        else if (!strcmp(argv[1], "file_eof"))
        {
            provider.read = early_eof;
        }
        else if (!strcmp(argv[1], "file_bad"))
        {
            bytes[0] = 0;
        }
        CHECK(cnor_fs_vfs_init(&vfs, mounts, 1) &&
              cnor_fs_vfs_mount(&vfs, &mount, "ram", &provider));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/probe.elf", CNOR_FS_WRITE, &file));
        size_t actual;
        CHECK(cnor_fs_vfs_write(&file, bytes, sizeof(bytes), &actual) && actual == sizeof(bytes));
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/probe.elf", CNOR_FS_READ, &file));
        size_t capacity = sizeof(executable) - (!strcmp(argv[1], "file_capacity") ? 1u : 0u);
        lh_bool_t success = !strcmp(argv[1], "file_success") || !strcmp(argv[1], "file_short");
        CHECK(cnor_sys_process_load_elf_file(&pages, &file, executable, capacity, &config,
                                             &image) == success);
        if (success)
        {
            CHECK(pages.count == 4 && image.entry == CNOR_TEST_ELF_CODE);
            CHECK(cnor_process_pages_release(&pages));
        }
        else
        {
            CHECK(!pages.count && !memory.fills);
        }
        CHECK(cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        return 0;
    }
    else if (!strcmp(argv[1], "capacity"))
    {
        CHECK(cnor_process_pages_init(&pages, &physical, &space, slots, 3, fill, &memory));
    }
    else if (!strcmp(argv[1], "guard"))
    {
        CHECK(cnor_virtual_map(&space, CNOR_TEST_STACK - CNOR_TEST_PAGE, CNOR_TEST_BASE, false));
    }
    else if (!strcmp(argv[1], "fill_failure"))
    {
        memory.fail_fill = 3;
    }
    else if (!strcmp(argv[1], "map_failure") || !strcmp(argv[1], "rollback_retry"))
    {
        memory.fail_map = 3;
        memory.fail_unmap = !strcmp(argv[1], "rollback_retry");
    }
    else if (!strcmp(argv[1], "bad_file"))
    {
        bytes[0] = 0;
    }
    else if (!strcmp(argv[1], "entry_alignment"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 1);
        config.entry_alignment = 4;
    }
    else if (!strcmp(argv[1], "page_overlap"))
    {
        uint8_t *data = bytes + CNOR_ELF32_HEADER_BYTES + CNOR_ELF32_PROGRAM_BYTES;
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE + 0x20);
        cnor_test_elf_write32(data + CNOR_ELF32_P_FILESZ, 0);
        cnor_test_elf_write32(data + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_CODE_OFFSET + 0x20);
    }
    else if (!strcmp(argv[1], "exhaustion"))
    {
        for (size_t i = 0; i < CNOR_TEST_FRAMES - 2; ++i)
        {
            lh_u64_t frame;
            CHECK(cnor_physical_allocate(&physical, &frame));
        }
    }
    else if (!strcmp(argv[1], "partial"))
    {
        uint8_t *text = bytes + CNOR_ELF32_HEADER_BYTES;
        cnor_test_elf_write32(text + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE + 4);
        cnor_test_elf_write32(text + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_CODE_OFFSET + 4);
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 4);
        cnor_test_elf_write32(bytes + CNOR_TEST_ELF_CODE_OFFSET + 4, 0x11223344);
        CHECK(cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        CHECK(image.entry == CNOR_TEST_ELF_CODE + 4 && memory.frames[0][0] == 0 &&
              memory.frames[0][3] == 0 && memory.frames[0][4] == 0x44 &&
              memory.frames[0][7] == 0x11 && memory.frames[0][8] == 0);
        CHECK(cnor_process_pages_release(&pages));
        return 0;
    }
    else if (!strcmp(argv[1], "foreign_mapping"))
    {
        CHECK(cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        CHECK(cnor_process_pages_owns(&pages, image.entry));
        cnor_test_mapping_t *entry = find(&memory, image.entry);
        CHECK(entry);
        lh_u64_t owned = entry->frame;
        entry->frame = CNOR_TEST_BASE + 7 * CNOR_TEST_PAGE;
        CHECK(!cnor_process_pages_owns(&pages, image.entry));
        CHECK(!cnor_process_pages_release(&pages) && pages.count == 1 && entry->present);
        entry->frame = owned;
        CHECK(cnor_process_pages_release(&pages) && !pages.count);
        return 0;
    }
    else if (!strcmp(argv[1], "cancel_ready") || !strcmp(argv[1], "cancel_waiting") ||
             !strcmp(argv[1], "cancel_detach_retry") || !strcmp(argv[1], "cancel_suspended"))
    {
        CHECK(cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        cnor_space_t cpu;
        cnor_syscall_t calls;
        cnor_syscall_entry_t entry = {1, exit_call};
        cnor_scheduler_t scheduler;
        cnor_task_slot_t slot;
        cnor_process_instance_t instance;
        cnor_process_instance_config_t run = {&cpu, &calls, enter, 0, reclaim, &memory, detach};
        CHECK(cnor_space_init(&cpu, select_root) && cnor_syscall_init(&calls, &entry, 1));
        CHECK(cnor_scheduler_init(&scheduler, &slot, 1) && cnor_event_init(&memory.event));
        memory.scheduler = &scheduler;
        memory.suspend = !strcmp(argv[1], "cancel_suspended");
        memory.block = !memory.suspend && strcmp(argv[1], "cancel_ready") != 0;
        CHECK(cnor_process_instance_init(&instance, &pages, &image, &run));
        CHECK(cnor_process_instance_register(&instance, &scheduler));
        CHECK(!cnor_process_instance_register(&instance, &scheduler));
        if (memory.block || memory.suspend)
        {
            CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
            CHECK(slot.status == (memory.block ? CNOR_TASK_WAITING : CNOR_TASK_READY) &&
                  memory.intervals == 1);
            CHECK(cnor_process_instance_session(&instance)->outcome ==
                  (memory.block ? CNOR_PROCESS_BLOCKED : CNOR_PROCESS_SUSPENDED));
        }
        memory.fail_detach = !strcmp(argv[1], "cancel_detach_retry");
        CHECK(cnor_process_instance_cancel(&instance) == !memory.fail_detach);
        CHECK(!scheduler.count && !slot.resume && !slot.context && !slot.event);
        CHECK(cnor_process_instance_session(&instance)->outcome == CNOR_PROCESS_CANCELLED &&
              !active && memory.detaches == 1);
        CHECK(cnor_scheduler_signal(&scheduler, &memory.event) && memory.event.pending);
        CHECK(cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
        CHECK(cnor_process_instance_resume(&instance) == CNOR_TASK_ERROR);
        if (memory.fail_detach)
        {
            CHECK(pages.count == 4 && !memory.reclaims && !instance.reaped);
            memory.fail_detach = false;
            CHECK(cnor_process_instance_reap(&instance) && memory.detaches == 2);
        }
        CHECK(instance.reaped && !pages.count && memory.reclaims == 1 &&
              cnor_process_instance_cancel(&instance));
        CHECK(memory.reclaims == 1 &&
              memory.intervals == (memory.block || memory.suspend ? 1u : 0u));
        return 0;
    }
    else if (!strcmp(argv[1], "success") || !strcmp(argv[1], "exit") || !strcmp(argv[1], "fault") ||
             !strcmp(argv[1], "reclaim_retry"))
    {
        CHECK(cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
        CHECK(pages.count == 4 && image.entry == CNOR_TEST_ELF_CODE &&
              image.stack == CNOR_TEST_STACK + CNOR_TEST_PAGE);
        cnor_virtual_mapping_t mapping;
        CHECK(cnor_virtual_lookup(&space, CNOR_TEST_ELF_CODE, &mapping) && mapping.user &&
              !mapping.writable);
        CHECK(cnor_virtual_lookup(&space, CNOR_TEST_ELF_DATA, &mapping) && mapping.user &&
              mapping.writable);
        CHECK(!cnor_virtual_lookup(&space, CNOR_TEST_STACK - CNOR_TEST_PAGE, &mapping));
        CHECK(memory.frames[0][0] == 0xcd && memory.frames[1][0] == 0x90);
        for (size_t i = 4; i < CNOR_TEST_PAGE; ++i)
        {
            CHECK(memory.frames[0][i] == 0 && memory.frames[1][i] == 0);
        }
        for (size_t i = 0; i < CNOR_TEST_PAGE; ++i)
        {
            CHECK(memory.frames[2][i] == 0 && memory.frames[3][i] == 0);
        }
        if (!strcmp(argv[1], "success"))
        {
            CHECK(cnor_process_pages_release(&pages));
        }
        else
        {
            cnor_space_t cpu;
            cnor_syscall_t calls;
            cnor_syscall_entry_t entry = {1, exit_call};
            cnor_process_instance_t instance;
            cnor_process_instance_config_t run = {&cpu, &calls, enter, 0, reclaim, &memory, NULL};
            CHECK(cnor_space_init(&cpu, select_root) && cnor_syscall_init(&calls, &entry, 1));
            CHECK(cnor_process_instance_init(&instance, &pages, &image, &run));
            CHECK(!cnor_process_instance_reap(&instance));
            memory.fault = !strcmp(argv[1], "fault");
            memory.fail_reclaim = !strcmp(argv[1], "reclaim_retry");
            CHECK(cnor_process_instance_resume(&instance) ==
                  (memory.fail_reclaim ? CNOR_TASK_ERROR : CNOR_TASK_FINISHED));
            const cnor_process_session_t *session = cnor_process_instance_session(&instance);
            CHECK(!active && !pages.count && memory.intervals == 1 && memory.reclaims == 1);
            CHECK(session->outcome == (memory.fault ? CNOR_PROCESS_FAULTED : CNOR_PROCESS_EXITED));
            if (memory.fail_reclaim)
            {
                memory.fail_reclaim = false;
                CHECK(cnor_process_instance_reap(&instance) && memory.reclaims == 2);
            }
            size_t reclaims = memory.reclaims;
            CHECK(cnor_process_instance_reap(&instance) && memory.reclaims == reclaims);
            CHECK(cnor_process_instance_resume(&instance) == CNOR_TASK_ERROR);
            CHECK(!cnor_process_instance_cancel(&instance));
        }
        CHECK(!pages.count);
        for (size_t i = 0; i < 4; ++i)
        {
            lh_u64_t frame;
            CHECK(cnor_physical_allocate(&physical, &frame) &&
                  frame == CNOR_TEST_BASE + i * CNOR_TEST_PAGE);
        }
        return 0;
    }
    else
    {
        return 2;
    }
    image.entry = 123;
    CHECK(!cnor_process_load_elf32(&pages, bytes, sizeof(bytes), &config, &image));
    CHECK(image.entry == 123);
    if (!strcmp(argv[1], "rollback_retry"))
    {
        CHECK(pages.count == 2);
        lh_u64_t frame;
        CHECK(cnor_physical_allocate(&physical, &frame) &&
              frame == CNOR_TEST_BASE + 2 * CNOR_TEST_PAGE);
        CHECK(cnor_physical_release(&physical, frame));
        memory.fail_unmap = false;
        CHECK(cnor_process_pages_release(&pages));
    }
    CHECK(!pages.count);
    if (strcmp(argv[1], "exhaustion"))
    {
        lh_u64_t frame;
        CHECK(cnor_physical_allocate(&physical, &frame) && frame == CNOR_TEST_BASE);
    }
    else
    {
        lh_u64_t frame;
        CHECK(cnor_physical_allocate(&physical, &frame) &&
              frame == CNOR_TEST_BASE + (CNOR_TEST_FRAMES - 2) * CNOR_TEST_PAGE);
    }
    return 0;
}
