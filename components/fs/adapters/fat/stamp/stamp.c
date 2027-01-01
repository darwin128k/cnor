/**
 * @file
 * @brief Pack dates into directory records and store them with the last write.
 */
#include "cnor/fs/fat/stamp.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/block.h"
#include "lh/core/bit/endian.h"
#include "lh/core/date.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/time.h"
#include "lh/core/bool.h"

/**
 * @brief Read the clock of a volume and check that the format can hold its answer.
 * @param[in] volume Live volume.
 * @param[out] now Writable date and time, unspecified on failure.
 * @return true for a representable date and time.
 */
static lh_bool_t
read_clock(const cnor_fs_fat_t *volume, lh_datetime_t *now)
{
    return volume->clock && volume->clock->now(volume->clock->context, now) &&
           now->date.year >= CNOR_FS_FAT_YEAR_FIRST && now->date.year <= CNOR_FS_FAT_YEAR_LAST &&
           lh_date_ymd_is_valid(now->date.year, now->date.month, now->date.day) &&
           now->time.hour <= LH_TIME_HOUR_MAX && now->time.minute <= LH_TIME_MINUTE_MAX &&
           now->time.second <= LH_TIME_SECOND_MAX;
}

/**
 * @brief Pack a date.
 * @param[in] date Representable date.
 * @return Years since 1980, the month and the day.
 */
static lh_u16_t
pack_date(const lh_date_t *date)
{
    return (lh_u16_t)((lh_u32_t)(date->year - CNOR_FS_FAT_YEAR_FIRST) << CNOR_FS_FAT_YEAR_SHIFT |
                      (lh_u32_t)date->month << CNOR_FS_FAT_MONTH_SHIFT | date->day);
}

/**
 * @brief Pack a time of day with its resolution of two seconds.
 * @param[in] time Valid time.
 * @return Hour, minute and half of the second.
 */
static lh_u16_t
pack_time(const lh_time_t *time)
{
    return (lh_u16_t)((lh_u32_t)time->hour << CNOR_FS_FAT_HOUR_SHIFT |
                      (lh_u32_t)time->minute << CNOR_FS_FAT_MINUTE_SHIFT | time->second >> 1u);
}

/**
 * @brief Store a packed time as the last write and its date also as the last access.
 * @param[in,out] record Complete directory record.
 * @param[in] date Packed date.
 * @param[in] time Packed time.
 */
static void
put_written(lh_u8_t *record, lh_u16_t date, lh_u16_t time)
{
    lh_bit_pack_le16(date, record + CNOR_FS_FAT_ACCESSED_OFFSET);
    lh_bit_pack_le16(time, record + CNOR_FS_FAT_WRITTEN_TIME_OFFSET);
    lh_bit_pack_le16(date, record + CNOR_FS_FAT_WRITTEN_OFFSET);
}

void
cnor_fs_fat_stamp_created(const cnor_fs_fat_t *volume, lh_u8_t *record)
{
    lh_datetime_t now;
    lh_u16_t date = CNOR_FS_FAT_DATE_FIRST;
    lh_u16_t time = 0;
    lh_u8_t fraction = 0;
    if (read_clock(volume, &now))
    {
        date = pack_date(&now.date);
        time = pack_time(&now.time);
        fraction = now.time.second & 1u ? CNOR_FS_FAT_FRACTIONS_PER_SECOND : 0u;
    }
    record[CNOR_FS_FAT_CREATED_FRACTION_OFFSET] = fraction;
    lh_bit_pack_le16(time, record + CNOR_FS_FAT_CREATED_TIME_OFFSET);
    lh_bit_pack_le16(date, record + CNOR_FS_FAT_CREATED_OFFSET);
    put_written(record, date, time);
}

lh_bool_t
cnor_fs_fat_stamp_written(const cnor_fs_fat_t *volume, lh_u8_t *record)
{
    lh_datetime_t now;
    if (!read_clock(volume, &now))
    {
        return lh_bool_false;
    }
    put_written(record, pack_date(&now.date), pack_time(&now.time));
    return lh_bool_true;
}

/**
 * @brief Store the time of the last write and release an open file.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] file Native cookie.
 * @return true if the cookie was live.
 */
static lh_bool_t
close_file(void *context, lh_u32_t file)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_slot_t *slot = cnor_fs_fat_open_slot(volume, file);
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    if (!slot)
    {
        return lh_bool_false;
    }
    /* The contents are already stored, so a missing time is no reason to keep the file open. */
    if (slot->modified && cnor_fs_fat_read_bytes(volume, slot->record, record, sizeof(record)) &&
        cnor_fs_fat_stamp_written(volume, record) &&
        cnor_fs_fat_write_bytes(volume, slot->record, record, sizeof(record)))
    {
        (void)cnor_fs_block_flush(volume->block);
    }
    slot->open = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_stamp_enable(cnor_fs_fat_t *volume, const cnor_fs_clock_t *clock)
{
    if (!volume || !volume->fs.write || !clock || !clock->now)
    {
        return lh_bool_false;
    }
    volume->clock = clock;
    volume->fs.close = close_file;
    return lh_bool_true;
}
