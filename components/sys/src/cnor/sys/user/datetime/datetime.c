/**
 * @file
 * @brief Encode a date and a time of day without padding of the compiler.
 */
#include "cnor/sys/user/datetime.h"
#include "cnor/sys/user/datetime/abi.h"
#include "lh/core/bit/endian.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"

void
cnor_sys_user_datetime_pack(const lh_datetime_t *value, lh_u8_t *record)
{
    lh_bit_pack_le16(value->date.year, record + CNOR_SYS_USER_DATETIME_YEAR);
    record[CNOR_SYS_USER_DATETIME_MONTH] = value->date.month;
    record[CNOR_SYS_USER_DATETIME_DAY] = value->date.day;
    record[CNOR_SYS_USER_DATETIME_HOUR] = value->time.hour;
    record[CNOR_SYS_USER_DATETIME_MINUTE] = value->time.minute;
    record[CNOR_SYS_USER_DATETIME_SECOND] = value->time.second;
    record[CNOR_SYS_USER_DATETIME_ZERO] = 0;
}
