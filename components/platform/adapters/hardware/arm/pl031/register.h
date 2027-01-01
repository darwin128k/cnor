/**
 * @file
 * @brief PL031 real-time clock registers and bits.
 */
#ifndef CNOR_ARM_PL031_REGISTER_H
#define CNOR_ARM_PL031_REGISTER_H

/**
 * @brief Data register, seconds since 1970.
 */
#ifndef CNOR_PL031_DATA
#    define CNOR_PL031_DATA 0x00u
#endif /* CNOR_PL031_DATA */
/**
 * @brief Control register.
 */
#ifndef CNOR_PL031_CONTROL
#    define CNOR_PL031_CONTROL 0x0cu
#endif /* CNOR_PL031_CONTROL */
/**
 * @brief Control bit while the clock runs.
 */
#ifndef CNOR_PL031_RUNNING
#    define CNOR_PL031_RUNNING 0x01u
#endif /* CNOR_PL031_RUNNING */

#endif /* CNOR_ARM_PL031_REGISTER_H */
