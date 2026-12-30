/**
 * @file
 * @brief Versatile/PB emulated NOR and RAM fixture geometry.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_LAYOUT_H
#define CNOR_ARM_VERSATILE_XIP_LAYOUT_H

/**
 * @brief Versatile/PB CFI flash array base.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_NOR_BASE
#    define CNOR_ARM_VERSATILE_XIP_NOR_BASE 0x34000000u

#endif /* CNOR_ARM_VERSATILE_XIP_NOR_BASE */

/**
 * @brief Versatile/PB CFI flash array size (64 MiB).
 */
#ifndef CNOR_ARM_VERSATILE_XIP_NOR_SIZE
#    define CNOR_ARM_VERSATILE_XIP_NOR_SIZE 0x04000000u

#endif /* CNOR_ARM_VERSATILE_XIP_NOR_SIZE */

/**
 * @brief Physical RAM size of the test machine (32 MiB).
 */
#ifndef CNOR_ARM_VERSATILE_XIP_RAM_SIZE
#    define CNOR_ARM_VERSATILE_XIP_RAM_SIZE 0x02000000u

#endif /* CNOR_ARM_VERSATILE_XIP_RAM_SIZE */

/**
 * @brief ARM-state instruction alignment in bytes.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_ALIGNMENT
#    define CNOR_ARM_VERSATILE_XIP_ALIGNMENT 4u

#endif /* CNOR_ARM_VERSATILE_XIP_ALIGNMENT */

/**
 * @brief Number of bytes in the separate NOR read fixture.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_PROBE_SIZE
#    define CNOR_ARM_VERSATILE_XIP_PROBE_SIZE 4u

#endif /* CNOR_ARM_VERSATILE_XIP_PROBE_SIZE */

/**
 * @brief Initial writable data sentinel, copied only into RAM.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_DATA_INITIAL
#    define CNOR_ARM_VERSATILE_XIP_DATA_INITIAL 0x434e4f52u

#endif /* CNOR_ARM_VERSATILE_XIP_DATA_INITIAL */

/**
 * @brief Distinct writable value established by module activation.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_DATA_ACTIVE
#    define CNOR_ARM_VERSATILE_XIP_DATA_ACTIVE 0x58495021u

#endif /* CNOR_ARM_VERSATILE_XIP_DATA_ACTIVE */

/**
 * @brief Unique module identifier for the smoke composition.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_MODULE_ID
#    define CNOR_ARM_VERSATILE_XIP_MODULE_ID 1u

#endif /* CNOR_ARM_VERSATILE_XIP_MODULE_ID */

#endif /* CNOR_ARM_VERSATILE_XIP_LAYOUT_H */
