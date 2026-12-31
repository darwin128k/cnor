/**
 * @file
 * @brief Two-level non-PAE x86 paging layout.
 */
#ifndef CNOR_X86_PAGING_LAYOUT_H
#define CNOR_X86_PAGING_LAYOUT_H

/**
 * @brief Number of bytes in a legacy page.
 */
#ifndef CNOR_X86_PAGE_SIZE
#    define CNOR_X86_PAGE_SIZE 4096u

#endif /* CNOR_X86_PAGE_SIZE */

/**
 * @brief Entries per page directory or page table.
 */
#ifndef CNOR_X86_PAGE_ENTRIES
#    define CNOR_X86_PAGE_ENTRIES 1024u

#endif /* CNOR_X86_PAGE_ENTRIES */

/**
 * @brief Shift selecting a directory index from a virtual address.
 */
#ifndef CNOR_X86_DIRECTORY_SHIFT
#    define CNOR_X86_DIRECTORY_SHIFT 22u

#endif /* CNOR_X86_DIRECTORY_SHIFT */

/**
 * @brief Shift selecting a table index from a virtual address.
 */
#ifndef CNOR_X86_TABLE_SHIFT
#    define CNOR_X86_TABLE_SHIFT 12u

#endif /* CNOR_X86_TABLE_SHIFT */

/**
 * @brief Mask selecting the physical frame from a legacy paging entry.
 */
#ifndef CNOR_X86_FRAME_MASK
#    define CNOR_X86_FRAME_MASK 0xFFFFF000u

#endif /* CNOR_X86_FRAME_MASK */

/**
 * @brief Present entry bit.
 */
#ifndef CNOR_X86_PAGE_PRESENT
#    define CNOR_X86_PAGE_PRESENT 1u

#endif /* CNOR_X86_PAGE_PRESENT */

/**
 * @brief Writable entry bit.
 */
#ifndef CNOR_X86_PAGE_WRITABLE
#    define CNOR_X86_PAGE_WRITABLE (1u << 1)

#endif /* CNOR_X86_PAGE_WRITABLE */

/**
 * @brief Page user-access permission bit (also enabled in parent directory).
 */
#ifndef CNOR_X86_PAGE_USER
#    define CNOR_X86_PAGE_USER (1u << 2)

#endif /* CNOR_X86_PAGE_USER */

#endif /* CNOR_X86_PAGING_LAYOUT_H */
