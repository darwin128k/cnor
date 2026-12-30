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
#endif

/**
 * @brief Entries per page directory or page table.
 */
#ifndef CNOR_X86_PAGE_ENTRIES
#    define CNOR_X86_PAGE_ENTRIES 1024u
#endif

/**
 * @brief Shift selecting a directory index from a virtual address.
 */
#ifndef CNOR_X86_DIRECTORY_SHIFT
#    define CNOR_X86_DIRECTORY_SHIFT 22u
#endif

/**
 * @brief Shift selecting a table index from a virtual address.
 */
#ifndef CNOR_X86_TABLE_SHIFT
#    define CNOR_X86_TABLE_SHIFT 12u
#endif

/**
 * @brief Mask selecting the physical frame from a legacy paging entry.
 */
#ifndef CNOR_X86_FRAME_MASK
#    define CNOR_X86_FRAME_MASK 0xFFFFF000u
#endif

/**
 * @brief Present entry bit.
 */
#ifndef CNOR_X86_PAGE_PRESENT
#    define CNOR_X86_PAGE_PRESENT 1u
#endif

/**
 * @brief Writable entry bit.
 */
#ifndef CNOR_X86_PAGE_WRITABLE
#    define CNOR_X86_PAGE_WRITABLE (1u << 1)
#endif

/**
 * @brief Page user-access permission bit (also enabled in parent directory).
 */
#ifndef CNOR_X86_PAGE_USER
#    define CNOR_X86_PAGE_USER (1u << 2)
#endif
#endif
