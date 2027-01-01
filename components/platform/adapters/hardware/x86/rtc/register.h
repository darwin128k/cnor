/**
 * @file
 * @brief Ports, registers and bits of the PC real-time clock.
 */
#ifndef CNOR_X86_RTC_REGISTER_H
#define CNOR_X86_RTC_REGISTER_H

/**
 * @brief Port that selects a register; its highest bit would mask the NMI.
 */
#ifndef CNOR_X86_RTC_INDEX
#    define CNOR_X86_RTC_INDEX 0x70u
#endif /* CNOR_X86_RTC_INDEX */
/**
 * @brief Port that transfers the selected register.
 */
#ifndef CNOR_X86_RTC_DATA
#    define CNOR_X86_RTC_DATA 0x71u
#endif /* CNOR_X86_RTC_DATA */
/**
 * @brief Second of the minute.
 */
#ifndef CNOR_X86_RTC_SECOND
#    define CNOR_X86_RTC_SECOND 0x00u
#endif /* CNOR_X86_RTC_SECOND */
/**
 * @brief Minute of the hour.
 */
#ifndef CNOR_X86_RTC_MINUTE
#    define CNOR_X86_RTC_MINUTE 0x02u
#endif /* CNOR_X86_RTC_MINUTE */
/**
 * @brief Hour of the day.
 */
#ifndef CNOR_X86_RTC_HOUR
#    define CNOR_X86_RTC_HOUR 0x04u
#endif /* CNOR_X86_RTC_HOUR */
/**
 * @brief Day of the month.
 */
#ifndef CNOR_X86_RTC_DAY
#    define CNOR_X86_RTC_DAY 0x07u
#endif /* CNOR_X86_RTC_DAY */
/**
 * @brief Month of the year.
 */
#ifndef CNOR_X86_RTC_MONTH
#    define CNOR_X86_RTC_MONTH 0x08u
#endif /* CNOR_X86_RTC_MONTH */
/**
 * @brief Year within its century.
 */
#ifndef CNOR_X86_RTC_YEAR
#    define CNOR_X86_RTC_YEAR 0x09u
#endif /* CNOR_X86_RTC_YEAR */
/**
 * @brief Status register A.
 */
#ifndef CNOR_X86_RTC_STATUS_A
#    define CNOR_X86_RTC_STATUS_A 0x0au
#endif /* CNOR_X86_RTC_STATUS_A */
/**
 * @brief Status A bit while the time is being updated.
 */
#ifndef CNOR_X86_RTC_UPDATING
#    define CNOR_X86_RTC_UPDATING 0x80u
#endif /* CNOR_X86_RTC_UPDATING */
/**
 * @brief Status register B.
 */
#ifndef CNOR_X86_RTC_STATUS_B
#    define CNOR_X86_RTC_STATUS_B 0x0bu
#endif /* CNOR_X86_RTC_STATUS_B */
/**
 * @brief Status B bit for hours from 0 to 23.
 */
#ifndef CNOR_X86_RTC_DAY_HOURS
#    define CNOR_X86_RTC_DAY_HOURS 0x02u
#endif /* CNOR_X86_RTC_DAY_HOURS */
/**
 * @brief Status B bit for binary instead of decimal-coded numbers.
 */
#ifndef CNOR_X86_RTC_BINARY
#    define CNOR_X86_RTC_BINARY 0x04u
#endif /* CNOR_X86_RTC_BINARY */
/**
 * @brief Status register D.
 */
#ifndef CNOR_X86_RTC_STATUS_D
#    define CNOR_X86_RTC_STATUS_D 0x0du
#endif /* CNOR_X86_RTC_STATUS_D */
/**
 * @brief Status D bit while the battery has preserved the time.
 */
#ifndef CNOR_X86_RTC_VALID
#    define CNOR_X86_RTC_VALID 0x80u
#endif /* CNOR_X86_RTC_VALID */
/**
 * @brief Century, a convention of PC firmware.
 */
#ifndef CNOR_X86_RTC_CENTURY
#    define CNOR_X86_RTC_CENTURY 0x32u
#endif /* CNOR_X86_RTC_CENTURY */
/**
 * @brief Bit of an hour after noon on a clock with twelve hours.
 */
#ifndef CNOR_X86_RTC_AFTERNOON
#    define CNOR_X86_RTC_AFTERNOON 0x80u
#endif /* CNOR_X86_RTC_AFTERNOON */

#endif /* CNOR_X86_RTC_REGISTER_H */
