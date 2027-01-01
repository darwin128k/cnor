/**
 * @file
 * @brief Scalar user ABI for reading the wall clock.
 */
#ifndef CNOR_SYS_USER_CLOCK_ABI_H
#define CNOR_SYS_USER_CLOCK_ABI_H

/**
 * @brief Read the current date and time: address of a record of cnor/sys/user/datetime/abi.h.
 *
 * The second argument is zero and the returned value is zero. UNAVAILABLE means that the
 * clock does not know the time. The clock can jump and is no measure of durations.
 */
#ifndef CNOR_SYS_USER_CLOCK_NOW
#    define CNOR_SYS_USER_CLOCK_NOW 0x150u
#endif /* CNOR_SYS_USER_CLOCK_NOW */
#if CNOR_SYS_USER_CLOCK_NOW != 0x150u
#    error "Incompatible user clock ABI"

#endif /* CNOR_SYS_USER_CLOCK_NOW != 0x150u */

#endif /* CNOR_SYS_USER_CLOCK_ABI_H */
