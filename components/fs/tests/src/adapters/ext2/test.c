/**
 * @file
 * @brief Hosted ext2 superblock, listing, block mapping and rejection tests.
 */
#include "cnor/fs/ext2.h"
#include "cnor/fs/ext2/directory.h"
#include "cnor/fs/ext2/format.h"
#include "cnor/fs/ext2/group.h"
#include "cnor/fs/ext2/inode.h"
#include "cnor/fs/ext2/reader.h"
#include "cnor/fs/ext2/superblock.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Block size of the deterministic test filesystem.
 */
#ifndef TEST_BLOCK
#    define TEST_BLOCK 1024u
#endif /* TEST_BLOCK */
/**
 * @brief Number of blocks of the deterministic test filesystem.
 */
#ifndef TEST_BLOCKS
#    define TEST_BLOCKS 512u
#endif /* TEST_BLOCKS */
/**
 * @brief Inode size of the deterministic test filesystem.
 */
#ifndef TEST_INODE
#    define TEST_INODE 128u
#endif /* TEST_INODE */
/**
 * @brief Number of inodes of the deterministic test filesystem.
 */
#ifndef TEST_INODES
#    define TEST_INODES 16u
#endif /* TEST_INODES */
/**
 * @brief First block of the inode table.
 */
#ifndef TEST_INODE_TABLE
#    define TEST_INODE_TABLE 5u
#endif /* TEST_INODE_TABLE */
/**
 * @brief First block of the root directory.
 */
#ifndef TEST_ROOT_BLOCK
#    define TEST_ROOT_BLOCK 7u
#endif /* TEST_ROOT_BLOCK */
/**
 * @brief First block of the single indirect pointer block of the indirect file.
 */
#ifndef TEST_INDIRECT_TABLE
#    define TEST_INDIRECT_TABLE 49u
#endif /* TEST_INDIRECT_TABLE */
/**
 * @brief First block of the double indirect pointer block of the large file.
 */
#ifndef TEST_DOUBLE_TABLE
#    define TEST_DOUBLE_TABLE 33u
#endif /* TEST_DOUBLE_TABLE */
/**
 * @brief First block of the second level pointer block of the large file.
 */
#ifndef TEST_DOUBLE_LEVEL
#    define TEST_DOUBLE_LEVEL 34u
#endif /* TEST_DOUBLE_LEVEL */
/**
 * @brief First block reached through the double indirect mapping.
 */
#ifndef TEST_DOUBLE_DATA
#    define TEST_DOUBLE_DATA 306u
#endif /* TEST_DOUBLE_DATA */
/**
 * @brief Number of pointers in one indirect block.
 */
#define TEST_POINTERS (TEST_BLOCK / 4u)
/**
 * @brief Backing media of the deterministic test filesystem.
 */
static lh_u8_t media[TEST_BLOCKS * TEST_BLOCK];

/**
 * @brief Write a fixture little-endian word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put16(lh_u8_t *data, lh_u16_t value)
{
    data[0] = (lh_u8_t)value;
    data[1] = (lh_u8_t)(value >> 8u);
}

/**
 * @brief Write a fixture little-endian double word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    put16(data, (lh_u16_t)value);
    put16(data + 2, (lh_u16_t)(value >> 16u));
}

/**
 * @brief Locate one block of the fixture media.
 * @param[in] index Block number.
 * @return Pointer to the block.
 */
static lh_u8_t *
block(unsigned index)
{
    return media + (lh_usize_t)index * TEST_BLOCK;
}

/**
 * @brief Write the superblock of the fixture filesystem.
 */
static void
write_superblock(void)
{
    lh_u8_t *super = media + CNOR_FS_EXT2_SUPER_OFFSET;
    memset(super, 0, CNOR_FS_EXT2_SUPER_BYTES);
    put32(super + CNOR_FS_EXT2_SUPER_INODES_COUNT, TEST_INODES);
    put32(super + CNOR_FS_EXT2_SUPER_BLOCKS_COUNT, TEST_BLOCKS);
    put32(super + CNOR_FS_EXT2_SUPER_RESERVED_BLOCKS, 0);
    put32(super + CNOR_FS_EXT2_SUPER_FREE_BLOCKS, 0);
    put32(super + CNOR_FS_EXT2_SUPER_FREE_INODES, 0);
    put32(super + CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK, 1);
    put32(super + CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE, 0);
    put32(super + CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE, 0);
    put32(super + CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP, TEST_BLOCKS);
    put32(super + CNOR_FS_EXT2_SUPER_CLUSTERS_PER_GROUP, TEST_BLOCKS);
    put32(super + CNOR_FS_EXT2_SUPER_INODES_PER_GROUP, TEST_INODES);
    put16(super + CNOR_FS_EXT2_SUPER_MOUNT_COUNT, 0);
    put16(super + CNOR_FS_EXT2_SUPER_MAX_MOUNT_COUNT, 0);
    put16(super + CNOR_FS_EXT2_SUPER_MAGIC_OFFSET, CNOR_FS_EXT2_SUPER_MAGIC);
    put16(super + CNOR_FS_EXT2_SUPER_STATE, 1);
    put16(super + CNOR_FS_EXT2_SUPER_ERRORS, 1);
    put16(super + CNOR_FS_EXT2_SUPER_MINOR_REVISION, 0);
    put32(super + CNOR_FS_EXT2_SUPER_REVISION, 1);
    put32(super + CNOR_FS_EXT2_SUPER_FIRST_INODE, 11);
    put16(super + CNOR_FS_EXT2_SUPER_INODE_SIZE, TEST_INODE);
    put32(super + CNOR_FS_EXT2_SUPER_FEATURE_COMPAT, 0x38u);
    put32(super + CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT, 0x02u);
    put32(super + CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT, 0x03u);
}

/**
 * @brief Write the group descriptor of the fixture filesystem.
 */
static void
write_group(void)
{
    lh_u8_t *group = block(2);
    memset(group, 0, TEST_BLOCK);
    put32(group, 3);
    put32(group + 4, 4);
    put32(group + 8, TEST_INODE_TABLE);
}

/**
 * @brief Write one inode of the fixture filesystem.
 * @param[in] number Inode number.
 * @param[in] mode File mode and type.
 * @param[in] size Length of the object in bytes.
 * @param[in] flags Inode flags.
 * @param[in] blocks Block pointers of the object.
 * @param[in] count Number of block pointers.
 */
static void
write_inode(unsigned number, lh_u16_t mode, lh_u32_t size, lh_u32_t flags, const lh_u32_t *blocks,
            unsigned count)
{
    lh_u8_t *inode =
        block(TEST_INODE_TABLE + (number - 1u) / 8u) + ((number - 1u) % 8u) * TEST_INODE;
    memset(inode, 0, TEST_INODE);
    put16(inode + CNOR_FS_EXT2_INODE_MODE, mode);
    put32(inode + CNOR_FS_EXT2_INODE_SIZE, size);
    put16(inode + CNOR_FS_EXT2_INODE_LINKS, 1);
    put32(inode + CNOR_FS_EXT2_INODE_BLOCK_COUNT, 1);
    put32(inode + CNOR_FS_EXT2_INODE_FLAGS, flags);
    for (unsigned i = 0; i < count && i < CNOR_FS_EXT2_INODE_BLOCKS; ++i)
    {
        put32(inode + CNOR_FS_EXT2_INODE_BLOCK + i * 4u, blocks[i]);
    }
}

/**
 * @brief Set the time of the last change of one fixture inode.
 * @param[in] number Inode number.
 * @param[in] seconds Stored word, seconds since 1970.
 */
static void
write_time(unsigned number, lh_u32_t seconds)
{
    put32(block(TEST_INODE_TABLE + (number - 1u) / 8u) + ((number - 1u) % 8u) * TEST_INODE +
              CNOR_FS_EXT2_INODE_WRITTEN,
          seconds);
}

/**
 * @brief Read a decimal number.
 * @param[in] text Digits.
 * @param[in] count Number of digits.
 * @return Value.
 */
static unsigned
number(const char *text, lh_usize_t count)
{
    unsigned value = 0;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        value = value * 10u + (unsigned)(text[i] - '0');
    }
    return value;
}

/**
 * @brief Compare a reported time with its expected text.
 * @param[in] metadata Reported metadata.
 * @param[in] expected Time as YYYY-MM-DD HH:MM:SS, all zero for an unknown time.
 * @return true if they agree.
 */
static bool
dated(const cnor_fs_metadata_t *metadata, const char *expected)
{
    const lh_datetime_t *time = &metadata->written;
    return number(expected, 4) == time->date.year && number(expected + 5, 2) == time->date.month &&
           number(expected + 8, 2) == time->date.day &&
           number(expected + 11, 2) == time->time.hour &&
           number(expected + 14, 2) == time->time.minute &&
           number(expected + 17, 2) == time->time.second;
}

/**
 * @brief Write one directory entry of the fixture filesystem.
 * @param[out] directory Directory block storage.
 * @param[in] position Byte offset of the entry.
 * @param[in] inode Inode number of the entry.
 * @param[in] name Name bytes.
 * @param[in] length Length of the name.
 * @param[in] type File type of the entry.
 */
static void
write_entry(lh_u8_t *directory, unsigned position, lh_u32_t inode, const char *name,
            unsigned length, unsigned type)
{
    lh_u8_t *entry = directory + position;
    unsigned record = 8u + ((length + 3u) & ~3u);
    put32(entry, inode);
    put16(entry + CNOR_FS_EXT2_DIR_RECORD_LENGTH, (lh_u16_t)record);
    entry[CNOR_FS_EXT2_DIR_NAME_LENGTH] = (lh_u8_t)length;
    entry[CNOR_FS_EXT2_DIR_FILE_TYPE] = (lh_u8_t)type;
    memcpy(entry + CNOR_FS_EXT2_DIR_NAME, name, length);
}

/**
 * @brief Fill one data block of the fixture with its own identifier.
 * @param[in] index Block number.
 */
static void
fill_block(unsigned index)
{
    memset(block(index), (int)(index & 0xffu), TEST_BLOCK);
}

/**
 * @brief Build the deterministic ext2 fixture.
 */
static void
fixture(void)
{
    memset(media, 0, sizeof(media));
    write_superblock();
    write_group();
    lh_u8_t *root = block(TEST_ROOT_BLOCK);
    memset(root, 0, TEST_BLOCK);
    write_entry(root, 0, 2, ".", 1, CNOR_FS_EXT2_TYPE_DIRECTORY);
    write_entry(root, 12, 2, "..", 2, CNOR_FS_EXT2_TYPE_DIRECTORY);
    write_entry(root, 24, 11, "hello.txt", 9, CNOR_FS_EXT2_TYPE_REGULAR);
    write_entry(root, 44, 12, "sub", 3, CNOR_FS_EXT2_TYPE_DIRECTORY);
    write_entry(root, 56, 14, "big.txt", 7, CNOR_FS_EXT2_TYPE_REGULAR);
    write_entry(root, 72, 15, "indirect.txt", 12, CNOR_FS_EXT2_TYPE_REGULAR);
    write_entry(root, 92, 16, "dindirect.txt", 13, CNOR_FS_EXT2_TYPE_REGULAR);
    lh_u8_t *sub = block(9);
    memset(sub, 0, TEST_BLOCK);
    write_entry(sub, 0, 12, ".", 1, CNOR_FS_EXT2_TYPE_DIRECTORY);
    write_entry(sub, 12, 2, "..", 2, CNOR_FS_EXT2_TYPE_DIRECTORY);
    write_entry(sub, 24, 13, "inner.txt", 9, CNOR_FS_EXT2_TYPE_REGULAR);
    memcpy(block(8), "hello ext2 file\n", 15);
    memcpy(block(10), "inner", 5);
    lh_u32_t big[5] = {11, 12, 0, 14, 15};
    for (unsigned i = 0; i < 5; ++i)
    {
        if (big[i])
        {
            fill_block(big[i]);
        }
    }
    lh_u32_t indirect[13];
    for (unsigned i = 0; i < 12; ++i)
    {
        indirect[i] = 21u + i;
        fill_block(indirect[i]);
    }
    indirect[12] = 16;
    for (unsigned i = 0; i < 4; ++i)
    {
        fill_block(17u + i);
    }
    for (unsigned i = 0; i < 4u; ++i)
    {
        put32(block(16) + i * 4u, 17u + i);
    }
    lh_u32_t large[14];
    for (unsigned i = 0; i < 12; ++i)
    {
        large[i] = 37u + i;
        fill_block(large[i]);
    }
    large[12] = TEST_INDIRECT_TABLE;
    large[13] = TEST_DOUBLE_TABLE;
    for (unsigned i = 0; i < TEST_POINTERS; ++i)
    {
        fill_block(50u + i);
        put32(block(TEST_INDIRECT_TABLE) + i * 4u, 50u + i);
    }
    fill_block(TEST_DOUBLE_DATA);
    fill_block(TEST_DOUBLE_DATA + 1);
    put32(block(TEST_DOUBLE_TABLE), TEST_DOUBLE_LEVEL);
    put32(block(TEST_DOUBLE_LEVEL), TEST_DOUBLE_DATA);
    put32(block(TEST_DOUBLE_LEVEL) + 4, TEST_DOUBLE_DATA + 1);
    lh_u32_t root_blocks[1] = {TEST_ROOT_BLOCK};
    lh_u32_t hello_blocks[1] = {8};
    lh_u32_t sub_blocks[1] = {9};
    lh_u32_t inner_blocks[1] = {10};
    write_inode(2, CNOR_FS_EXT2_MODE_DIRECTORY | 0755, TEST_BLOCK, 0, root_blocks, 1);
    write_inode(11, CNOR_FS_EXT2_MODE_REGULAR | 0644, 15, 0, hello_blocks, 1);
    write_inode(12, CNOR_FS_EXT2_MODE_DIRECTORY | 0755, TEST_BLOCK, 0, sub_blocks, 1);
    write_inode(13, CNOR_FS_EXT2_MODE_REGULAR | 0644, 5, 0, inner_blocks, 1);
    write_inode(14, CNOR_FS_EXT2_MODE_REGULAR | 0644, 4u * TEST_BLOCK, 0, big, 5);
    write_inode(15, CNOR_FS_EXT2_MODE_REGULAR | 0644, 16u * TEST_BLOCK, 0, indirect, 13);
    write_inode(16, CNOR_FS_EXT2_MODE_REGULAR | 0644, 270u * TEST_BLOCK, 0, large, 14);
}

/**
 * @brief Physical block of the indirect file for one logical block.
 * @param[in] logical Zero-based logical block index.
 * @return Physical block of the fixture.
 */
static lh_u32_t
indirect_block(unsigned logical)
{
    return logical < 12u ? 21u + logical : 17u + (logical - 12u);
}

/**
 * @brief Physical block of the large file for one logical block.
 * @param[in] logical Zero-based logical block index.
 * @return Physical block of the fixture.
 */
static lh_u32_t
large_block(unsigned logical)
{
    if (logical < 12u)
    {
        return 37u + logical;
    }
    if (logical < 12u + TEST_POINTERS)
    {
        return 50u + (logical - 12u);
    }
    return TEST_DOUBLE_DATA + (logical - 12u - TEST_POINTERS);
}

/**
 * @brief Physical block of the file with a hole for one logical block.
 * @param[in] logical Zero-based logical block index.
 * @return Physical block of the fixture, zero for the hole.
 */
static lh_u32_t
big_block(unsigned logical)
{
    static const lh_u32_t blocks[4] = {11, 12, 0, 14};
    return logical < 4u ? blocks[logical] : 0;
}

/**
 * @brief Number of block reads the simulated medium still accepts.
 */
static lh_u64_t read_budget;

/**
 * @brief Block reader that fails once its budget is exhausted.
 * @param[in,out] context Backing RAM disk of the fixture.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable buffer of the requested range.
 * @return true only while the budget lasts and the medium transfers.
 */
static lh_bool_t
budget_read(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    cnor_fs_ramdisk_t *disk = context;
    if (!read_budget)
    {
        return false;
    }
    --read_budget;
    return disk->block.read(disk->block.context, first, count, data);
}

/**
 * @brief Run the selected ext2 test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    fixture();
    cnor_fs_ramdisk_t disk;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), TEST_BLOCK, false));
    cnor_fs_ext2_t volume;
    cnor_fs_ext2_slot_t slots[4];
    lh_u8_t scratch[TEST_BLOCK], data[8192];
    lh_u64_t length = sizeof(media);
    if (!strcmp(selected, "geometry"))
    {
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length - 1u, slots, 4,
                                                 scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 0, scratch,
                                                 sizeof(scratch)));
        lh_test_require(test, cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                sizeof(scratch)));
        lh_test_require(test, volume.super.block_bytes == TEST_BLOCK && volume.super.groups == 1 &&
                                  volume.super.inode_bytes == TEST_INODE &&
                                  volume.super.inodes_count == TEST_INODES);
        return;
    }
    if (!strcmp(selected, "rejects"))
    {
        lh_test_require(test, cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                sizeof(scratch)));
        lh_u8_t *super = media + CNOR_FS_EXT2_SUPER_OFFSET;
        lh_u32_t compat = 0x38u;
        lh_u32_t incompat = 0x02u;
        lh_u32_t ro_compat = 0x03u;
        lh_u32_t blocks = TEST_BLOCKS;
        lh_u32_t log_block = 0;
        lh_u32_t log_cluster = 0;
        lh_u16_t inode_size = TEST_INODE;
        lh_u32_t revision = 1;
        lh_u16_t magic = CNOR_FS_EXT2_SUPER_MAGIC;
        for (unsigned step = 0; step < 11u; ++step)
        {
            switch (step)
            {
            case 0:
                magic = 0;
                break;
            case 1:
                magic = CNOR_FS_EXT2_SUPER_MAGIC;
                compat = 0x38u | CNOR_FS_EXT2_COMPAT_HAS_JOURNAL;
                break;
            case 2:
                compat = 0x38u;
                incompat = 0x02u | CNOR_FS_EXT2_INCOMPAT_EXTENTS;
                break;
            case 3:
                incompat = 0x02u;
                ro_compat = 0x03u | CNOR_FS_EXT2_RO_COMPAT_METADATA_CSUM;
                break;
            case 4:
                ro_compat = 0x03u;
                log_block = 3;
                break;
            case 5:
                log_block = 0;
                log_cluster = 1;
                break;
            case 6:
                log_cluster = 0;
                inode_size = 512;
                break;
            case 7:
                inode_size = TEST_INODE;
                revision = 2;
                break;
            case 8:
                revision = 1;
                blocks = TEST_BLOCKS + 1u;
                break;
            case 9:
                blocks = TEST_BLOCKS;
                put32(super + CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP, 1000);
                break;
            default:
                put32(super + CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP, TEST_BLOCKS);
                put32(super + CNOR_FS_EXT2_SUPER_FIRST_INODE, 3);
                break;
            }
            put16(super + CNOR_FS_EXT2_SUPER_MAGIC_OFFSET, magic);
            put32(super + CNOR_FS_EXT2_SUPER_FEATURE_COMPAT, compat);
            put32(super + CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT, incompat);
            put32(super + CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT, ro_compat);
            put32(super + CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE, log_block);
            put32(super + CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE, log_cluster);
            put16(super + CNOR_FS_EXT2_SUPER_INODE_SIZE, inode_size);
            put32(super + CNOR_FS_EXT2_SUPER_REVISION, revision);
            put32(super + CNOR_FS_EXT2_SUPER_BLOCKS_COUNT, blocks);
            lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4,
                                                     scratch, sizeof(scratch)));
        }
        return;
    }
    if (!strcmp(selected, "args"))
    {
        lh_test_require(test, !cnor_fs_ext2_init(NULL, &disk.block, 0, length, slots, 4, scratch,
                                                 sizeof(scratch)));
        lh_test_require(
            test, !cnor_fs_ext2_init(&volume, NULL, 0, length, slots, 4, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, NULL, 4, scratch,
                                                 sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 0, scratch,
                                                 sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, NULL,
                                                 sizeof(scratch)));
        lh_test_require(test,
                        !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch, 1));
        lh_test_require(test,
                        !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots,
                                           (lh_usize_t)UINT32_MAX + 1u, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots,
                                                 SIZE_MAX / sizeof(*slots) + 1u, scratch,
                                                 sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, UINT64_MAX, 1, slots, 4,
                                                 scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, length, 1, slots, 4, scratch,
                                                 sizeof(scratch)));
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, length - 1u, 2, slots, 4,
                                                 scratch, sizeof(scratch)));
        lh_test_require(
            test, !cnor_fs_ext2_init(&volume, &disk.block, 0,
                                     CNOR_FS_EXT2_SUPER_OFFSET + CNOR_FS_EXT2_SUPER_BYTES - 1u,
                                     slots, 4, scratch, sizeof(scratch)));
        lh_test_require(test, cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                sizeof(scratch)));
        return;
    }
    if (!strcmp(selected, "overflow"))
    {
        lh_u8_t *super = media + CNOR_FS_EXT2_SUPER_OFFSET;
        put32(super + CNOR_FS_EXT2_SUPER_INODES_COUNT, TEST_INODES + 1u);
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                 sizeof(scratch)));
        put32(super + CNOR_FS_EXT2_SUPER_INODES_COUNT, TEST_INODES);
        put32(super + CNOR_FS_EXT2_SUPER_INODES_PER_GROUP, 0xffffffffu);
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                 sizeof(scratch)));
        put32(super + CNOR_FS_EXT2_SUPER_INODES_PER_GROUP, TEST_INODES);
        put32(block(2) + 8, TEST_BLOCKS - 1u);
        lh_test_require(test, !cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                 sizeof(scratch)));
        put32(block(2) + 8, TEST_INODE_TABLE);
        lh_test_require(test, cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                                sizeof(scratch)));
        cnor_fs_ext2_group_t descriptor;
        lh_test_require(test, !cnor_fs_ext2_group_read(&volume.reader, &volume.super, 0xffffffffu,
                                                       &descriptor));
        lh_test_require(test, !cnor_fs_ext2_group_read(&volume.reader, &volume.super,
                                                       volume.super.groups, &descriptor));
        return;
    }
    if (!strcmp(selected, "failure"))
    {
        cnor_fs_block_t failing = disk.block;
        failing.read = budget_read;
        failing.context = &disk;
        cnor_fs_ext2_t other;
        cnor_fs_ext2_slot_t other_slots[2];
        lh_u8_t other_scratch[TEST_BLOCK];
        read_budget = 0;
        lh_test_require(test, !cnor_fs_ext2_init(&other, &failing, 0, length, other_slots, 2,
                                                 other_scratch, sizeof(other_scratch)));
        read_budget = 1;
        lh_test_require(test, !cnor_fs_ext2_init(&other, &failing, 0, length, other_slots, 2,
                                                 other_scratch, sizeof(other_scratch)));
        read_budget = UINT64_MAX;
        lh_test_require(test, cnor_fs_ext2_init(&other, &failing, 0, length, other_slots, 2,
                                                other_scratch, sizeof(other_scratch)));
        cnor_fs_vfs_t other_vfs;
        cnor_fs_vfs_mount_t other_mount = {0}, *other_mounts[1];
        cnor_fs_vfs_file_t other_file = {0};
        lh_test_require(test, cnor_fs_vfs_init(&other_vfs, other_mounts, 1));
        lh_test_require(test, cnor_fs_vfs_mount(&other_vfs, &other_mount, "ext2", &other.fs));
        cnor_fs_metadata_t other_metadata;
        cnor_fs_entry_t other_entry;
        lh_usize_t other_actual = 0;
        lh_u64_t other_bytes = 0;
        read_budget = 0;
        lh_test_require(test, !cnor_fs_vfs_stat(&other_vfs, "/ext2/hello.txt", &other_metadata));
        lh_test_require(test, !cnor_fs_vfs_readdir(&other_vfs, "/ext2", 0, &other_entry));
        lh_test_require(
            test, !cnor_fs_vfs_open(&other_vfs, "/ext2/hello.txt", CNOR_FS_READ, &other_file));
        read_budget = UINT64_MAX;
        lh_test_require(test,
                        cnor_fs_vfs_open(&other_vfs, "/ext2/hello.txt", CNOR_FS_READ, &other_file));
        read_budget = 0;
        lh_test_require(test, !cnor_fs_vfs_read(&other_file, data, sizeof(data), &other_actual) &&
                                  !other_actual);
        lh_test_require(test, cnor_fs_vfs_size(&other_file, &other_bytes) && other_bytes == 15);
        lh_test_require(test, cnor_fs_vfs_close(&other_file));
        read_budget = UINT64_MAX;
        lh_test_require(test, cnor_fs_vfs_readdir(&other_vfs, "/ext2", 0, &other_entry) &&
                                  !strcmp(other_entry.name, "hello.txt"));
        lh_test_require(test, cnor_fs_vfs_unmount(&other_mount));
        return;
    }
    lh_test_require(test, cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch,
                                            sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "ext2", &volume.fs));
    cnor_fs_metadata_t metadata;
    cnor_fs_entry_t entry;
    lh_usize_t actual = 0;
    lh_u64_t bytes = 0;
    if (!strcmp(selected, "listing"))
    {
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/hello.txt", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 15);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/sub", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY);
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/ext2/missing.txt", &metadata));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry) &&
                                  !strcmp(entry.name, "hello.txt") && entry.length == 9 &&
                                  entry.metadata.kind == CNOR_FS_KIND_FILE &&
                                  entry.metadata.size == 15);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 1, &entry) &&
                                  !strcmp(entry.name, "sub") &&
                                  entry.metadata.kind == CNOR_FS_KIND_DIRECTORY);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 2, &entry) &&
                                  !strcmp(entry.name, "big.txt") &&
                                  entry.metadata.size == 4u * TEST_BLOCK);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 3, &entry) &&
                                  !strcmp(entry.name, "indirect.txt"));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 4, &entry) &&
                                  !strcmp(entry.name, "dindirect.txt"));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 5, &entry));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2/sub", 0, &entry) &&
                                  !strcmp(entry.name, "inner.txt") && entry.metadata.size == 5);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2/sub", 1, &entry));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2/hello.txt", 0, &entry));
    }
    else if (!strcmp(selected, "read"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 15);
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 15);
        lh_test_require(test, !memcmp(data, "hello ext2 file\n", 15));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 0);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 6));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 9);
        lh_test_require(test, !memcmp(data, "ext2 file\n", 9));
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/sub/inner.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 5);
        lh_test_require(test, !memcmp(data, "inner", 5));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "indirect"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/indirect.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 16u * TEST_BLOCK);
        for (unsigned offset = 0; offset < 16u * TEST_BLOCK; offset += sizeof(data))
        {
            lh_usize_t chunk = sizeof(data);
            if (offset + chunk > 16u * TEST_BLOCK)
            {
                chunk = 16u * TEST_BLOCK - offset;
            }
            lh_test_require(test, cnor_fs_vfs_read(&file, data, chunk, &actual) && actual == chunk);
            for (lh_usize_t i = 0; i < chunk; ++i)
            {
                unsigned logical = (unsigned)((offset + i) / TEST_BLOCK);
                lh_test_require(test, data[i] == (lh_u8_t)(indirect_block(logical) & 0xffu));
            }
        }
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "dindirect"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/dindirect.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 270u * TEST_BLOCK);
        for (unsigned index = 0; index < 270u; ++index)
        {
            lh_test_require(test, cnor_fs_vfs_seek(&file, (lh_u64_t)index * TEST_BLOCK));
            lh_test_require(test, cnor_fs_vfs_read(&file, data, TEST_BLOCK, &actual) &&
                                      actual == TEST_BLOCK);
            for (unsigned i = 0; i < actual; ++i)
            {
                lh_test_require(test, data[i] == (lh_u8_t)(large_block(index) & 0xffu));
            }
        }
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "hole"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/big.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 4u * TEST_BLOCK);
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) &&
                                  actual == 4u * TEST_BLOCK);
        for (unsigned i = 0; i < actual; ++i)
        {
            unsigned logical = (unsigned)(i / TEST_BLOCK);
            lh_u32_t physical = big_block(logical);
            lh_test_require(test, data[i] == (lh_u8_t)(physical & 0xffu));
        }
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "flags"))
    {
        lh_u32_t blocks[1] = {8};
        write_inode(11, CNOR_FS_EXT2_MODE_REGULAR | 0644, 15, CNOR_FS_EXT2_INODE_INDEX, blocks, 1);
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        write_inode(11, CNOR_FS_EXT2_MODE_REGULAR | 0644, 15, CNOR_FS_EXT2_INODE_COMPRESSED, blocks,
                    1);
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        write_inode(11, CNOR_FS_EXT2_MODE_SYMLINK | 0777, 15, 0, blocks, 1);
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
    }
    else if (!strcmp(selected, "missing"))
    {
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/missing.txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/sub", CNOR_FS_READ, &file));
        lh_test_require(test,
                        !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt/other", CNOR_FS_READ, &file));
        lh_test_require(test,
                        !cnor_fs_vfs_open(&vfs, "/ext2/sub/missing.txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/HELLO.TXT", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/sub/inner.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "mechanisms"))
    {
        const cnor_fs_ext2_reader_t *reader = &volume.reader;
        const cnor_fs_ext2_super_t *super = &volume.super;
        cnor_fs_ext2_super_t parsed;
        lh_test_require(test, !cnor_fs_ext2_super_parse(NULL, &parsed));
        lh_test_require(test, !cnor_fs_ext2_super_parse(media + CNOR_FS_EXT2_SUPER_OFFSET, NULL));
        lh_test_require(test, cnor_fs_ext2_super_parse(media + CNOR_FS_EXT2_SUPER_OFFSET, &parsed));
        cnor_fs_ext2_inode_t inode;
        lh_test_require(test, !cnor_fs_ext2_inode_read(NULL, super, 2, &inode));
        lh_test_require(test, !cnor_fs_ext2_inode_read(reader, NULL, 2, &inode));
        lh_test_require(test, !cnor_fs_ext2_inode_read(reader, super, 0, &inode));
        lh_test_require(test, !cnor_fs_ext2_inode_read(reader, super, TEST_INODES + 1u, &inode));
        lh_test_require(test, !cnor_fs_ext2_inode_read(reader, super, 2, NULL));
        lh_test_require(test, cnor_fs_ext2_inode_read(reader, super, 16, &inode));
        lh_u32_t physical = 0;
        lh_test_require(test, !cnor_fs_ext2_inode_map(NULL, super, &inode, 0, &physical));
        lh_test_require(test, !cnor_fs_ext2_inode_map(reader, NULL, &inode, 0, &physical));
        lh_test_require(test, !cnor_fs_ext2_inode_map(reader, super, NULL, 0, &physical));
        lh_test_require(test, !cnor_fs_ext2_inode_map(reader, super, &inode, 0, NULL));
        lh_test_require(test, !cnor_fs_ext2_inode_map(
                                  reader, super, &inode,
                                  12u + TEST_POINTERS + TEST_POINTERS * TEST_POINTERS, &physical));
        lh_test_require(
            test, cnor_fs_ext2_inode_map(reader, super, &inode, 12u + TEST_POINTERS, &physical) &&
                      physical == TEST_DOUBLE_DATA);
        lh_bool_t directory = lh_bool_true;
        lh_test_require(test, !cnor_fs_ext2_inode_kind(NULL, &directory));
        lh_test_require(test, !cnor_fs_ext2_inode_kind(&inode, NULL));
        lh_test_require(test, cnor_fs_ext2_inode_kind(&inode, &directory) && !directory);
        cnor_fs_ext2_group_t descriptor;
        lh_test_require(test, !cnor_fs_ext2_group_read(NULL, super, 0, &descriptor));
        lh_test_require(test, !cnor_fs_ext2_group_read(reader, NULL, 0, &descriptor));
        lh_test_require(test, !cnor_fs_ext2_group_read(reader, super, 0, NULL));
        lh_test_require(test, !cnor_fs_ext2_group_read(reader, super, super->groups, &descriptor));
        cnor_fs_ext2_dirent_t found;
        lh_u64_t offset = 0;
        lh_test_require(test, !cnor_fs_ext2_directory_next(NULL, super, &inode, &offset, &found));
        lh_test_require(test, !cnor_fs_ext2_directory_read(reader, super, &inode, 0, NULL));
        lh_test_require(test, !cnor_fs_ext2_directory_find(reader, super, &inode, NULL, 1, &found));
        lh_test_require(
            test, !cnor_fs_ext2_directory_find(reader, super, &inode, "hello.txt", 0, &found));
        lh_u8_t byte = 0;
        lh_test_require(test, !cnor_fs_ext2_read(NULL, 0, &byte, 1));
        lh_test_require(test, !cnor_fs_ext2_read(reader, 0, NULL, 1));
        lh_test_require(test, !cnor_fs_ext2_read(reader, length, &byte, 1));
        lh_test_require(test, !cnor_fs_ext2_read(reader, UINT64_MAX, &byte, 1));
        lh_test_require(test, cnor_fs_ext2_read(reader, 0, NULL, 0));
        lh_test_require(test, cnor_fs_ext2_read(reader, length - 1u, &byte, 1));
    }
    else if (!strcmp(selected, "slots"))
    {
        cnor_fs_vfs_file_t files[4] = {0}, extra = {0};
        for (unsigned i = 0; i < 4u; ++i)
        {
            lh_test_require(test,
                            cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &files[i]));
        }
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &extra));
        lh_test_require(test, !extra.mount);
        lh_test_require(test, cnor_fs_vfs_close(&files[1]));
        lh_test_require(test, !cnor_fs_vfs_close(&files[1]));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &extra));
        lh_test_require(test, cnor_fs_vfs_close(&extra));
        for (unsigned i = 0; i < 4u; ++i)
        {
            if (i != 1u)
            {
                lh_test_require(test, cnor_fs_vfs_close(&files[i]));
            }
        }
        lh_test_require(test, !volume.fs.close(volume.fs.context, 0));
        lh_test_require(test, !volume.fs.close(volume.fs.context, 5));
        lh_test_require(test, !volume.fs.close(volume.fs.context, 1));
        lh_test_require(test, !volume.fs.size(volume.fs.context, 0, &bytes));
        lh_test_require(test,
                        !volume.fs.read(volume.fs.context, 0, 0, data, sizeof(data), &actual));
        lh_test_require(test, !cnor_fs_ext2_open_slot(&volume, 0));
        lh_test_require(test, !cnor_fs_ext2_open_slot(&volume, 5));
        lh_test_require(test, !cnor_fs_ext2_open_slot(NULL, 1));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_WRITE, &file));
        lh_test_require(test,
                        !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ_WRITE, &file));
    }
    else if (!strcmp(selected, "corrupt"))
    {
        lh_u8_t *root = block(TEST_ROOT_BLOCK);
        lh_u8_t saved[TEST_BLOCK];
        memcpy(saved, root, TEST_BLOCK);
        put32(root + 24, 0);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry) &&
                                  !strcmp(entry.name, "sub"));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 4, &entry));
        memcpy(root, saved, TEST_BLOCK);
        put16(root + 24 + CNOR_FS_EXT2_DIR_RECORD_LENGTH, 0);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        put16(root + 24 + CNOR_FS_EXT2_DIR_RECORD_LENGTH, 21);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        root[24 + CNOR_FS_EXT2_DIR_NAME_LENGTH] = 0;
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        root[24 + CNOR_FS_EXT2_DIR_NAME_LENGTH] = 24;
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        put16(root + 24 + CNOR_FS_EXT2_DIR_RECORD_LENGTH, TEST_BLOCK);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        root[24 + CNOR_FS_EXT2_DIR_NAME] = 0xffu;
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        put32(root + 24, TEST_INODES + 1u);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        memcpy(root, saved, TEST_BLOCK);
        lh_u32_t none[1] = {0};
        write_inode(2, CNOR_FS_EXT2_MODE_DIRECTORY | 0755, TEST_BLOCK, 0, none, 1);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry));
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/ext2/hello.txt", &metadata));
        lh_u32_t root_blocks[1] = {TEST_ROOT_BLOCK};
        write_inode(2, CNOR_FS_EXT2_MODE_DIRECTORY | 0755, TEST_BLOCK, 0, root_blocks, 1);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry) &&
                                  !strcmp(entry.name, "hello.txt"));
        lh_u32_t outside[1] = {TEST_BLOCKS};
        write_inode(11, CNOR_FS_EXT2_MODE_REGULAR | 0644, 15, 0, outside, 1);
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        lh_u32_t hello_blocks[1] = {8};
        write_inode(11, CNOR_FS_EXT2_MODE_REGULAR | 0644, 15, 0, hello_blocks, 1);
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ext2/hello.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "dates"))
    {
        /* Nothing is dated yet. */
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/hello.txt", &metadata));
        lh_test_require(test, dated(&metadata, "0000-00-00 00:00:00"));
        write_time(2, 1772600768u);
        write_time(11, 1709164799u);
        write_time(12, 1709164800u);
        write_time(13, INT32_MAX);
        write_time(14, (lh_u32_t)INT32_MAX + 1u);
        write_time(15, UINT32_MAX);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2", &metadata));
        lh_test_require(test, metadata.kind == CNOR_FS_KIND_DIRECTORY && !metadata.size);
        lh_test_require(test, dated(&metadata, "2026-03-04 05:06:08"));
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/hello.txt", &metadata));
        lh_test_require(test, metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 15u);
        lh_test_require(test, dated(&metadata, "2024-02-28 23:59:59"));
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/sub", &metadata));
        lh_test_require(test, metadata.kind == CNOR_FS_KIND_DIRECTORY && !metadata.size);
        lh_test_require(test, dated(&metadata, "2024-02-29 00:00:00"));
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/sub/inner.txt", &metadata));
        lh_test_require(test, dated(&metadata, "2038-01-19 03:14:07"));
        /* The upper half of the signed word lies before 1970. */
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/big.txt", &metadata));
        lh_test_require(test, dated(&metadata, "1901-12-13 20:45:52"));
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ext2/indirect.txt", &metadata));
        lh_test_require(test, dated(&metadata, "1969-12-31 23:59:59"));
        /* A listing reports the same times. */
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 0, &entry) &&
                                  !strcmp(entry.name, "hello.txt"));
        lh_test_require(test, entry.metadata.size == 15u &&
                                  dated(&entry.metadata, "2024-02-28 23:59:59"));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 1, &entry) &&
                                  !strcmp(entry.name, "sub"));
        lh_test_require(test,
                        !entry.metadata.size && dated(&entry.metadata, "2024-02-29 00:00:00"));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ext2", 4, &entry));
        lh_test_require(test, dated(&entry.metadata, "0000-00-00 00:00:00"));
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, cnor_fs_vfs_unmount(&mount));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.ext2", "geometry", run_case),
    lh_test_entry_initializer("fs.ext2", "rejects", run_case),
    lh_test_entry_initializer("fs.ext2", "args", run_case),
    lh_test_entry_initializer("fs.ext2", "overflow", run_case),
    lh_test_entry_initializer("fs.ext2", "failure", run_case),
    lh_test_entry_initializer("fs.ext2", "listing", run_case),
    lh_test_entry_initializer("fs.ext2", "read", run_case),
    lh_test_entry_initializer("fs.ext2", "indirect", run_case),
    lh_test_entry_initializer("fs.ext2", "dindirect", run_case),
    lh_test_entry_initializer("fs.ext2", "hole", run_case),
    lh_test_entry_initializer("fs.ext2", "flags", run_case),
    lh_test_entry_initializer("fs.ext2", "missing", run_case),
    lh_test_entry_initializer("fs.ext2", "mechanisms", run_case),
    lh_test_entry_initializer("fs.ext2", "slots", run_case),
    lh_test_entry_initializer("fs.ext2", "corrupt", run_case),
    lh_test_entry_initializer("fs.ext2", "dates", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
