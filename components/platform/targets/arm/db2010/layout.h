/**
 * @file
 * @brief First W810i model smoke configuration.
 */
#ifndef CNOR_DB2010_TARGET_LAYOUT_H
#define CNOR_DB2010_TARGET_LAYOUT_H

#include "adapters/boot/db2010/layout.h"

/**
 * @brief Physical page size used by the portable allocator.
 */
#ifndef CNOR_DB2010_PAGE_BYTES
#    define CNOR_DB2010_PAGE_BYTES 4096u

#endif /* CNOR_DB2010_PAGE_BYTES */
/**
 * @brief Number of physical page slots covering the 16 MiB arena.
 */
#ifndef CNOR_DB2010_PAGES
#    define CNOR_DB2010_PAGES (CNOR_DB2010_RAM_BYTES / CNOR_DB2010_PAGE_BYTES)

#endif /* CNOR_DB2010_PAGES */
/**
 * @brief Exact timer frequency from a 32768 Hz model clock.
 */
#ifndef CNOR_DB2010_TIMER_HZ
#    define CNOR_DB2010_TIMER_HZ 128u

#endif /* CNOR_DB2010_TIMER_HZ */
/**
 * @brief Number of actual IRQ deliveries for the first clock proof.
 */
#ifndef CNOR_DB2010_TIMER_TICKS
#    define CNOR_DB2010_TIMER_TICKS 3u

#endif /* CNOR_DB2010_TIMER_TICKS */
/**
 * @brief First allocated page test word.
 */
#ifndef CNOR_DB2010_PATTERN_A
#    define CNOR_DB2010_PATTERN_A 0xc4012010u

#endif /* CNOR_DB2010_PATTERN_A */
/**
 * @brief Second allocated page test word.
 */
#ifndef CNOR_DB2010_PATTERN_B
#    define CNOR_DB2010_PATTERN_B 0xc4022010u

#endif /* CNOR_DB2010_PATTERN_B */
/**
 * @brief Portable diagnostic module identifier.
 */
#ifndef CNOR_DB2010_MODULE
#    define CNOR_DB2010_MODULE 1u

#endif /* CNOR_DB2010_MODULE */

#endif /* CNOR_DB2010_TARGET_LAYOUT_H */
