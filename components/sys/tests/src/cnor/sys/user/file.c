/**
 * @file
 * @brief Hosted user file permission, copy-boundary and terminal-lifetime tests.
 */
#include "cnor/sys/user/file.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief First private test page and page size.
 */
#ifndef CNOR_TEST_FILE_PAGE
#    define CNOR_TEST_FILE_PAGE 4096u
#endif /* CNOR_TEST_FILE_PAGE */
/**
 * @brief Address of the user pathname.
 */
#ifndef CNOR_TEST_FILE_PATH
#    define CNOR_TEST_FILE_PATH 0x1000u
#endif /* CNOR_TEST_FILE_PATH */
/**
 * @brief Address of the transfer request.
 */
#ifndef CNOR_TEST_FILE_IO
#    define CNOR_TEST_FILE_IO 0x1100u
#endif /* CNOR_TEST_FILE_IO */
/**
 * @brief Writable cross-page buffer address.
 */
#ifndef CNOR_TEST_FILE_BUFFER
#    define CNOR_TEST_FILE_BUFFER 0x1ffcu
#endif /* CNOR_TEST_FILE_BUFFER */
/**
 * @brief Read-only private page address.
 */
#ifndef CNOR_TEST_FILE_RO
#    define CNOR_TEST_FILE_RO 0x3000u
#endif /* CNOR_TEST_FILE_RO */
/**
 * @brief Mapped but unowned foreign page address.
 */
#ifndef CNOR_TEST_FILE_FOREIGN
#    define CNOR_TEST_FILE_FOREIGN 0x4000u
#endif /* CNOR_TEST_FILE_FOREIGN */

/**
 * @brief Mock native user address space and copy counters.
 */
struct cnor_test_file_memory
{
    /**
     * @brief Three private pages starting at the pathname address.
     */
    lh_u8_t bytes[CNOR_TEST_FILE_PAGE * 3u];
    /**
     * @brief Native read count.
     */
    unsigned reads;
    /**
     * @brief Native write count.
     */
    unsigned writes;
    /**
     * @brief Inject temporary copy-to-user failure.
     */
    lh_bool_t fail_write;
};
/**
 * @brief Alias for one simulated private memory.
 */
typedef struct cnor_test_file_memory cnor_test_file_memory_t;

/**
 * @brief Lookup immutable test translations, including a foreign user page.
 * @param[in] context Unused mock context.
 * @param[in] address Requested page base.
 * @param[out] mapping Resolved mapping.
 * @return true for the configured range.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    (void)context;
    if (address < CNOR_TEST_FILE_PATH || address > CNOR_TEST_FILE_FOREIGN ||
        address % CNOR_TEST_FILE_PAGE)
    {
        return false;
    }
    mapping->physical = address + 0x8000u;
    mapping->user = true;
    mapping->writable = address != CNOR_TEST_FILE_RO;
    return true;
}

/**
 * @brief Reject unused map operations.
 * @param[in,out] context Unused test state.
 * @param[in] address Virtual base.
 * @param[in] physical Physical base.
 * @param[in] writable Write permission.
 * @param[in] user User visibility.
 * @return false, no mapping made.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t physical, lh_bool_t writable, lh_bool_t user)
{
    (void)context;
    (void)address;
    (void)physical;
    (void)writable;
    (void)user;
    return false;
}

/**
 * @brief Reject unused unmap operations.
 * @param[in,out] context Unused test state.
 * @param[in] address Virtual base.
 * @return false.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    (void)context;
    (void)address;
    return false;
}

/**
 * @brief Copy checked user bytes from simulated storage.
 * @param[in,out] context Simulated native memory.
 * @param[in] address Validated virtual address.
 * @param[out] data Writable kernel buffer.
 * @param[in] size Validated length.
 * @return true on an in-bounds copy.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    cnor_test_file_memory_t *m = context;
    ++m->reads;
    if (address < CNOR_TEST_FILE_PATH || address - CNOR_TEST_FILE_PATH > sizeof(m->bytes) ||
        size > sizeof(m->bytes) - (address - CNOR_TEST_FILE_PATH))
    {
        return false;
    }
    memcpy(data, m->bytes + address - CNOR_TEST_FILE_PATH, size);
    return true;
}

/**
 * @brief Copy kernel bytes to simulated writable memory.
 * @param[in,out] context Simulated native memory.
 * @param[in] address Validated writable virtual address.
 * @param[in] data Kernel source.
 * @param[in] size Validated length.
 * @return true on successful copy.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    cnor_test_file_memory_t *m = context;
    ++m->writes;
    if (m->fail_write || address < CNOR_TEST_FILE_PATH || address >= CNOR_TEST_FILE_RO ||
        size > CNOR_TEST_FILE_RO - address)
    {
        return false;
    }
    memcpy(m->bytes + address - CNOR_TEST_FILE_PATH, data, size);
    return true;
}

/**
 * @brief Encode one little-endian test wire word.
 * @param[out] bytes Four writable bytes.
 * @param[in] value Scalar value.
 */
static void
word(lh_u8_t *bytes, lh_u32_t value)
{
    for (lh_usize_t i = 0; i < 4; ++i)
    {
        bytes[i] = (lh_u8_t)(value >> (i * 8u));
    }
}

/**
 * @brief Write the fixed user transfer descriptor.
 * @param[in,out] memory Simulated user memory.
 * @param[in] address User buffer.
 * @param[in] size Requested byte count.
 */
static void
io(cnor_test_file_memory_t *memory, lh_u32_t address, lh_u32_t size)
{
    lh_u8_t *wire = memory->bytes + CNOR_TEST_FILE_IO - CNOR_TEST_FILE_PATH;
    word(wire, address);
    word(wire + 4, size);
}

/**
 * @brief Dispatch one normalized test file operation.
 * @param[in,out] table Initialized file namespace.
 * @param[in] number Operation number.
 * @param[in] first Scalar argument.
 * @param[in] second Scalar argument.
 * @return Scalar result.
 */
static cnor_syscall_result_t
call(cnor_sys_user_file_t *table, lh_u32_t number, lh_u32_t first, lh_u32_t second)
{
    cnor_syscall_request_t req = {number, first, second};
    return cnor_sys_user_file_call(table, &req);
}

/**
 * @brief Inject temporary close failure into the trusted provider.
 */
static lh_bool_t fail_close;

/**
 * @brief Wrap volume close for retry-safe terminal cleanup checks.
 * @param[in,out] context Live extent volume.
 * @param[in] file Native cookie.
 * @return true on successful close.
 */
static lh_bool_t
retry_close(void *context, lh_u32_t file)
{
    cnor_fs_extent_t *volume = context;
    return !fail_close && volume->fs.close(context, file);
}

/**
 * @brief Path of the last creation, removal or renaming.
 */
static char created[CNOR_SYS_USER_FILE_PATH_BYTES];
/**
 * @brief Last requested file length.
 */
static lh_u64_t resized;

/**
 * @brief Remember a file creation.
 * @param[in,out] context Live extent volume.
 * @param[in] path Mount-relative path.
 * @return false for the name that is taken.
 */
static lh_bool_t
create(void *context, const char *path)
{
    (void)context;
    strcpy(created, path);
    return strcmp(path, "taken") != 0;
}

/**
 * @brief Remember a removal with a mark in place of the first letter.
 * @param[in,out] context Live extent volume.
 * @param[in] path Mount-relative path.
 * @return false for the name that is taken.
 */
static lh_bool_t
erase(void *context, const char *path)
{
    lh_bool_t done = create(context, path);
    created[0] = '-';
    return done;
}

/**
 * @brief Remember the creation of a directory with a mark in place of the first letter.
 * @param[in,out] context Live extent volume.
 * @param[in] path Mount-relative path.
 * @return false for the name that is taken.
 */
static lh_bool_t
make(void *context, const char *path)
{
    lh_bool_t done = create(context, path);
    created[0] = '+';
    return done;
}

/**
 * @brief Remember a renaming as both paths with an arrow.
 * @param[in,out] context Live extent volume.
 * @param[in] from Old mount-relative path.
 * @param[in] to New mount-relative path.
 * @return false for the name that is taken.
 */
static lh_bool_t
move(void *context, const char *from, const char *to)
{
    (void)context;
    lh_usize_t length = strlen(from);
    if (length + 1u + strlen(to) >= sizeof(created))
    {
        return false;
    }
    strcpy(created, from);
    created[length] = '>';
    strcpy(created + length + 1u, to);
    return strcmp(to, "taken") != 0;
}

/**
 * @brief Remember a length change.
 * @param[in,out] context Live extent volume.
 * @param[in] file Native cookie.
 * @param[in] size New length.
 * @return false for a length that does not fit.
 */
static lh_bool_t
resize(void *context, lh_u32_t file, lh_u64_t size)
{
    (void)context;
    resized = size;
    return file && size != 13u;
}

/**
 * @brief Create, remove and resize files with and without permission.
 * @param[in,out] test Running test.
 * @param[in,out] vfs Namespace with the volume mounted at /ram.
 * @param[in] access Copy binding.
 * @param[in,out] memory Simulated user memory.
 */
static void
change(lh_test_t *test, cnor_fs_vfs_t *vfs, const cnor_sys_user_file_access_t *access,
       cnor_test_file_memory_t *memory)
{
    /**
     * @brief Path and expected status of a creation or removal.
     */
    static const struct
    {
        /**
         * @brief Requested path.
         */
        const char *path;
        /**
         * @brief Expected status.
         */
        lh_u32_t status;
    } requests[] = {
        {"/ram/box/new", CNOR_SYSCALL_OK},        {"/ram/box/a/b", CNOR_SYSCALL_OK},
        {"/ram/taken", CNOR_SYSCALL_UNAVAILABLE}, {"/ram/box", CNOR_SYSCALL_DENIED},
        {"/ram/boxer", CNOR_SYSCALL_DENIED},      {"/ram/bo", CNOR_SYSCALL_DENIED},
        {"/ram/look/new", CNOR_SYSCALL_DENIED},   {"/ram/box/../ro", CNOR_SYSCALL_UNAVAILABLE},
        {"/ram/box/", CNOR_SYSCALL_UNAVAILABLE},  {"", CNOR_SYSCALL_DENIED}};

    /**
     * @brief Call number and the mark that its operation leaves.
     */
    static const struct
    {
        /**
         * @brief Call number.
         */
        lh_u32_t number;
        /**
         * @brief First letter of the remembered path, zero for the unchanged one.
         */
        char mark;
    } operations[] = {{CNOR_SYS_USER_FILE_CREATE, 0},
                      {CNOR_SYS_USER_FILE_REMOVE, '-'},
                      {CNOR_SYS_USER_FILE_MKDIR, '+'}};

    const cnor_sys_user_file_grant_t grants[] = {{"/ram/box", CNOR_FS_READ_WRITE, true},
                                                 {"/ram/taken", CNOR_FS_WRITE, false},
                                                 {"/ram/look", CNOR_FS_READ, true},
                                                 {"/ram/data", CNOR_FS_READ_WRITE, false},
                                                 {"/ram/ro", CNOR_FS_READ, false}};
    cnor_sys_user_file_t table;
    cnor_sys_user_file_slot_t slots[1];
    lh_test_require(test, cnor_sys_user_file_init(&table, vfs, grants, 5, slots, 1, access));
    for (lh_usize_t j = 0; j < sizeof(operations) / sizeof(operations[0]); ++j)
    {
        lh_u32_t number = operations[j].number;
        for (lh_usize_t i = 0; i < sizeof(requests) / sizeof(requests[0]); ++i)
        {
            const char *path = requests[i].path;
            created[0] = 0;
            strcpy((char *)memory->bytes, path);
            lh_test_require(test, call(&table, number, CNOR_TEST_FILE_PATH, 0).status ==
                                      requests[i].status);
            if (requests[i].status == CNOR_SYSCALL_OK)
            {
                lh_test_require(test,
                                created[0] == (operations[j].mark ? operations[j].mark : path[5]));
                lh_test_require(test, !strcmp(created + 1, path + 6));
            }
            lh_test_require(test, requests[i].status != CNOR_SYSCALL_DENIED || !created[0]);
        }
        strcpy((char *)memory->bytes, "/ram/box/new");
        lh_test_require(test,
                        call(&table, number, CNOR_TEST_FILE_PATH, 1).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, call(&table, number, CNOR_TEST_FILE_FOREIGN, 0).status ==
                                  CNOR_SYSCALL_DENIED);
    }
    strcpy((char *)memory->bytes, "/ram/ro");
    lh_u32_t token = call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).value;
    lh_test_require(test, token && call(&table, CNOR_SYS_USER_FILE_RESIZE, token, 1).status ==
                                       CNOR_SYSCALL_DENIED);
    lh_test_require(test,
                    call(&table, CNOR_SYS_USER_FILE_CLOSE, token, 0).status == CNOR_SYSCALL_OK);
    strcpy((char *)memory->bytes, "/ram/data");
    token = call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_WRITE).value;
    lh_test_require(test, token && !resized);
    lh_test_require(
        test, call(&table, CNOR_SYS_USER_FILE_RESIZE, token, CNOR_SYS_USER_FILE_GROWTH_BYTES + 1u)
                          .status == CNOR_SYSCALL_DENIED &&
                  !resized);
    lh_test_require(
        test,
        call(&table, CNOR_SYS_USER_FILE_RESIZE, token, CNOR_SYS_USER_FILE_GROWTH_BYTES).status ==
                CNOR_SYSCALL_OK &&
            resized == CNOR_SYS_USER_FILE_GROWTH_BYTES);
    lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_RESIZE, token, 13).status ==
                              CNOR_SYSCALL_UNAVAILABLE);
    lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_RESIZE, token + 1u, 1).status ==
                              CNOR_SYSCALL_DENIED);
    lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_RENAME + 1u, token, 1).status ==
                              CNOR_SYSCALL_UNSUPPORTED);
    lh_test_require(test, cnor_sys_user_file_close_all(&table));
    for (lh_usize_t j = 0; j < sizeof(operations) / sizeof(operations[0]); ++j)
    {
        lh_test_require(test, call(&table, operations[j].number, CNOR_TEST_FILE_PATH, 0).status ==
                                  CNOR_SYSCALL_DENIED);
    }
}

/**
 * @brief Rename files with and without permission for both paths.
 * @param[in,out] test Running test.
 * @param[in,out] vfs Namespace with the volume mounted at /ram.
 * @param[in] access Copy binding.
 * @param[in,out] memory Simulated user memory.
 */
static void
move_files(lh_test_t *test, cnor_fs_vfs_t *vfs, const cnor_sys_user_file_access_t *access,
           cnor_test_file_memory_t *memory)
{
    /**
     * @brief Both paths and the expected status.
     */
    static const struct
    {
        /**
         * @brief Old and new path.
         */
        const char *from, *to;
        /**
         * @brief Expected status.
         */
        lh_u32_t status;
    } requests[] = {{"/ram/box/a", "/ram/box/b", CNOR_SYSCALL_OK},
                    {"/ram/box/a", "/ram/drop/b", CNOR_SYSCALL_OK},
                    {"/ram/box/a", "/ram/taken", CNOR_SYSCALL_UNAVAILABLE},
                    {"/ram/drop/a", "/ram/box/b", CNOR_SYSCALL_DENIED},
                    {"/ram/look/a", "/ram/box/b", CNOR_SYSCALL_DENIED},
                    {"/ram/box/a", "/ram/look/b", CNOR_SYSCALL_DENIED},
                    {"/ram/box", "/ram/box/b", CNOR_SYSCALL_DENIED},
                    {"/ram/box/a", "/ram/other", CNOR_SYSCALL_DENIED},
                    {"/ram/box/../look/a", "/ram/box/b", CNOR_SYSCALL_UNAVAILABLE}};

    const cnor_sys_user_file_grant_t grants[] = {{"/ram/box", CNOR_FS_READ_WRITE, true},
                                                 {"/ram/drop", CNOR_FS_WRITE, true},
                                                 {"/ram/look", CNOR_FS_READ, true},
                                                 {"/ram/taken", CNOR_FS_WRITE, false}};
    const lh_u32_t second = CNOR_TEST_FILE_PATH + CNOR_SYS_USER_FILE_PATH_BYTES;
    cnor_sys_user_file_t table;
    cnor_sys_user_file_slot_t slots[1];
    lh_test_require(test, cnor_sys_user_file_init(&table, vfs, grants, 4, slots, 1, access));
    for (lh_usize_t i = 0; i < sizeof(requests) / sizeof(requests[0]); ++i)
    {
        char expected[CNOR_SYS_USER_FILE_PATH_BYTES];
        created[0] = 0;
        strcpy((char *)memory->bytes, requests[i].from);
        strcpy((char *)memory->bytes + CNOR_SYS_USER_FILE_PATH_BYTES, requests[i].to);
        lh_test_require(
            test, call(&table, CNOR_SYS_USER_FILE_RENAME, CNOR_TEST_FILE_PATH, second).status ==
                      requests[i].status);
        lh_usize_t length = strlen(requests[i].from + 5);
        strcpy(expected, requests[i].from + 5);
        expected[length] = '>';
        strcpy(expected + length + 1u, requests[i].to + 5);
        lh_test_require(test, requests[i].status != CNOR_SYSCALL_OK || !strcmp(created, expected));
        lh_test_require(test, requests[i].status != CNOR_SYSCALL_DENIED || !created[0]);
    }
    created[0] = 0;
    strcpy((char *)memory->bytes, "/ram/box/a");
    lh_test_require(
        test, call(&table, CNOR_SYS_USER_FILE_RENAME, CNOR_TEST_FILE_PATH, CNOR_TEST_FILE_FOREIGN)
                      .status == CNOR_SYSCALL_DENIED);
    lh_test_require(
        test, call(&table, CNOR_SYS_USER_FILE_RENAME, CNOR_TEST_FILE_FOREIGN, CNOR_TEST_FILE_PATH)
                      .status == CNOR_SYSCALL_DENIED);
    lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_RENAME, CNOR_TEST_FILE_PATH, 0).status ==
                              CNOR_SYSCALL_DENIED);
    lh_test_require(test, !created[0] && cnor_sys_user_file_close_all(&table));
}

/**
 * @brief Run selected security and transfer tests.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_file_memory_t memory = {0};
    cnor_virtual_backend_t backend = {map, unmap, lookup, &memory};
    cnor_virtual_t space;
    lh_test_require(test, cnor_virtual_init(&space, CNOR_TEST_FILE_PAGE, &backend));
    cnor_process_page_t owned[] = {
        {0x1000, 0x9000, true}, {0x2000, 0xa000, true}, {0x3000, 0xb000, true}};
    cnor_process_pages_t pages = {0};
    pages.space = &space;
    pages.slots = owned;
    pages.count = 3;
    pages.page_bytes = CNOR_TEST_FILE_PAGE;
    lh_u8_t media[96] = {0}, scratch_sector[16], scratch[16];
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t volume;
    cnor_fs_extent_entry_t entries[] = {
        {"data", 0, 32, 0, true}, {"secret", 32, 32, 4, true}, {"ro", 64, 32, 4, false}};
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    lh_test_require(test, cnor_fs_extent_init(&volume, &disk.block, entries, 3, scratch_sector,
                                              sizeof(scratch_sector)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_t provider = volume.fs;
    provider.close = retry_close;
    provider.create = create;
    provider.resize = resize;
    provider.remove = erase;
    provider.mkdir = make;
    provider.rename = move;
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1) &&
                              cnor_fs_vfs_mount(&vfs, &mount, "ram", &provider));
    cnor_sys_user_file_access_t access = {&pages,  read_user, write_user,
                                          &memory, scratch,   sizeof(scratch)};
    const cnor_sys_user_file_grant_t grants[] = {{"/ram/data", CNOR_FS_READ_WRITE, false},
                                                 {"/ram/ro", CNOR_FS_READ, false}};
    cnor_sys_user_file_t table, other;
    cnor_sys_user_file_slot_t slots[1], other_slots[1];
    lh_test_require(test, cnor_sys_user_file_init(&table, &vfs, grants, 2, slots, 1, &access));
    lh_test_require(test, cnor_sys_user_file_init(&other, &vfs, NULL, 0, other_slots, 1, &access));
    strcpy((char *)memory.bytes, "/ram/data");
    const lh_u8_t payload[] = {1, 2, 3, 4, 5, 6, 7, 8};
    memcpy(memory.bytes + CNOR_TEST_FILE_BUFFER - CNOR_TEST_FILE_PATH, payload, sizeof(payload));
    if (!strcmp(selected, "grant"))
    {
        strcpy((char *)memory.bytes, "/ram/secret");
        lh_test_require(
            test, call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).status ==
                      CNOR_SYSCALL_DENIED);
        strcpy((char *)memory.bytes, "/ram/ro");
        lh_test_require(
            test,
            call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_WRITE).status ==
                CNOR_SYSCALL_DENIED);
        cnor_syscall_result_t opened =
            call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ);
        lh_test_require(test, opened.status == CNOR_SYSCALL_OK);
        io(&memory, CNOR_TEST_FILE_BUFFER, sizeof(payload));
        lh_test_require(
            test, call(&table, CNOR_SYS_USER_FILE_WRITE, opened.value, CNOR_TEST_FILE_IO).status ==
                      CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "change"))
    {
        change(test, &vfs, &access, &memory);
    }
    else if (!strcmp(selected, "rename"))
    {
        move_files(test, &vfs, &access, &memory);
    }
    else if (!strcmp(selected, "path"))
    {
        memset(memory.bytes, 'x', CNOR_SYS_USER_FILE_PATH_BYTES);
        lh_test_require(
            test, call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).status ==
                      CNOR_SYSCALL_DENIED);
        lh_test_require(
            test,
            call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_FOREIGN, CNOR_FS_READ).status ==
                CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        call(&table, CNOR_SYS_USER_FILE_OPEN, UINT32_MAX, CNOR_FS_READ).status ==
                            CNOR_SYSCALL_DENIED);
    }
    else
    {
        if (!strcmp(selected, "exhaustion"))
        {
            table.next = UINT32_MAX;
        }
        cnor_syscall_result_t opened =
            call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ_WRITE);
        lh_test_require(test, opened.status == CNOR_SYSCALL_OK && opened.value);
        lh_u32_t token = opened.value;
        if (!strcmp(selected, "stale"))
        {
            lh_test_require(test, call(&other, CNOR_SYS_USER_FILE_CLOSE, token, 0).status ==
                                      CNOR_SYSCALL_DENIED);
            lh_test_require(
                test, call(&other, CNOR_SYS_USER_FILE_READ, token, CNOR_TEST_FILE_IO).status ==
                          CNOR_SYSCALL_DENIED);
            lh_test_require(
                test,
                call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).status ==
                    CNOR_SYSCALL_UNAVAILABLE);
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_CLOSE, token, 0).status ==
                                      CNOR_SYSCALL_OK);
            opened = call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ);
            lh_test_require(test, opened.status == CNOR_SYSCALL_OK && opened.value != token);
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_SIZE, token, 0).status ==
                                      CNOR_SYSCALL_DENIED);
        }
        else if (!strcmp(selected, "cleanup"))
        {
            lh_test_require(test, !cnor_fs_vfs_unmount(&mount));
            lh_test_require(test, cnor_sys_user_file_close_all(&table) &&
                                      cnor_sys_user_file_close_all(&table));
            lh_test_require(test, cnor_fs_vfs_unmount(&mount));
            lh_test_require(
                test,
                call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).status ==
                    CNOR_SYSCALL_DENIED);
            return;
        }
        else if (!strcmp(selected, "cleanup_retry"))
        {
            fail_close = true;
            lh_test_require(test,
                            !cnor_sys_user_file_close_all(&table) && !cnor_fs_vfs_unmount(&mount));
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_SIZE, token, 0).status ==
                                      CNOR_SYSCALL_DENIED);
            fail_close = false;
            lh_test_require(test,
                            cnor_sys_user_file_close_all(&table) && cnor_fs_vfs_unmount(&mount));
            return;
        }
        else if (!strcmp(selected, "exhaustion"))
        {
            lh_test_require(test, token == UINT32_MAX);
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_CLOSE, token, 0).status ==
                                      CNOR_SYSCALL_OK);
            lh_test_require(
                test,
                call(&table, CNOR_SYS_USER_FILE_OPEN, CNOR_TEST_FILE_PATH, CNOR_FS_READ).status ==
                    CNOR_SYSCALL_UNAVAILABLE);
        }
        else if (!strcmp(selected, "bounds"))
        {
            io(&memory, CNOR_TEST_FILE_FOREIGN, 1);
            lh_test_require(
                test, call(&table, CNOR_SYS_USER_FILE_WRITE, token, CNOR_TEST_FILE_IO).status ==
                          CNOR_SYSCALL_DENIED);
            io(&memory, UINT32_MAX, 2);
            lh_test_require(
                test, call(&table, CNOR_SYS_USER_FILE_WRITE, token, CNOR_TEST_FILE_IO).status ==
                          CNOR_SYSCALL_DENIED);
            io(&memory, CNOR_TEST_FILE_BUFFER, sizeof(scratch) + 1);
            lh_test_require(
                test, call(&table, CNOR_SYS_USER_FILE_WRITE, token, CNOR_TEST_FILE_IO).status ==
                          CNOR_SYSCALL_DENIED);
            lh_test_require(
                test,
                call(&table, CNOR_SYS_USER_FILE_WRITE, token, CNOR_TEST_FILE_FOREIGN).status ==
                    CNOR_SYSCALL_DENIED);
            lh_test_require(test, !entries[0].size);
        }
        else if (!strcmp(selected, "roundtrip") || !strcmp(selected, "copy_retry"))
        {
            io(&memory, CNOR_TEST_FILE_BUFFER, sizeof(payload));
            cnor_syscall_result_t result =
                call(&table, CNOR_SYS_USER_FILE_WRITE, token, CNOR_TEST_FILE_IO);
            lh_test_require(test,
                            result.status == CNOR_SYSCALL_OK && result.value == sizeof(payload));
            lh_test_require(test, !memcmp(media, payload, sizeof(payload)));
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_SIZE, token, 0).value ==
                                      sizeof(payload));
            lh_test_require(test, call(&table, CNOR_SYS_USER_FILE_SEEK, token, 0).status ==
                                      CNOR_SYSCALL_OK);
            io(&memory, CNOR_TEST_FILE_RO - 2, sizeof(payload));
            lh_test_require(
                test, call(&table, CNOR_SYS_USER_FILE_READ, token, CNOR_TEST_FILE_IO).status ==
                              CNOR_SYSCALL_DENIED &&
                          !memory.writes);
            io(&memory, CNOR_TEST_FILE_BUFFER, sizeof(payload));
            memset(memory.bytes + CNOR_TEST_FILE_BUFFER - CNOR_TEST_FILE_PATH, 0, sizeof(payload));
            if (!strcmp(selected, "copy_retry"))
            {
                memory.fail_write = true;
                lh_test_require(
                    test, call(&table, CNOR_SYS_USER_FILE_READ, token, CNOR_TEST_FILE_IO).status ==
                              CNOR_SYSCALL_DENIED);
                memory.fail_write = false;
            }
            result = call(&table, CNOR_SYS_USER_FILE_READ, token, CNOR_TEST_FILE_IO);
            lh_test_require(test,
                            result.status == CNOR_SYSCALL_OK && result.value == sizeof(payload));
            lh_test_require(test,
                            !memcmp(memory.bytes + CNOR_TEST_FILE_BUFFER - CNOR_TEST_FILE_PATH,
                                    payload, sizeof(payload)));
            result = call(&table, CNOR_SYS_USER_FILE_READ, token, CNOR_TEST_FILE_IO);
            lh_test_require(test, result.status == CNOR_SYSCALL_OK && !result.value);
        }
        else
        {
            lh_test_require(test, !"a known case");
        }
    }
    lh_test_require(test,
                    cnor_sys_user_file_close_all(&table) && cnor_sys_user_file_close_all(&other));
    lh_test_require(test, cnor_fs_vfs_unmount(&mount));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.user_file", "grant", run_case),
    lh_test_entry_initializer("sys.user_file", "path", run_case),
    lh_test_entry_initializer("sys.user_file", "change", run_case),
    lh_test_entry_initializer("sys.user_file", "rename", run_case),
    lh_test_entry_initializer("sys.user_file", "stale", run_case),
    lh_test_entry_initializer("sys.user_file", "cleanup", run_case),
    lh_test_entry_initializer("sys.user_file", "cleanup_retry", run_case),
    lh_test_entry_initializer("sys.user_file", "exhaustion", run_case),
    lh_test_entry_initializer("sys.user_file", "bounds", run_case),
    lh_test_entry_initializer("sys.user_file", "roundtrip", run_case),
    lh_test_entry_initializer("sys.user_file", "copy_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
