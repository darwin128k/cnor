/**
 * @file
 * @brief Shared QEMU memory probe configuration.
 */
#ifndef CNOR_QEMU_MEMORY_LAYOUT_H
#define CNOR_QEMU_MEMORY_LAYOUT_H

/**
 * @brief First RAM probe pattern.
 */
#ifndef CNOR_QEMU_MEMORY_PATTERN_FIRST
#    define CNOR_QEMU_MEMORY_PATTERN_FIRST 0xC0DEC0DEu

#endif /* CNOR_QEMU_MEMORY_PATTERN_FIRST */

/**
 * @brief Second distinct RAM probe pattern.
 */
#ifndef CNOR_QEMU_MEMORY_PATTERN_SECOND
#    define CNOR_QEMU_MEMORY_PATTERN_SECOND 0x53A9F18Bu

#endif /* CNOR_QEMU_MEMORY_PATTERN_SECOND */

/**
 * @brief Distinct virtual address for the paging demonstration.
 */
#ifndef CNOR_QEMU_VIRTUAL_ALIAS
#    define CNOR_QEMU_VIRTUAL_ALIAS 0x40000000u

#endif /* CNOR_QEMU_VIRTUAL_ALIAS */

/**
 * @brief Byte offset used to verify translation within an aliased page.
 */
#ifndef CNOR_QEMU_VIRTUAL_OFFSET
#    define CNOR_QEMU_VIRTUAL_OFFSET 64u

#endif /* CNOR_QEMU_VIRTUAL_OFFSET */
/**
 * @brief Untouched directory region used to fault before any second-level table exists.
 */
#ifndef CNOR_QEMU_FAULT_ALIAS
#    define CNOR_QEMU_FAULT_ALIAS 0x50000000u

#endif /* CNOR_QEMU_FAULT_ALIAS */

#endif /* CNOR_QEMU_MEMORY_LAYOUT_H */
