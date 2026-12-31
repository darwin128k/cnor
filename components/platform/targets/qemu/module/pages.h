/**
 * @file
 * @brief Reserved independently mapped native smoke pages.
 */
#ifndef CNOR_QEMU_MODULE_PAGES_H
#define CNOR_QEMU_MODULE_PAGES_H

/**
 * @brief Native smoke region alignment and capacity in bytes.
 */
#ifndef CNOR_QEMU_MODULE_PAGE_BYTES
#    define CNOR_QEMU_MODULE_PAGE_BYTES 4096

#endif /* CNOR_QEMU_MODULE_PAGE_BYTES */
/**
 * @brief Number of simultaneous independent executable regions.
 */
#ifndef CNOR_QEMU_MODULE_PAGE_COUNT
#    define CNOR_QEMU_MODULE_PAGE_COUNT 2

#endif /* CNOR_QEMU_MODULE_PAGE_COUNT */

#endif /* CNOR_QEMU_MODULE_PAGES_H */
