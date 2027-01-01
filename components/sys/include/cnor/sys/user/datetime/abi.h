/**
 * @file
 * @brief Scalar user ABI of one date with its time of day.
 */
#ifndef CNOR_SYS_USER_DATETIME_ABI_H
#define CNOR_SYS_USER_DATETIME_ABI_H

/**
 * @brief Size of one record in bytes.
 *
 * The record consists of a little-endian year of two bytes and one byte each for the
 * month, the day, the hour, the minute, the second and a final zero. The month is zero
 * if the time is not known; the other bytes are then zero as well.
 */
#ifndef CNOR_SYS_USER_DATETIME_BYTES
#    define CNOR_SYS_USER_DATETIME_BYTES 8u
#endif /* CNOR_SYS_USER_DATETIME_BYTES */
/**
 * @brief Offset of the year.
 */
#ifndef CNOR_SYS_USER_DATETIME_YEAR
#    define CNOR_SYS_USER_DATETIME_YEAR 0u
#endif /* CNOR_SYS_USER_DATETIME_YEAR */
/**
 * @brief Offset of the month from 1 to 12.
 */
#ifndef CNOR_SYS_USER_DATETIME_MONTH
#    define CNOR_SYS_USER_DATETIME_MONTH 2u
#endif /* CNOR_SYS_USER_DATETIME_MONTH */
/**
 * @brief Offset of the day from 1 to 31.
 */
#ifndef CNOR_SYS_USER_DATETIME_DAY
#    define CNOR_SYS_USER_DATETIME_DAY 3u
#endif /* CNOR_SYS_USER_DATETIME_DAY */
/**
 * @brief Offset of the hour from 0 to 23.
 */
#ifndef CNOR_SYS_USER_DATETIME_HOUR
#    define CNOR_SYS_USER_DATETIME_HOUR 4u
#endif /* CNOR_SYS_USER_DATETIME_HOUR */
/**
 * @brief Offset of the minute from 0 to 59.
 */
#ifndef CNOR_SYS_USER_DATETIME_MINUTE
#    define CNOR_SYS_USER_DATETIME_MINUTE 5u
#endif /* CNOR_SYS_USER_DATETIME_MINUTE */
/**
 * @brief Offset of the second from 0 to 59.
 */
#ifndef CNOR_SYS_USER_DATETIME_SECOND
#    define CNOR_SYS_USER_DATETIME_SECOND 6u
#endif /* CNOR_SYS_USER_DATETIME_SECOND */
/**
 * @brief Offset of the final zero.
 */
#ifndef CNOR_SYS_USER_DATETIME_ZERO
#    define CNOR_SYS_USER_DATETIME_ZERO 7u
#endif /* CNOR_SYS_USER_DATETIME_ZERO */
#if CNOR_SYS_USER_DATETIME_BYTES != 8u || CNOR_SYS_USER_DATETIME_YEAR != 0u ||                     \
    CNOR_SYS_USER_DATETIME_MONTH != 2u || CNOR_SYS_USER_DATETIME_DAY != 3u ||                      \
    CNOR_SYS_USER_DATETIME_HOUR != 4u || CNOR_SYS_USER_DATETIME_MINUTE != 5u ||                    \
    CNOR_SYS_USER_DATETIME_SECOND != 6u || CNOR_SYS_USER_DATETIME_ZERO != 7u
#    error "Incompatible user datetime ABI"

#endif /* CNOR user datetime ABI constants */

#endif /* CNOR_SYS_USER_DATETIME_ABI_H */
