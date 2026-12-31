/**
 * @file
 * @brief Scalar user ABI of the console.
 */
#ifndef CNOR_USER_CONSOLE_ABI_H
#define CNOR_USER_CONSOLE_ABI_H

/**
 * @brief Take the bytes that are available now: buffer address and size.
 *
 * Returns the number of bytes, or zero if bytes were lost at this place.
 * UNAVAILABLE means that nothing has arrived.
 */
#ifndef CNOR_USER_CONSOLE_READ
#    define CNOR_USER_CONSOLE_READ 0x140u
#endif /* CNOR_USER_CONSOLE_READ */
/**
 * @brief Sleep until something may have arrived; both arguments must be zero.
 * The next read can still find nothing, so the caller repeats both in a loop.
 */
#ifndef CNOR_USER_CONSOLE_WAIT
#    define CNOR_USER_CONSOLE_WAIT 0x141u
#endif /* CNOR_USER_CONSOLE_WAIT */
/**
 * @brief Print bytes: buffer address and size.
 *
 * Returns the number of printed bytes, which can be less than requested.
 */
#ifndef CNOR_USER_CONSOLE_WRITE
#    define CNOR_USER_CONSOLE_WRITE 0x142u
#endif /* CNOR_USER_CONSOLE_WRITE */
#if CNOR_USER_CONSOLE_READ != 0x140u || CNOR_USER_CONSOLE_WAIT != 0x141u ||                        \
    CNOR_USER_CONSOLE_WRITE != 0x142u
#    error "Incompatible user console ABI"

#endif /* CNOR user console ABI constants */

#endif /* CNOR_USER_CONSOLE_ABI_H */
