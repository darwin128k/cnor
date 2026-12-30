/**
 * @file
 * @brief ARM926 short-descriptor coarse-table layout.
 */
#ifndef CNOR_ARM_PAGING_LAYOUT_H
#define CNOR_ARM_PAGING_LAYOUT_H

/**
 * @brief Small-page size in bytes.
 */
#ifndef CNOR_ARM_PAGE_SIZE
#    define CNOR_ARM_PAGE_SIZE 4096u
#endif
/**
 * @brief First-level directory entries.
 */
#ifndef CNOR_ARM_DIRECTORY_ENTRIES
#    define CNOR_ARM_DIRECTORY_ENTRIES 4096u
#endif
/**
 * @brief First-level directory size and required alignment in bytes.
 */
#ifndef CNOR_ARM_DIRECTORY_BYTES
#    define CNOR_ARM_DIRECTORY_BYTES 16384u
#endif
/**
 * @brief Entries per coarse second-level table.
 */
#ifndef CNOR_ARM_TABLE_ENTRIES
#    define CNOR_ARM_TABLE_ENTRIES 256u
#endif
/**
 * @brief Second-level table size and alignment in bytes.
 */
#ifndef CNOR_ARM_TABLE_BYTES
#    define CNOR_ARM_TABLE_BYTES 1024u
#endif
/**
 * @brief Shift selecting a first-level index from a virtual address.
 */
#ifndef CNOR_ARM_DIRECTORY_SHIFT
#    define CNOR_ARM_DIRECTORY_SHIFT 20u
#endif
/**
 * @brief Shift selecting a small-page index from a virtual address.
 */
#ifndef CNOR_ARM_TABLE_SHIFT
#    define CNOR_ARM_TABLE_SHIFT 12u
#endif
/**
 * @brief Descriptor type bits.
 */
#ifndef CNOR_ARM_DESCRIPTOR_MASK
#    define CNOR_ARM_DESCRIPTOR_MASK 3u
#endif
/**
 * @brief First-level coarse table descriptor in domain zero.
 */
#ifndef CNOR_ARM_COARSE_DESCRIPTOR
#    define CNOR_ARM_COARSE_DESCRIPTOR 1u
#endif
/**
 * @brief Required bit four in every valid ARM926 first-level descriptor.
 */
#ifndef CNOR_ARM_COARSE_REQUIRED
#    define CNOR_ARM_COARSE_REQUIRED (1u << 4)
#endif
/**
 * @brief Physical coarse-table base mask.
 */
#ifndef CNOR_ARM_COARSE_MASK
#    define CNOR_ARM_COARSE_MASK 0xFFFFFC00u
#endif
/**
 * @brief Second-level small-page type, uncached and unbuffered.
 */
#ifndef CNOR_ARM_SMALL_DESCRIPTOR
#    define CNOR_ARM_SMALL_DESCRIPTOR 2u
#endif
/**
 * @brief Physical small-page frame mask.
 */
#ifndef CNOR_ARM_FRAME_MASK
#    define CNOR_ARM_FRAME_MASK 0xFFFFF000u
#endif
/**
 * @brief AP=01 in all four 1 KiB subpages: privileged read/write, no user access.
 * AP=00 with S=1/R=0 instead allows privileged read-only access.
 */
#ifndef CNOR_ARM_PAGE_WRITABLE
#    define CNOR_ARM_PAGE_WRITABLE 0x550u
#endif
/**
 * @brief AP high bit in every subpage: user readable; AP low bit enables user writes.
 */
#ifndef CNOR_ARM_PAGE_USER
#    define CNOR_ARM_PAGE_USER 0xAA0u
#endif
#endif
