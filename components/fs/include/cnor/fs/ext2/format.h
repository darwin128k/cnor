/**
 * @file
 * @brief ext2 on-disk constants; offsets are independent of host alignment.
 */
#ifndef CNOR_FS_EXT2_FORMAT_H
#define CNOR_FS_EXT2_FORMAT_H

#include "lh/core/numeric/fixed/types.h"
/**
 * @brief Byte offset of the superblock inside the filesystem.
 */
#ifndef CNOR_FS_EXT2_SUPER_OFFSET
#    define CNOR_FS_EXT2_SUPER_OFFSET 1024u
#endif /* CNOR_FS_EXT2_SUPER_OFFSET */
/**
 * @brief Byte size of the superblock.
 */
#ifndef CNOR_FS_EXT2_SUPER_BYTES
#    define CNOR_FS_EXT2_SUPER_BYTES 1024u
#endif /* CNOR_FS_EXT2_SUPER_BYTES */
/**
 * @brief Required little-endian superblock signature.
 */
#ifndef CNOR_FS_EXT2_SUPER_MAGIC
#    define CNOR_FS_EXT2_SUPER_MAGIC 0xef53u
#endif /* CNOR_FS_EXT2_SUPER_MAGIC */
/**
 * @brief Smallest supported block size in bytes.
 */
#ifndef CNOR_FS_EXT2_BLOCK_MIN
#    define CNOR_FS_EXT2_BLOCK_MIN 1024u
#endif /* CNOR_FS_EXT2_BLOCK_MIN */
/**
 * @brief Largest supported block size in bytes.
 */
#ifndef CNOR_FS_EXT2_BLOCK_MAX
#    define CNOR_FS_EXT2_BLOCK_MAX 4096u
#endif /* CNOR_FS_EXT2_BLOCK_MAX */
/**
 * @brief Smallest supported inode size in bytes.
 */
#ifndef CNOR_FS_EXT2_INODE_MIN
#    define CNOR_FS_EXT2_INODE_MIN 128u
#endif /* CNOR_FS_EXT2_INODE_MIN */
/**
 * @brief Largest supported inode size in bytes.
 */
#ifndef CNOR_FS_EXT2_INODE_MAX
#    define CNOR_FS_EXT2_INODE_MAX 256u
#endif /* CNOR_FS_EXT2_INODE_MAX */
/**
 * @brief Byte size of one group descriptor.
 */
#ifndef CNOR_FS_EXT2_GROUP_BYTES
#    define CNOR_FS_EXT2_GROUP_BYTES 32u
#endif /* CNOR_FS_EXT2_GROUP_BYTES */
/**
 * @brief Number of direct block pointers in one inode.
 */
#ifndef CNOR_FS_EXT2_DIRECT_BLOCKS
#    define CNOR_FS_EXT2_DIRECT_BLOCKS 12u
#endif /* CNOR_FS_EXT2_DIRECT_BLOCKS */
/**
 * @brief Number of block pointers in one inode.
 */
#ifndef CNOR_FS_EXT2_INODE_BLOCKS
#    define CNOR_FS_EXT2_INODE_BLOCKS 15u
#endif /* CNOR_FS_EXT2_INODE_BLOCKS */
/**
 * @brief Inode count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_INODES_COUNT
#    define CNOR_FS_EXT2_SUPER_INODES_COUNT 0x00u
#endif /* CNOR_FS_EXT2_SUPER_INODES_COUNT */
/**
 * @brief Block count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_BLOCKS_COUNT
#    define CNOR_FS_EXT2_SUPER_BLOCKS_COUNT 0x04u
#endif /* CNOR_FS_EXT2_SUPER_BLOCKS_COUNT */
/**
 * @brief Reserved block count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_RESERVED_BLOCKS
#    define CNOR_FS_EXT2_SUPER_RESERVED_BLOCKS 0x08u
#endif /* CNOR_FS_EXT2_SUPER_RESERVED_BLOCKS */
/**
 * @brief Free block count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FREE_BLOCKS
#    define CNOR_FS_EXT2_SUPER_FREE_BLOCKS 0x0cu
#endif /* CNOR_FS_EXT2_SUPER_FREE_BLOCKS */
/**
 * @brief Free inode count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FREE_INODES
#    define CNOR_FS_EXT2_SUPER_FREE_INODES 0x10u
#endif /* CNOR_FS_EXT2_SUPER_FREE_INODES */
/**
 * @brief First data block offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK
#    define CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK 0x14u
#endif /* CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK */
/**
 * @brief Block size logarithm offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE
#    define CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE 0x18u
#endif /* CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE */
/**
 * @brief Cluster size logarithm offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE
#    define CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE 0x1cu
#endif /* CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE */
/**
 * @brief Blocks per group offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP
#    define CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP 0x20u
#endif /* CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP */
/**
 * @brief Clusters per group offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_CLUSTERS_PER_GROUP
#    define CNOR_FS_EXT2_SUPER_CLUSTERS_PER_GROUP 0x24u
#endif /* CNOR_FS_EXT2_SUPER_CLUSTERS_PER_GROUP */
/**
 * @brief Inodes per group offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_INODES_PER_GROUP
#    define CNOR_FS_EXT2_SUPER_INODES_PER_GROUP 0x28u
#endif /* CNOR_FS_EXT2_SUPER_INODES_PER_GROUP */
/**
 * @brief Mount count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_MOUNT_COUNT
#    define CNOR_FS_EXT2_SUPER_MOUNT_COUNT 0x34u
#endif /* CNOR_FS_EXT2_SUPER_MOUNT_COUNT */
/**
 * @brief Maximum mount count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_MAX_MOUNT_COUNT
#    define CNOR_FS_EXT2_SUPER_MAX_MOUNT_COUNT 0x36u
#endif /* CNOR_FS_EXT2_SUPER_MAX_MOUNT_COUNT */
/**
 * @brief Superblock signature offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_MAGIC_OFFSET
#    define CNOR_FS_EXT2_SUPER_MAGIC_OFFSET 0x38u
#endif /* CNOR_FS_EXT2_SUPER_MAGIC_OFFSET */
/**
 * @brief Filesystem state offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_STATE
#    define CNOR_FS_EXT2_SUPER_STATE 0x3au
#endif /* CNOR_FS_EXT2_SUPER_STATE */
/**
 * @brief Error behaviour offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_ERRORS
#    define CNOR_FS_EXT2_SUPER_ERRORS 0x3cu
#endif /* CNOR_FS_EXT2_SUPER_ERRORS */
/**
 * @brief Minor revision offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_MINOR_REVISION
#    define CNOR_FS_EXT2_SUPER_MINOR_REVISION 0x3eu
#endif /* CNOR_FS_EXT2_SUPER_MINOR_REVISION */
/**
 * @brief Filesystem revision offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_REVISION
#    define CNOR_FS_EXT2_SUPER_REVISION 0x4cu
#endif /* CNOR_FS_EXT2_SUPER_REVISION */
/**
 * @brief First usable inode offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FIRST_INODE
#    define CNOR_FS_EXT2_SUPER_FIRST_INODE 0x54u
#endif /* CNOR_FS_EXT2_SUPER_FIRST_INODE */
/**
 * @brief Inode size offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_INODE_SIZE
#    define CNOR_FS_EXT2_SUPER_INODE_SIZE 0x58u
#endif /* CNOR_FS_EXT2_SUPER_INODE_SIZE */
/**
 * @brief Compatible feature mask offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FEATURE_COMPAT
#    define CNOR_FS_EXT2_SUPER_FEATURE_COMPAT 0x5cu
#endif /* CNOR_FS_EXT2_SUPER_FEATURE_COMPAT */
/**
 * @brief Incompatible feature mask offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT
#    define CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT 0x60u
#endif /* CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT */
/**
 * @brief Read-only compatible feature mask offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT
#    define CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT 0x64u
#endif /* CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT */
/**
 * @brief Reserved group descriptor block count offset.
 */
#ifndef CNOR_FS_EXT2_SUPER_RESERVED_GDT
#    define CNOR_FS_EXT2_SUPER_RESERVED_GDT 0xfcu
#endif /* CNOR_FS_EXT2_SUPER_RESERVED_GDT */
/**
 * @brief Inode mode offset.
 */
#ifndef CNOR_FS_EXT2_INODE_MODE
#    define CNOR_FS_EXT2_INODE_MODE 0x00u
#endif /* CNOR_FS_EXT2_INODE_MODE */
/**
 * @brief Inode size offset.
 */
#ifndef CNOR_FS_EXT2_INODE_SIZE
#    define CNOR_FS_EXT2_INODE_SIZE 0x04u
#endif /* CNOR_FS_EXT2_INODE_SIZE */
/**
 * @brief Offset of the last change of the contents, in seconds since 1970 as a signed word.
 */
#ifndef CNOR_FS_EXT2_INODE_WRITTEN
#    define CNOR_FS_EXT2_INODE_WRITTEN 0x10u
#endif /* CNOR_FS_EXT2_INODE_WRITTEN */
/**
 * @brief Inode link count offset.
 */
#ifndef CNOR_FS_EXT2_INODE_LINKS
#    define CNOR_FS_EXT2_INODE_LINKS 0x1au
#endif /* CNOR_FS_EXT2_INODE_LINKS */
/**
 * @brief Inode block count offset.
 */
#ifndef CNOR_FS_EXT2_INODE_BLOCK_COUNT
#    define CNOR_FS_EXT2_INODE_BLOCK_COUNT 0x1cu
#endif /* CNOR_FS_EXT2_INODE_BLOCK_COUNT */
/**
 * @brief Inode flags offset.
 */
#ifndef CNOR_FS_EXT2_INODE_FLAGS
#    define CNOR_FS_EXT2_INODE_FLAGS 0x20u
#endif /* CNOR_FS_EXT2_INODE_FLAGS */
/**
 * @brief Inode block pointer table offset.
 */
#ifndef CNOR_FS_EXT2_INODE_BLOCK
#    define CNOR_FS_EXT2_INODE_BLOCK 0x28u
#endif /* CNOR_FS_EXT2_INODE_BLOCK */
/**
 * @brief Inode high size word offset.
 */
#ifndef CNOR_FS_EXT2_INODE_SIZE_HIGH
#    define CNOR_FS_EXT2_INODE_SIZE_HIGH 0x6cu
#endif /* CNOR_FS_EXT2_INODE_SIZE_HIGH */
/**
 * @brief File type mask of the inode mode.
 */
#ifndef CNOR_FS_EXT2_MODE_FORMAT
#    define CNOR_FS_EXT2_MODE_FORMAT 0xf000u
#endif /* CNOR_FS_EXT2_MODE_FORMAT */
/**
 * @brief Mode of a regular file.
 */
#ifndef CNOR_FS_EXT2_MODE_REGULAR
#    define CNOR_FS_EXT2_MODE_REGULAR 0x8000u
#endif /* CNOR_FS_EXT2_MODE_REGULAR */
/**
 * @brief Mode of a directory.
 */
#ifndef CNOR_FS_EXT2_MODE_DIRECTORY
#    define CNOR_FS_EXT2_MODE_DIRECTORY 0x4000u
#endif /* CNOR_FS_EXT2_MODE_DIRECTORY */
/**
 * @brief Mode of a symbolic link.
 */
#ifndef CNOR_FS_EXT2_MODE_SYMLINK
#    define CNOR_FS_EXT2_MODE_SYMLINK 0xa000u
#endif /* CNOR_FS_EXT2_MODE_SYMLINK */
/**
 * @brief Inode flag of a compressed inode.
 */
#ifndef CNOR_FS_EXT2_INODE_COMPRESSED
#    define CNOR_FS_EXT2_INODE_COMPRESSED 0x0004u
#endif /* CNOR_FS_EXT2_INODE_COMPRESSED */
/**
 * @brief Inode flag of a cluster-compressed inode.
 */
#ifndef CNOR_FS_EXT2_INODE_COMPRESSED_CLUSTERS
#    define CNOR_FS_EXT2_INODE_COMPRESSED_CLUSTERS 0x0100u
#endif /* CNOR_FS_EXT2_INODE_COMPRESSED_CLUSTERS */
/**
 * @brief Inode flag of a block-compressed inode.
 */
#ifndef CNOR_FS_EXT2_INODE_COMPRESSED_BLOCKS
#    define CNOR_FS_EXT2_INODE_COMPRESSED_BLOCKS 0x0200u
#endif /* CNOR_FS_EXT2_INODE_COMPRESSED_BLOCKS */
/**
 * @brief Inode flag of an encrypted inode.
 */
#ifndef CNOR_FS_EXT2_INODE_ENCRYPTED
#    define CNOR_FS_EXT2_INODE_ENCRYPTED 0x0800u
#endif /* CNOR_FS_EXT2_INODE_ENCRYPTED */
/**
 * @brief Inode flag of a directory with a hashed index.
 */
#ifndef CNOR_FS_EXT2_INODE_INDEX
#    define CNOR_FS_EXT2_INODE_INDEX 0x1000u
#endif /* CNOR_FS_EXT2_INODE_INDEX */
/**
 * @brief Inode flag of an inode with inline data.
 */
#ifndef CNOR_FS_EXT2_INODE_INLINE_DATA
#    define CNOR_FS_EXT2_INODE_INLINE_DATA 0x10000000u
#endif /* CNOR_FS_EXT2_INODE_INLINE_DATA */
/**
 * @brief Inode flags this driver cannot interpret.
 */
#ifndef CNOR_FS_EXT2_INODE_REJECTED
#    define CNOR_FS_EXT2_INODE_REJECTED                                                            \
        (CNOR_FS_EXT2_INODE_COMPRESSED | CNOR_FS_EXT2_INODE_COMPRESSED_CLUSTERS |                  \
         CNOR_FS_EXT2_INODE_COMPRESSED_BLOCKS | CNOR_FS_EXT2_INODE_ENCRYPTED |                     \
         CNOR_FS_EXT2_INODE_INDEX | CNOR_FS_EXT2_INODE_INLINE_DATA | CNOR_FS_EXT2_INODE_RESERVED)

#endif /* CNOR_FS_EXT2_INODE_REJECTED */
/**
 * @brief Inode flag reserved by the format.
 */
#ifndef CNOR_FS_EXT2_INODE_RESERVED
#    define CNOR_FS_EXT2_INODE_RESERVED 0x80000000u
#endif /* CNOR_FS_EXT2_INODE_RESERVED */
/**
 * @brief Directory entry inode offset.
 */
#ifndef CNOR_FS_EXT2_DIR_INODE
#    define CNOR_FS_EXT2_DIR_INODE 0x00u
#endif /* CNOR_FS_EXT2_DIR_INODE */
/**
 * @brief Directory entry record length offset.
 */
#ifndef CNOR_FS_EXT2_DIR_RECORD_LENGTH
#    define CNOR_FS_EXT2_DIR_RECORD_LENGTH 0x04u
#endif /* CNOR_FS_EXT2_DIR_RECORD_LENGTH */
/**
 * @brief Directory entry name length offset.
 */
#ifndef CNOR_FS_EXT2_DIR_NAME_LENGTH
#    define CNOR_FS_EXT2_DIR_NAME_LENGTH 0x06u
#endif /* CNOR_FS_EXT2_DIR_NAME_LENGTH */
/**
 * @brief Directory entry file type offset.
 */
#ifndef CNOR_FS_EXT2_DIR_FILE_TYPE
#    define CNOR_FS_EXT2_DIR_FILE_TYPE 0x07u
#endif /* CNOR_FS_EXT2_DIR_FILE_TYPE */
/**
 * @brief Directory entry name offset.
 */
#ifndef CNOR_FS_EXT2_DIR_NAME
#    define CNOR_FS_EXT2_DIR_NAME 0x08u
#endif /* CNOR_FS_EXT2_DIR_NAME */
/**
 * @brief Byte size of one directory entry header.
 */
#ifndef CNOR_FS_EXT2_DIR_HEADER_BYTES
#    define CNOR_FS_EXT2_DIR_HEADER_BYTES 8u
#endif /* CNOR_FS_EXT2_DIR_HEADER_BYTES */
/**
 * @brief Smallest valid directory entry record length.
 */
#ifndef CNOR_FS_EXT2_DIR_RECORD_MIN
#    define CNOR_FS_EXT2_DIR_RECORD_MIN 12u
#endif /* CNOR_FS_EXT2_DIR_RECORD_MIN */
/**
 * @brief File type of an unknown object.
 */
#ifndef CNOR_FS_EXT2_TYPE_UNKNOWN
#    define CNOR_FS_EXT2_TYPE_UNKNOWN 0u
#endif /* CNOR_FS_EXT2_TYPE_UNKNOWN */
/**
 * @brief File type of a regular file.
 */
#ifndef CNOR_FS_EXT2_TYPE_REGULAR
#    define CNOR_FS_EXT2_TYPE_REGULAR 1u
#endif /* CNOR_FS_EXT2_TYPE_REGULAR */
/**
 * @brief File type of a directory.
 */
#ifndef CNOR_FS_EXT2_TYPE_DIRECTORY
#    define CNOR_FS_EXT2_TYPE_DIRECTORY 2u
#endif /* CNOR_FS_EXT2_TYPE_DIRECTORY */
/**
 * @brief File type of a symbolic link.
 */
#ifndef CNOR_FS_EXT2_TYPE_SYMLINK
#    define CNOR_FS_EXT2_TYPE_SYMLINK 7u
#endif /* CNOR_FS_EXT2_TYPE_SYMLINK */
/**
 * @brief Compatible feature of a filesystem with a journal.
 */
#ifndef CNOR_FS_EXT2_COMPAT_HAS_JOURNAL
#    define CNOR_FS_EXT2_COMPAT_HAS_JOURNAL 0x0004u
#endif /* CNOR_FS_EXT2_COMPAT_HAS_JOURNAL */
/**
 * @brief Compatible feature of reserved resize blocks.
 */
#ifndef CNOR_FS_EXT2_COMPAT_RESIZE_INODE
#    define CNOR_FS_EXT2_COMPAT_RESIZE_INODE 0x0008u
#endif /* CNOR_FS_EXT2_COMPAT_RESIZE_INODE */
/**
 * @brief Compatible feature of hashed directories.
 */
#ifndef CNOR_FS_EXT2_COMPAT_DIR_INDEX
#    define CNOR_FS_EXT2_COMPAT_DIR_INDEX 0x0010u
#endif /* CNOR_FS_EXT2_COMPAT_DIR_INDEX */
/**
 * @brief Compatible feature of extended attributes.
 */
#ifndef CNOR_FS_EXT2_COMPAT_EXT_ATTR
#    define CNOR_FS_EXT2_COMPAT_EXT_ATTR 0x0020u
#endif /* CNOR_FS_EXT2_COMPAT_EXT_ATTR */
/**
 * @brief Compatible features this driver supports.
 */
#ifndef CNOR_FS_EXT2_COMPAT_SUPPORTED
#    define CNOR_FS_EXT2_COMPAT_SUPPORTED                                                          \
        (CNOR_FS_EXT2_COMPAT_RESIZE_INODE | CNOR_FS_EXT2_COMPAT_DIR_INDEX |                        \
         CNOR_FS_EXT2_COMPAT_EXT_ATTR)

#endif /* CNOR_FS_EXT2_COMPAT_SUPPORTED */
/**
 * @brief Incompatible feature of a filesystem needing recovery.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_RECOVER
#    define CNOR_FS_EXT2_INCOMPAT_RECOVER 0x0001u
#endif /* CNOR_FS_EXT2_INCOMPAT_RECOVER */
/**
 * @brief Incompatible feature of typed directory entries.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_FILETYPE
#    define CNOR_FS_EXT2_INCOMPAT_FILETYPE 0x0002u
#endif /* CNOR_FS_EXT2_INCOMPAT_FILETYPE */
/**
 * @brief Incompatible feature of a metadata block group.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_META_BG
#    define CNOR_FS_EXT2_INCOMPAT_META_BG 0x0010u
#endif /* CNOR_FS_EXT2_INCOMPAT_META_BG */
/**
 * @brief Incompatible feature of hashed directories.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_DIR_INDEX
#    define CNOR_FS_EXT2_INCOMPAT_DIR_INDEX 0x0020u
#endif /* CNOR_FS_EXT2_INCOMPAT_DIR_INDEX */
/**
 * @brief Incompatible feature of extent mappings.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_EXTENTS
#    define CNOR_FS_EXT2_INCOMPAT_EXTENTS 0x0040u
#endif /* CNOR_FS_EXT2_INCOMPAT_EXTENTS */
/**
 * @brief Incompatible feature of 64-bit block numbers.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_64BIT
#    define CNOR_FS_EXT2_INCOMPAT_64BIT 0x0080u
#endif /* CNOR_FS_EXT2_INCOMPAT_64BIT */
/**
 * @brief Incompatible feature of a multi-mount protection.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_MMP
#    define CNOR_FS_EXT2_INCOMPAT_MMP 0x0100u
#endif /* CNOR_FS_EXT2_INCOMPAT_MMP */
/**
 * @brief Incompatible feature of a flexible block group.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_FLEX_BG
#    define CNOR_FS_EXT2_INCOMPAT_FLEX_BG 0x0200u
#endif /* CNOR_FS_EXT2_INCOMPAT_FLEX_BG */
/**
 * @brief Incompatible feature of inline data.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_INLINE_DATA
#    define CNOR_FS_EXT2_INCOMPAT_INLINE_DATA 0x8000u
#endif /* CNOR_FS_EXT2_INCOMPAT_INLINE_DATA */
/**
 * @brief Incompatible features this driver supports.
 */
#ifndef CNOR_FS_EXT2_INCOMPAT_SUPPORTED
#    define CNOR_FS_EXT2_INCOMPAT_SUPPORTED CNOR_FS_EXT2_INCOMPAT_FILETYPE
#endif /* CNOR_FS_EXT2_INCOMPAT_SUPPORTED */
/**
 * @brief Read-only feature of sparse superblocks.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_SPARSE_SUPER
#    define CNOR_FS_EXT2_RO_COMPAT_SPARSE_SUPER 0x0001u
#endif /* CNOR_FS_EXT2_RO_COMPAT_SPARSE_SUPER */
/**
 * @brief Read-only feature of large directories.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_LARGE_FILE
#    define CNOR_FS_EXT2_RO_COMPAT_LARGE_FILE 0x0002u
#endif /* CNOR_FS_EXT2_RO_COMPAT_LARGE_FILE */
/**
 * @brief Read-only feature of huge files.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_HUGE_FILE
#    define CNOR_FS_EXT2_RO_COMPAT_HUGE_FILE 0x0008u
#endif /* CNOR_FS_EXT2_RO_COMPAT_HUGE_FILE */
/**
 * @brief Read-only feature of a directory identifier.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_DIR_NID
#    define CNOR_FS_EXT2_RO_COMPAT_DIR_NID 0x0020u
#endif /* CNOR_FS_EXT2_RO_COMPAT_DIR_NID */
/**
 * @brief Read-only feature of extra inode fields.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_EXTRA_ISIZE
#    define CNOR_FS_EXT2_RO_COMPAT_EXTRA_ISIZE 0x0040u
#endif /* CNOR_FS_EXT2_RO_COMPAT_EXTRA_ISIZE */
/**
 * @brief Read-only feature of metadata checksums.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_METADATA_CSUM
#    define CNOR_FS_EXT2_RO_COMPAT_METADATA_CSUM 0x0400u
#endif /* CNOR_FS_EXT2_RO_COMPAT_METADATA_CSUM */
/**
 * @brief Read-only features this driver supports.
 */
#ifndef CNOR_FS_EXT2_RO_COMPAT_SUPPORTED
#    define CNOR_FS_EXT2_RO_COMPAT_SUPPORTED                                                       \
        (CNOR_FS_EXT2_RO_COMPAT_SPARSE_SUPER | CNOR_FS_EXT2_RO_COMPAT_LARGE_FILE)

#endif /* CNOR_FS_EXT2_RO_COMPAT_SUPPORTED */
/**
 * @brief Lowest inode number that may be used.
 */
#ifndef CNOR_FS_EXT2_FIRST_INODE_MIN
#    define CNOR_FS_EXT2_FIRST_INODE_MIN 11u
#endif /* CNOR_FS_EXT2_FIRST_INODE_MIN */
/**
 * @brief Inode number of the filesystem root.
 */
#ifndef CNOR_FS_EXT2_ROOT_INODE
#    define CNOR_FS_EXT2_ROOT_INODE 2u
#endif /* CNOR_FS_EXT2_ROOT_INODE */

#endif /* CNOR_FS_EXT2_FORMAT_H */
