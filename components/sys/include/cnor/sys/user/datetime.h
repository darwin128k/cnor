/**
 * @file
 * @brief Encode a date and a time of day for a process.
 */
#ifndef CNOR_SYS_USER_DATETIME_H
#define CNOR_SYS_USER_DATETIME_H

#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Write one record of cnor/sys/user/datetime/abi.h.
 * @param[in] value Date and time, all zero if unknown.
 * @param[out] record CNOR_SYS_USER_DATETIME_BYTES writable bytes.
 */
void
cnor_sys_user_datetime_pack(const lh_datetime_t *value, lh_u8_t *record);

#endif /* CNOR_SYS_USER_DATETIME_H */
