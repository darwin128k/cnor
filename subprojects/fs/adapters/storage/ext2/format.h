/**
 * @file
 * @brief ext2 on-disk constants; offsets are independent of host alignment.
 */
#ifndef CNOR_EXT2_FORMAT_H
#define CNOR_EXT2_FORMAT_H
#include "cnor/types/numeric.h"
/**
 * @brief Byte offset of the superblock inside the filesystem.
 */
#ifndef CNOR_EXT2_SUPER_OFFSET
#    define CNOR_EXT2_SUPER_OFFSET 1024u
#endif
/**
 * @brief Byte size of the superblock.
 */
#ifndef CNOR_EXT2_SUPER_BYTES
#    define CNOR_EXT2_SUPER_BYTES 1024u
#endif
/**
 * @brief Required little-endian superblock signature.
 */
#ifndef CNOR_EXT2_SUPER_MAGIC
#    define CNOR_EXT2_SUPER_MAGIC 0xef53u
#endif
/**
 * @brief Smallest supported block size in bytes.
 */
#ifndef CNOR_EXT2_BLOCK_MIN
#    define CNOR_EXT2_BLOCK_MIN 1024u
#endif
/**
 * @brief Largest supported block size in bytes.
 */
#ifndef CNOR_EXT2_BLOCK_MAX
#    define CNOR_EXT2_BLOCK_MAX 4096u
#endif
/**
 * @brief Smallest supported inode size in bytes.
 */
#ifndef CNOR_EXT2_INODE_MIN
#    define CNOR_EXT2_INODE_MIN 128u
#endif
/**
 * @brief Largest supported inode size in bytes.
 */
#ifndef CNOR_EXT2_INODE_MAX
#    define CNOR_EXT2_INODE_MAX 256u
#endif
/**
 * @brief Byte size of one group descriptor.
 */
#ifndef CNOR_EXT2_GROUP_BYTES
#    define CNOR_EXT2_GROUP_BYTES 32u
#endif
/**
 * @brief Number of direct block pointers in one inode.
 */
#ifndef CNOR_EXT2_DIRECT_BLOCKS
#    define CNOR_EXT2_DIRECT_BLOCKS 12u
#endif
/**
 * @brief Number of block pointers in one inode.
 */
#ifndef CNOR_EXT2_INODE_BLOCKS
#    define CNOR_EXT2_INODE_BLOCKS 15u
#endif
/**
 * @brief Inode count offset.
 */
#ifndef CNOR_EXT2_SUPER_INODES_COUNT
#    define CNOR_EXT2_SUPER_INODES_COUNT 0x00u
#endif
/**
 * @brief Block count offset.
 */
#ifndef CNOR_EXT2_SUPER_BLOCKS_COUNT
#    define CNOR_EXT2_SUPER_BLOCKS_COUNT 0x04u
#endif
/**
 * @brief Reserved block count offset.
 */
#ifndef CNOR_EXT2_SUPER_RESERVED_BLOCKS
#    define CNOR_EXT2_SUPER_RESERVED_BLOCKS 0x08u
#endif
/**
 * @brief Free block count offset.
 */
#ifndef CNOR_EXT2_SUPER_FREE_BLOCKS
#    define CNOR_EXT2_SUPER_FREE_BLOCKS 0x0cu
#endif
/**
 * @brief Free inode count offset.
 */
#ifndef CNOR_EXT2_SUPER_FREE_INODES
#    define CNOR_EXT2_SUPER_FREE_INODES 0x10u
#endif
/**
 * @brief First data block offset.
 */
#ifndef CNOR_EXT2_SUPER_FIRST_DATA_BLOCK
#    define CNOR_EXT2_SUPER_FIRST_DATA_BLOCK 0x14u
#endif
/**
 * @brief Block size logarithm offset.
 */
#ifndef CNOR_EXT2_SUPER_LOG_BLOCK_SIZE
#    define CNOR_EXT2_SUPER_LOG_BLOCK_SIZE 0x18u
#endif
/**
 * @brief Cluster size logarithm offset.
 */
#ifndef CNOR_EXT2_SUPER_LOG_CLUSTER_SIZE
#    define CNOR_EXT2_SUPER_LOG_CLUSTER_SIZE 0x1cu
#endif
/**
 * @brief Blocks per group offset.
 */
#ifndef CNOR_EXT2_SUPER_BLOCKS_PER_GROUP
#    define CNOR_EXT2_SUPER_BLOCKS_PER_GROUP 0x20u
#endif
/**
 * @brief Clusters per group offset.
 */
#ifndef CNOR_EXT2_SUPER_CLUSTERS_PER_GROUP
#    define CNOR_EXT2_SUPER_CLUSTERS_PER_GROUP 0x24u
#endif
/**
 * @brief Inodes per group offset.
 */
#ifndef CNOR_EXT2_SUPER_INODES_PER_GROUP
#    define CNOR_EXT2_SUPER_INODES_PER_GROUP 0x28u
#endif
/**
 * @brief Mount count offset.
 */
#ifndef CNOR_EXT2_SUPER_MOUNT_COUNT
#    define CNOR_EXT2_SUPER_MOUNT_COUNT 0x34u
#endif
/**
 * @brief Maximum mount count offset.
 */
#ifndef CNOR_EXT2_SUPER_MAX_MOUNT_COUNT
#    define CNOR_EXT2_SUPER_MAX_MOUNT_COUNT 0x36u
#endif
/**
 * @brief Superblock signature offset.
 */
#ifndef CNOR_EXT2_SUPER_MAGIC_OFFSET
#    define CNOR_EXT2_SUPER_MAGIC_OFFSET 0x38u
#endif
/**
 * @brief Filesystem state offset.
 */
#ifndef CNOR_EXT2_SUPER_STATE
#    define CNOR_EXT2_SUPER_STATE 0x3au
#endif
/**
 * @brief Error behaviour offset.
 */
#ifndef CNOR_EXT2_SUPER_ERRORS
#    define CNOR_EXT2_SUPER_ERRORS 0x3cu
#endif
/**
 * @brief Minor revision offset.
 */
#ifndef CNOR_EXT2_SUPER_MINOR_REVISION
#    define CNOR_EXT2_SUPER_MINOR_REVISION 0x3eu
#endif
/**
 * @brief Filesystem revision offset.
 */
#ifndef CNOR_EXT2_SUPER_REVISION
#    define CNOR_EXT2_SUPER_REVISION 0x4cu
#endif
/**
 * @brief First usable inode offset.
 */
#ifndef CNOR_EXT2_SUPER_FIRST_INODE
#    define CNOR_EXT2_SUPER_FIRST_INODE 0x54u
#endif
/**
 * @brief Inode size offset.
 */
#ifndef CNOR_EXT2_SUPER_INODE_SIZE
#    define CNOR_EXT2_SUPER_INODE_SIZE 0x58u
#endif
/**
 * @brief Compatible feature mask offset.
 */
#ifndef CNOR_EXT2_SUPER_FEATURE_COMPAT
#    define CNOR_EXT2_SUPER_FEATURE_COMPAT 0x5cu
#endif
/**
 * @brief Incompatible feature mask offset.
 */
#ifndef CNOR_EXT2_SUPER_FEATURE_INCOMPAT
#    define CNOR_EXT2_SUPER_FEATURE_INCOMPAT 0x60u
#endif
/**
 * @brief Read-only compatible feature mask offset.
 */
#ifndef CNOR_EXT2_SUPER_FEATURE_RO_COMPAT
#    define CNOR_EXT2_SUPER_FEATURE_RO_COMPAT 0x64u
#endif
/**
 * @brief Reserved group descriptor block count offset.
 */
#ifndef CNOR_EXT2_SUPER_RESERVED_GDT
#    define CNOR_EXT2_SUPER_RESERVED_GDT 0xfcu
#endif
/**
 * @brief Inode mode offset.
 */
#ifndef CNOR_EXT2_INODE_MODE
#    define CNOR_EXT2_INODE_MODE 0x00u
#endif
/**
 * @brief Inode size offset.
 */
#ifndef CNOR_EXT2_INODE_SIZE
#    define CNOR_EXT2_INODE_SIZE 0x04u
#endif
/**
 * @brief Inode link count offset.
 */
#ifndef CNOR_EXT2_INODE_LINKS
#    define CNOR_EXT2_INODE_LINKS 0x1au
#endif
/**
 * @brief Inode block count offset.
 */
#ifndef CNOR_EXT2_INODE_BLOCK_COUNT
#    define CNOR_EXT2_INODE_BLOCK_COUNT 0x1cu
#endif
/**
 * @brief Inode flags offset.
 */
#ifndef CNOR_EXT2_INODE_FLAGS
#    define CNOR_EXT2_INODE_FLAGS 0x20u
#endif
/**
 * @brief Inode block pointer table offset.
 */
#ifndef CNOR_EXT2_INODE_BLOCK
#    define CNOR_EXT2_INODE_BLOCK 0x28u
#endif
/**
 * @brief Inode high size word offset.
 */
#ifndef CNOR_EXT2_INODE_SIZE_HIGH
#    define CNOR_EXT2_INODE_SIZE_HIGH 0x6cu
#endif
/**
 * @brief File type mask of the inode mode.
 */
#ifndef CNOR_EXT2_MODE_FORMAT
#    define CNOR_EXT2_MODE_FORMAT 0xf000u
#endif
/**
 * @brief Mode of a regular file.
 */
#ifndef CNOR_EXT2_MODE_REGULAR
#    define CNOR_EXT2_MODE_REGULAR 0x8000u
#endif
/**
 * @brief Mode of a directory.
 */
#ifndef CNOR_EXT2_MODE_DIRECTORY
#    define CNOR_EXT2_MODE_DIRECTORY 0x4000u
#endif
/**
 * @brief Mode of a symbolic link.
 */
#ifndef CNOR_EXT2_MODE_SYMLINK
#    define CNOR_EXT2_MODE_SYMLINK 0xa000u
#endif
/**
 * @brief Inode flag of a compressed inode.
 */
#ifndef CNOR_EXT2_INODE_COMPRESSED
#    define CNOR_EXT2_INODE_COMPRESSED 0x0004u
#endif
/**
 * @brief Inode flag of a cluster-compressed inode.
 */
#ifndef CNOR_EXT2_INODE_COMPRESSED_CLUSTERS
#    define CNOR_EXT2_INODE_COMPRESSED_CLUSTERS 0x0100u
#endif
/**
 * @brief Inode flag of a block-compressed inode.
 */
#ifndef CNOR_EXT2_INODE_COMPRESSED_BLOCKS
#    define CNOR_EXT2_INODE_COMPRESSED_BLOCKS 0x0200u
#endif
/**
 * @brief Inode flag of an encrypted inode.
 */
#ifndef CNOR_EXT2_INODE_ENCRYPTED
#    define CNOR_EXT2_INODE_ENCRYPTED 0x0800u
#endif
/**
 * @brief Inode flag of a directory with a hashed index.
 */
#ifndef CNOR_EXT2_INODE_INDEX
#    define CNOR_EXT2_INODE_INDEX 0x1000u
#endif
/**
 * @brief Inode flag of an inode with inline data.
 */
#ifndef CNOR_EXT2_INODE_INLINE_DATA
#    define CNOR_EXT2_INODE_INLINE_DATA 0x10000000u
#endif
/**
 * @brief Inode flags this driver cannot interpret.
 */
#ifndef CNOR_EXT2_INODE_REJECTED
#    define CNOR_EXT2_INODE_REJECTED                                                  \
        (CNOR_EXT2_INODE_COMPRESSED | CNOR_EXT2_INODE_COMPRESSED_CLUSTERS |           \
         CNOR_EXT2_INODE_COMPRESSED_BLOCKS | CNOR_EXT2_INODE_ENCRYPTED |              \
         CNOR_EXT2_INODE_INDEX | CNOR_EXT2_INODE_INLINE_DATA | CNOR_EXT2_INODE_RESERVED)
#endif
/**
 * @brief Inode flag reserved by the format.
 */
#ifndef CNOR_EXT2_INODE_RESERVED
#    define CNOR_EXT2_INODE_RESERVED 0x80000000u
#endif
/**
 * @brief Directory entry inode offset.
 */
#ifndef CNOR_EXT2_DIR_INODE
#    define CNOR_EXT2_DIR_INODE 0x00u
#endif
/**
 * @brief Directory entry record length offset.
 */
#ifndef CNOR_EXT2_DIR_RECORD_LENGTH
#    define CNOR_EXT2_DIR_RECORD_LENGTH 0x04u
#endif
/**
 * @brief Directory entry name length offset.
 */
#ifndef CNOR_EXT2_DIR_NAME_LENGTH
#    define CNOR_EXT2_DIR_NAME_LENGTH 0x06u
#endif
/**
 * @brief Directory entry file type offset.
 */
#ifndef CNOR_EXT2_DIR_FILE_TYPE
#    define CNOR_EXT2_DIR_FILE_TYPE 0x07u
#endif
/**
 * @brief Directory entry name offset.
 */
#ifndef CNOR_EXT2_DIR_NAME
#    define CNOR_EXT2_DIR_NAME 0x08u
#endif
/**
 * @brief Byte size of one directory entry header.
 */
#ifndef CNOR_EXT2_DIR_HEADER_BYTES
#    define CNOR_EXT2_DIR_HEADER_BYTES 8u
#endif
/**
 * @brief Smallest valid directory entry record length.
 */
#ifndef CNOR_EXT2_DIR_RECORD_MIN
#    define CNOR_EXT2_DIR_RECORD_MIN 12u
#endif
/**
 * @brief File type of an unknown object.
 */
#ifndef CNOR_EXT2_TYPE_UNKNOWN
#    define CNOR_EXT2_TYPE_UNKNOWN 0u
#endif
/**
 * @brief File type of a regular file.
 */
#ifndef CNOR_EXT2_TYPE_REGULAR
#    define CNOR_EXT2_TYPE_REGULAR 1u
#endif
/**
 * @brief File type of a directory.
 */
#ifndef CNOR_EXT2_TYPE_DIRECTORY
#    define CNOR_EXT2_TYPE_DIRECTORY 2u
#endif
/**
 * @brief File type of a symbolic link.
 */
#ifndef CNOR_EXT2_TYPE_SYMLINK
#    define CNOR_EXT2_TYPE_SYMLINK 7u
#endif
/**
 * @brief Compatible feature of a filesystem with a journal.
 */
#ifndef CNOR_EXT2_COMPAT_HAS_JOURNAL
#    define CNOR_EXT2_COMPAT_HAS_JOURNAL 0x0004u
#endif
/**
 * @brief Compatible feature of reserved resize blocks.
 */
#ifndef CNOR_EXT2_COMPAT_RESIZE_INODE
#    define CNOR_EXT2_COMPAT_RESIZE_INODE 0x0008u
#endif
/**
 * @brief Compatible feature of hashed directories.
 */
#ifndef CNOR_EXT2_COMPAT_DIR_INDEX
#    define CNOR_EXT2_COMPAT_DIR_INDEX 0x0010u
#endif
/**
 * @brief Compatible feature of extended attributes.
 */
#ifndef CNOR_EXT2_COMPAT_EXT_ATTR
#    define CNOR_EXT2_COMPAT_EXT_ATTR 0x0020u
#endif
/**
 * @brief Compatible features this driver supports.
 */
#ifndef CNOR_EXT2_COMPAT_SUPPORTED
#    define CNOR_EXT2_COMPAT_SUPPORTED                                                 \
        (CNOR_EXT2_COMPAT_RESIZE_INODE | CNOR_EXT2_COMPAT_DIR_INDEX |                  \
         CNOR_EXT2_COMPAT_EXT_ATTR)
#endif
/**
 * @brief Incompatible feature of a filesystem needing recovery.
 */
#ifndef CNOR_EXT2_INCOMPAT_RECOVER
#    define CNOR_EXT2_INCOMPAT_RECOVER 0x0001u
#endif
/**
 * @brief Incompatible feature of typed directory entries.
 */
#ifndef CNOR_EXT2_INCOMPAT_FILETYPE
#    define CNOR_EXT2_INCOMPAT_FILETYPE 0x0002u
#endif
/**
 * @brief Incompatible feature of a metadata block group.
 */
#ifndef CNOR_EXT2_INCOMPAT_META_BG
#    define CNOR_EXT2_INCOMPAT_META_BG 0x0010u
#endif
/**
 * @brief Incompatible feature of hashed directories.
 */
#ifndef CNOR_EXT2_INCOMPAT_DIR_INDEX
#    define CNOR_EXT2_INCOMPAT_DIR_INDEX 0x0020u
#endif
/**
 * @brief Incompatible feature of extent mappings.
 */
#ifndef CNOR_EXT2_INCOMPAT_EXTENTS
#    define CNOR_EXT2_INCOMPAT_EXTENTS 0x0040u
#endif
/**
 * @brief Incompatible feature of 64-bit block numbers.
 */
#ifndef CNOR_EXT2_INCOMPAT_64BIT
#    define CNOR_EXT2_INCOMPAT_64BIT 0x0080u
#endif
/**
 * @brief Incompatible feature of a multi-mount protection.
 */
#ifndef CNOR_EXT2_INCOMPAT_MMP
#    define CNOR_EXT2_INCOMPAT_MMP 0x0100u
#endif
/**
 * @brief Incompatible feature of a flexible block group.
 */
#ifndef CNOR_EXT2_INCOMPAT_FLEX_BG
#    define CNOR_EXT2_INCOMPAT_FLEX_BG 0x0200u
#endif
/**
 * @brief Incompatible feature of inline data.
 */
#ifndef CNOR_EXT2_INCOMPAT_INLINE_DATA
#    define CNOR_EXT2_INCOMPAT_INLINE_DATA 0x8000u
#endif
/**
 * @brief Incompatible features this driver supports.
 */
#ifndef CNOR_EXT2_INCOMPAT_SUPPORTED
#    define CNOR_EXT2_INCOMPAT_SUPPORTED CNOR_EXT2_INCOMPAT_FILETYPE
#endif
/**
 * @brief Read-only feature of sparse superblocks.
 */
#ifndef CNOR_EXT2_RO_COMPAT_SPARSE_SUPER
#    define CNOR_EXT2_RO_COMPAT_SPARSE_SUPER 0x0001u
#endif
/**
 * @brief Read-only feature of large directories.
 */
#ifndef CNOR_EXT2_RO_COMPAT_LARGE_FILE
#    define CNOR_EXT2_RO_COMPAT_LARGE_FILE 0x0002u
#endif
/**
 * @brief Read-only feature of huge files.
 */
#ifndef CNOR_EXT2_RO_COMPAT_HUGE_FILE
#    define CNOR_EXT2_RO_COMPAT_HUGE_FILE 0x0008u
#endif
/**
 * @brief Read-only feature of a directory identifier.
 */
#ifndef CNOR_EXT2_RO_COMPAT_DIR_NID
#    define CNOR_EXT2_RO_COMPAT_DIR_NID 0x0020u
#endif
/**
 * @brief Read-only feature of extra inode fields.
 */
#ifndef CNOR_EXT2_RO_COMPAT_EXTRA_ISIZE
#    define CNOR_EXT2_RO_COMPAT_EXTRA_ISIZE 0x0040u
#endif
/**
 * @brief Read-only feature of metadata checksums.
 */
#ifndef CNOR_EXT2_RO_COMPAT_METADATA_CSUM
#    define CNOR_EXT2_RO_COMPAT_METADATA_CSUM 0x0400u
#endif
/**
 * @brief Read-only features this driver supports.
 */
#ifndef CNOR_EXT2_RO_COMPAT_SUPPORTED
#    define CNOR_EXT2_RO_COMPAT_SUPPORTED                                                 \
        (CNOR_EXT2_RO_COMPAT_SPARSE_SUPER | CNOR_EXT2_RO_COMPAT_LARGE_FILE)
#endif
/**
 * @brief Lowest inode number that may be used.
 */
#ifndef CNOR_EXT2_FIRST_INODE_MIN
#    define CNOR_EXT2_FIRST_INODE_MIN 11u
#endif
/**
 * @brief Inode number of the filesystem root.
 */
#ifndef CNOR_EXT2_ROOT_INODE
#    define CNOR_EXT2_ROOT_INODE 2u
#endif
#endif
