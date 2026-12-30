/**
 * @file
 * @brief Explicit memory parameters of the W810i DB2010 prepared-state model.
 */
#ifndef CNOR_DB2010_BOOT_LAYOUT_H
#define CNOR_DB2010_BOOT_LAYOUT_H

/**
 * @brief External RAM physical base.
 */
#ifndef CNOR_DB2010_RAM_BASE
#    define CNOR_DB2010_RAM_BASE 0x4c000000u

#endif /* CNOR_DB2010_RAM_BASE */

/**
 * @brief External RAM length, 16 MiB.
 */
#ifndef CNOR_DB2010_RAM_BYTES
#    define CNOR_DB2010_RAM_BYTES 0x01000000u

#endif /* CNOR_DB2010_RAM_BYTES */

/**
 * @brief Mapped low instruction TCM length, reserved for native vectors.
 */
#ifndef CNOR_DB2010_ITCM_BYTES
#    define CNOR_DB2010_ITCM_BYTES 0x00010000u

#endif /* CNOR_DB2010_ITCM_BYTES */

/**
 * @brief Number of disjoint normalized memory ranges.
 */
#ifndef CNOR_DB2010_BOOT_RANGES
#    define CNOR_DB2010_BOOT_RANGES 3u

#endif /* CNOR_DB2010_BOOT_RANGES */

#endif /* CNOR_DB2010_BOOT_LAYOUT_H */
