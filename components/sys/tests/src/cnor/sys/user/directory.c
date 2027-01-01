/**
 * @file
 * @brief Hosted tests of listing permitted directories from a process.
 */
#include "cnor/sys/user/directory.h"
#include "cnor/sys/user/directory/abi.h"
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
 * @brief Size of one simulated page in bytes.
 */
#ifndef CNOR_TEST_PAGE
#    define CNOR_TEST_PAGE 4096u
#endif /* CNOR_TEST_PAGE */
/**
 * @brief First writable page of the process; a second one follows.
 */
#ifndef CNOR_TEST_DATA
#    define CNOR_TEST_DATA 0x1000u
#endif /* CNOR_TEST_DATA */
/**
 * @brief Read-only page of the process.
 */
#ifndef CNOR_TEST_RO
#    define CNOR_TEST_RO 0x3000u
#endif /* CNOR_TEST_RO */
/**
 * @brief Mapped user page that belongs to another process.
 */
#ifndef CNOR_TEST_FOREIGN
#    define CNOR_TEST_FOREIGN 0x4000u
#endif /* CNOR_TEST_FOREIGN */

/**
 * @brief Offset of the request record in the first page.
 */
#ifndef CNOR_TEST_REQUEST
#    define CNOR_TEST_REQUEST 0x100u
#endif /* CNOR_TEST_REQUEST */
/**
 * @brief Offset of the output buffer, close to the end of the first page.
 */
#ifndef CNOR_TEST_BUFFER
#    define CNOR_TEST_BUFFER 0xff8u
#endif /* CNOR_TEST_BUFFER */

/**
 * @brief Simulated memory of the process.
 */
static lh_u8_t bytes[CNOR_TEST_PAGE * 3u];

/**
 * @brief Look up immutable test translations, including the foreign page.
 * @param[in] context Unused.
 * @param[in] address Requested page base.
 * @param[out] mapping Resolved mapping.
 * @return true for the configured range.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address > CNOR_TEST_FOREIGN || address % CNOR_TEST_PAGE)
    {
        return false;
    }
    mapping->physical = address + 0x8000u;
    mapping->user = true;
    mapping->writable = address != CNOR_TEST_RO;
    return true;
}

/**
 * @brief Reject unused map operations.
 * @param[in,out] context Unused.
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
 * @param[in,out] context Unused.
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
 * @brief Copy checked bytes out of the simulated memory.
 * @param[in,out] context Unused.
 * @param[in] address Checked user address.
 * @param[out] data Kernel destination.
 * @param[in] size Checked byte count.
 * @return true inside the memory.
 */
static lh_bool_t
read_user(void *context, lh_u32_t address, lh_u8_t *data, lh_usize_t size)
{
    (void)context;
    if (address < CNOR_TEST_DATA || size > sizeof(bytes) - (address - CNOR_TEST_DATA))
    {
        return false;
    }
    memcpy(data, bytes + address - CNOR_TEST_DATA, size);
    return true;
}

/**
 * @brief Copy kernel bytes into the simulated writable memory.
 * @param[in,out] context Unused.
 * @param[in] address Checked user address.
 * @param[in] data Kernel source.
 * @param[in] size Checked byte count.
 * @return true inside the writable pages.
 */
static lh_bool_t
write_user(void *context, lh_u32_t address, const lh_u8_t *data, lh_usize_t size)
{
    (void)context;
    if (address < CNOR_TEST_DATA || address >= CNOR_TEST_RO || size > CNOR_TEST_RO - address)
    {
        return false;
    }
    memcpy(bytes + address - CNOR_TEST_DATA, data, size);
    return true;
}

/**
 * @brief Encode one little-endian word.
 * @param[out] target Four writable bytes.
 * @param[in] value Word.
 */
static void
pack(lh_u8_t *target, lh_u32_t value)
{
    for (lh_usize_t i = 0; i < 4; ++i)
    {
        target[i] = (lh_u8_t)(value >> (i * 8u));
    }
}

/**
 * @brief Decode one little-endian word.
 * @param[in] source Four readable bytes.
 * @return Word.
 */
static lh_u32_t
unpack(const lh_u8_t *source)
{
    return source[0] | (lh_u32_t)source[1] << 8 | (lh_u32_t)source[2] << 16 |
           (lh_u32_t)source[3] << 24;
}

/**
 * @brief Read one directory entry.
 * @param[in,out] table Permissions of the process.
 * @param[in] path Directory path.
 * @param[in] index Position.
 * @param[in] buffer Buffer address.
 * @param[in] capacity Buffer size.
 * @return Scalar result.
 */
static cnor_syscall_result_t
list(cnor_sys_user_directory_t *table, const char *path, lh_u32_t index, lh_u32_t buffer,
     lh_u32_t capacity)
{
    cnor_syscall_request_t request = {CNOR_SYS_USER_DIRECTORY_READ, CNOR_TEST_DATA,
                                      CNOR_TEST_DATA + CNOR_TEST_REQUEST};
    strcpy((char *)bytes, path);
    pack(bytes + CNOR_TEST_REQUEST, index);
    pack(bytes + CNOR_TEST_REQUEST + 4, buffer);
    pack(bytes + CNOR_TEST_REQUEST + 8, capacity);
    return cnor_sys_user_directory_call(table, &request);
}

/**
 * @brief Listing operation behind the dated one.
 */
static cnor_fs_readdir_fn_t original;

/**
 * @brief List an entry as if its provider knew the time.
 * @param[in,out] context Provider state.
 * @param[in] path Relative directory path.
 * @param[in] index Position.
 * @param[out] found Listed entry.
 * @return Result of the provider.
 */
static lh_bool_t
dated(void *context, const char *path, lh_usize_t index, cnor_fs_entry_t *found)
{
    const lh_datetime_t written = {{2026, 3, 4}, {5, 6, 8}};
    bool ok = original(context, path, index, found);
    found->metadata.written = written;
    return ok;
}

/**
 * @brief Run the selected case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_virtual_backend_t backend = {map, unmap, lookup, NULL};
    cnor_virtual_t space;
    lh_test_require(test, cnor_virtual_init(&space, CNOR_TEST_PAGE, &backend));
    cnor_process_page_t owned[] = {
        {0x1000, 0x9000, true}, {0x2000, 0xa000, true}, {0x3000, 0xb000, true}};
    cnor_process_pages_t pages = {0};
    pages.space = &space;
    pages.slots = owned;
    pages.count = sizeof(owned) / sizeof(owned[0]);
    pages.page_bytes = CNOR_TEST_PAGE;
    const cnor_user_memory_access_t access = {&pages, read_user, write_user, NULL};
    static lh_u8_t media[96];
    static cnor_fs_entry_t entry;
    lh_u8_t scratch[16];
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t volume;
    cnor_fs_extent_entry_t files[] = {{"readme", 0, 32, 5, false},
                                      {"bin/shell", 32, 32, 17, false},
                                      {"bin/hello", 64, 32, 32, false}};
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    lh_test_require(test,
                    cnor_fs_extent_init(&volume, &disk.block, files, 3, scratch, sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1) &&
                              cnor_fs_vfs_mount(&vfs, &mount, "ram", &volume.fs));
    const cnor_sys_user_directory_grant_t grants[] = {{"/ram", false}, {"/ram/bin", false}};
    const lh_u32_t buffer = CNOR_TEST_DATA + CNOR_TEST_BUFFER;
    const lh_u8_t *record = bytes + CNOR_TEST_BUFFER;
    cnor_sys_user_directory_t table;
    lh_test_require(test, cnor_sys_user_directory_init(&table, &vfs, grants, 2, &access, &entry));
    if (!strcmp(selected, "list"))
    {
        cnor_syscall_result_t result = list(&table, "/ram", 0, buffer, 64);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 6);
        lh_test_require(test, unpack(record) == CNOR_SYS_USER_DIRECTORY_FILE &&
                                  unpack(record + 4) == 5 && !unpack(record + 8) &&
                                  !strcmp((const char *)record + 20, "readme"));
        static const lh_u8_t unknown[8] = {0};
        lh_test_require(test, !memcmp(record + 12, unknown, sizeof(unknown)));
        result = list(&table, "/ram", 1, buffer, 64);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && result.value == 3);
        lh_test_require(test, unpack(record) == CNOR_SYS_USER_DIRECTORY_DIRECTORY &&
                                  !strcmp((const char *)record + 20, "bin"));
        result = list(&table, "/ram/bin", 1, buffer, 64);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK && unpack(record + 4) == 32 &&
                                  !strcmp((const char *)record + 20, "hello"));
        static const lh_u8_t packed[8] = {0xea, 0x07, 3, 4, 5, 6, 8, 0};
        original = volume.fs.readdir;
        volume.fs.readdir = dated;
        result = list(&table, "/ram", 0, buffer, 64);
        lh_test_require(test, result.status == CNOR_SYSCALL_OK &&
                                  !memcmp(record + 12, packed, sizeof(packed)));
    }
    else if (!strcmp(selected, "end"))
    {
        lh_test_require(test,
                        list(&table, "/ram", 2, buffer, 64).status == CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test,
                        list(&table, "/ram/bin", 2, buffer, 64).status == CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, list(&table, "/ram/bin", UINT32_MAX, buffer, 64).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
    }
    else if (!strcmp(selected, "rights"))
    {
        /* A plain permission does not extend to directories below it. */
        lh_test_require(test,
                        cnor_sys_user_directory_init(&table, &vfs, grants, 1, &access, &entry));
        lh_test_require(test, list(&table, "/ram", 0, buffer, 64).status == CNOR_SYSCALL_OK);
        lh_test_require(test,
                        list(&table, "/ram/bin", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        list(&table, "/ram/none", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, list(&table, "/ra", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, list(&table, "", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, cnor_sys_user_directory_init(&table, &vfs, NULL, 0, &access, &entry));
        lh_test_require(test, list(&table, "/ram", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "below"))
    {
        const cnor_sys_user_directory_grant_t tree[] = {{"/ram", true}};
        const cnor_sys_user_directory_grant_t branch[] = {{"/ram/bin", true}};
        lh_test_require(test, cnor_sys_user_directory_init(&table, &vfs, tree, 1, &access, &entry));
        lh_test_require(test, list(&table, "/ram", 0, buffer, 64).status == CNOR_SYSCALL_OK);
        lh_test_require(test, list(&table, "/ram/bin", 1, buffer, 64).status == CNOR_SYSCALL_OK);
        lh_test_require(test, list(&table, "/ram/none", 0, buffer, 64).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test,
                        list(&table, "/ram/", 0, buffer, 64).status == CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, list(&table, "/ram/../ram", 0, buffer, 64).status ==
                                  CNOR_SYSCALL_UNAVAILABLE);
        lh_test_require(test, list(&table, "/rambo", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, list(&table, "/", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        cnor_sys_user_directory_init(&table, &vfs, branch, 1, &access, &entry));
        lh_test_require(test, list(&table, "/ram/bin", 0, buffer, 64).status == CNOR_SYSCALL_OK);
        lh_test_require(test, list(&table, "/ram", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        list(&table, "/ram/binary", 0, buffer, 64).status == CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "bounds"))
    {
        /* Header, six letters and the terminating zero. */
        lh_test_require(test, list(&table, "/ram", 0, buffer, 27).status == CNOR_SYSCALL_OK);
        memset(bytes + CNOR_TEST_BUFFER, 0x5a, 27);
        lh_test_require(test, list(&table, "/ram", 0, buffer, 26).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, list(&table, "/ram", 0, buffer, 0).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, record[0] == 0x5a && record[26] == 0x5a);
        lh_test_require(test,
                        list(&table, "/ram", 0, CNOR_TEST_RO, 64).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test, list(&table, "/ram", 0, CNOR_TEST_FOREIGN, 64).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        list(&table, "/ram", 0, UINT32_MAX, 64).status == CNOR_SYSCALL_DENIED);
        /* The record ends in a page that the process must not write. */
        lh_test_require(test, list(&table, "/ram", 0, CNOR_TEST_RO - 13u, 64).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, !bytes[CNOR_TEST_RO - 13u - CNOR_TEST_DATA]);
        cnor_syscall_request_t request = {CNOR_SYS_USER_DIRECTORY_READ, CNOR_TEST_DATA,
                                          CNOR_TEST_FOREIGN - 8u};
        lh_test_require(test, cnor_sys_user_directory_call(&table, &request).status ==
                                  CNOR_SYSCALL_DENIED);
        request.first = CNOR_TEST_FOREIGN;
        lh_test_require(test, cnor_sys_user_directory_call(&table, &request).status ==
                                  CNOR_SYSCALL_DENIED);
    }
    else if (!strcmp(selected, "invalid"))
    {
        const cnor_sys_user_directory_grant_t relative[] = {{"ram", false}},
                                              open[] = {{"/ram/../ram", false}},
                                              missing[] = {{NULL, false}};
        cnor_user_memory_access_t blind = {&pages, read_user, NULL, NULL};
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, relative, 1, &access, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, open, 1, &access, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, missing, 1, &access, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, NULL, 1, &access, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, NULL, grants, 2, &access, &entry));
        lh_test_require(test, !cnor_sys_user_directory_init(&table, &vfs, grants, 2, NULL, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, grants, 2, &blind, &entry));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(&table, &vfs, grants, 2, &access, NULL));
        lh_test_require(test,
                        !cnor_sys_user_directory_init(NULL, &vfs, grants, 2, &access, &entry));
        cnor_syscall_request_t request = {CNOR_SYS_USER_DIRECTORY_READ + 1u, 0, 0};
        lh_test_require(test, cnor_sys_user_directory_call(&table, &request).status ==
                                  CNOR_SYSCALL_UNSUPPORTED);
        lh_test_require(test,
                        cnor_sys_user_directory_call(&table, NULL).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        cnor_sys_user_directory_call(NULL, &request).status == CNOR_SYSCALL_DENIED);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.user_directory", "list", run_case),
    lh_test_entry_initializer("sys.user_directory", "end", run_case),
    lh_test_entry_initializer("sys.user_directory", "rights", run_case),
    lh_test_entry_initializer("sys.user_directory", "below", run_case),
    lh_test_entry_initializer("sys.user_directory", "bounds", run_case),
    lh_test_entry_initializer("sys.user_directory", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
