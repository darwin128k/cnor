/**
 * @file
 * @brief Checked GUID partition table discovery without filesystem knowledge.
 *
 * The provider's logical block is the table's unit, matching the primary
 * partition adapter. The adapter never allocates: the caller supplies the
 * scratch block and the working storage for validated entry ranges.
 */
#include "cnor/fs/gpt.h"
#include "cnor/fs/gpt/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/hash/crc.h"
#include "lh/core/util/interval.h"
#include "lh/core/memory.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/null.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Largest accepted partition entry size in bytes.
 */
#ifndef CNOR_FS_GPT_ENTRY_MAX_BYTES
#    define CNOR_FS_GPT_ENTRY_MAX_BYTES 256u
#endif /* CNOR_FS_GPT_ENTRY_MAX_BYTES */

/**
 * @brief Byte width of the GUID partition table header signature.
 */
#ifndef CNOR_FS_GPT_SIGNATURE_LENGTH
#    define CNOR_FS_GPT_SIGNATURE_LENGTH 8u
#endif /* CNOR_FS_GPT_SIGNATURE_LENGTH */

/**
 * @brief Required GUID partition table header signature.
 */
#ifndef CNOR_FS_GPT_SIGNATURE_VALUE
#    define CNOR_FS_GPT_SIGNATURE_VALUE "EFI PART"
#endif /* CNOR_FS_GPT_SIGNATURE_VALUE */

/**
 * @brief Sequential reader over the logical blocks of the provider.
 *
 * The reader borrows one caller-owned scratch block and never reads a block
 * outside the provider's addressable range.
 */
struct gpt_reader
{
    /**
     * @brief Borrowed provider.
     */
    const cnor_fs_block_t *block;
    /**
     * @brief Borrowed scratch holding one logical block.
     */
    lh_u8_t *scratch;
    /**
     * @brief Accessible scratch bytes.
     */
    lh_usize_t scratch_size;
    /**
     * @brief Next logical block to load.
     */
    lh_u64_t next;
    /**
     * @brief Valid bytes currently held in scratch.
     */
    lh_usize_t filled;
    /**
     * @brief Consumed bytes within scratch.
     */
    lh_usize_t position;
};

/**
 * @brief Load the next logical block of the reader.
 * @param[in,out] reader Live reader.
 * @return true when a block was loaded.
 */
static lh_bool_t
load(struct gpt_reader *reader)
{
    if (reader->next >= reader->block->geometry.count ||
        !cnor_fs_block_read(reader->block, reader->next, 1, reader->scratch, reader->scratch_size))
    {
        return lh_bool_false;
    }
    ++reader->next;
    reader->filled = reader->block->geometry.bytes;
    reader->position = 0;
    return lh_bool_true;
}

/**
 * @brief Copy the next bytes of the reader into a caller-owned buffer.
 * @param[in,out] reader Live reader.
 * @param[out] data Writable destination.
 * @param[in] size Byte count to copy.
 * @return true when all bytes were available.
 */
static lh_bool_t
take(struct gpt_reader *reader, lh_u8_t *data, lh_usize_t size)
{
    for (lh_usize_t i = 0; i < size; ++i)
    {
        if (reader->position == reader->filled && !load(reader))
        {
            return lh_bool_false;
        }
        data[i] = reader->scratch[reader->position++];
    }
    return lh_bool_true;
}

/**
 * @brief Test whether an identifier field is entirely zero.
 * @param[in] bytes Identifier bytes.
 * @return true for an all-zero identifier.
 */
static lh_bool_t
blank(const lh_u8_t *bytes)
{
    return lh_str_ptr_find_not_of_chars((const char *)bytes, CNOR_FS_GPT_GUID_BYTES, "", 1u) ==
           lh_null;
}

/**
 * @brief Compute the checksum of one header copy with its own field cleared.
 * @param[in] header Complete header bytes.
 * @param[in] size Declared header size.
 * @return Finished checksum over the header.
 */
static lh_u32_t
header_crc(const lh_u8_t *header, lh_usize_t size)
{
    static const lh_u8_t zeros[CNOR_FS_GPT_CRC_BYTES] = {0u, 0u, 0u, 0u};
    lh_u32_t crc = lh_hash_crc32(header, CNOR_FS_GPT_HEADER_CRC_OFFSET);
    crc = lh_hash_crc32_update(crc, zeros, CNOR_FS_GPT_CRC_BYTES);
    return lh_hash_crc32_update(crc, header + CNOR_FS_GPT_HEADER_CRC_OFFSET + CNOR_FS_GPT_CRC_BYTES,
                                size - CNOR_FS_GPT_HEADER_CRC_OFFSET - CNOR_FS_GPT_CRC_BYTES);
}

lh_bool_t
cnor_fs_gpt_read(const cnor_fs_block_t *block, unsigned index, cnor_fs_gpt_partition_t *partition,
                 cnor_fs_gpt_range_t *ranges, lh_usize_t range_capacity, lh_u8_t *scratch,
                 lh_usize_t scratch_size)
{
    lh_u32_t shift;
    lh_usize_t unit;
    lh_u64_t capacity;
    if (!block || !partition || !scratch || !cnor_fs_block_capacity(block, &capacity) ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.bytes < CNOR_FS_GPT_MIN_SECTOR_BYTES ||
        scratch_size < block->geometry.bytes)
    {
        return lh_bool_false;
    }
    unit = block->geometry.bytes;

    /* The protective record must announce a protective partition. */
    if (!cnor_fs_block_read(block, 0, 1, scratch, scratch_size) ||
        lh_bit_unpack_le16(scratch + CNOR_FS_GPT_PROTECTIVE_SIGNATURE_OFFSET) !=
            CNOR_FS_GPT_PROTECTIVE_SIGNATURE ||
        scratch[CNOR_FS_GPT_PROTECTIVE_TYPE_OFFSET] != CNOR_FS_GPT_PROTECTIVE_TYPE)
    {
        return lh_bool_false;
    }

    /* The primary header carries its own checksum over its declared size. */
    if (!cnor_fs_block_read(block, CNOR_FS_GPT_HEADER_BLOCK, 1, scratch, scratch_size))
    {
        return lh_bool_false;
    }
    if (!lh_memory_is_equal(scratch + CNOR_FS_GPT_SIGNATURE_OFFSET, CNOR_FS_GPT_SIGNATURE_VALUE,
                            CNOR_FS_GPT_SIGNATURE_LENGTH) ||
        lh_bit_unpack_le32(scratch + CNOR_FS_GPT_REVISION_OFFSET) != CNOR_FS_GPT_REVISION)
    {
        return lh_bool_false;
    }
    lh_u32_t header_size = lh_bit_unpack_le32(scratch + CNOR_FS_GPT_HEADER_SIZE_OFFSET);
    if (header_size < CNOR_FS_GPT_HEADER_MIN_BYTES || header_size > unit ||
        header_crc(scratch, header_size) !=
            lh_bit_unpack_le32(scratch + CNOR_FS_GPT_HEADER_CRC_OFFSET))
    {
        return lh_bool_false;
    }
    lh_u64_t current = lh_bit_unpack_le64(scratch + CNOR_FS_GPT_CURRENT_OFFSET);
    lh_u64_t backup = lh_bit_unpack_le64(scratch + CNOR_FS_GPT_BACKUP_OFFSET);
    lh_u64_t first_usable = lh_bit_unpack_le64(scratch + CNOR_FS_GPT_FIRST_USABLE_OFFSET);
    lh_u64_t last_usable = lh_bit_unpack_le64(scratch + CNOR_FS_GPT_LAST_USABLE_OFFSET);
    lh_u64_t entries_block = lh_bit_unpack_le64(scratch + CNOR_FS_GPT_ENTRY_BLOCK_OFFSET);
    lh_u32_t entry_count = lh_bit_unpack_le32(scratch + CNOR_FS_GPT_ENTRY_COUNT_OFFSET);
    lh_u32_t entry_size = lh_bit_unpack_le32(scratch + CNOR_FS_GPT_ENTRY_SIZE_OFFSET);
    lh_u32_t entries_crc = lh_bit_unpack_le32(scratch + CNOR_FS_GPT_ENTRY_CRC_OFFSET);
    if (current != CNOR_FS_GPT_HEADER_BLOCK || backup <= CNOR_FS_GPT_HEADER_BLOCK ||
        backup >= block->geometry.count || first_usable > last_usable ||
        first_usable <= CNOR_FS_GPT_HEADER_BLOCK || last_usable >= block->geometry.count ||
        entries_block <= CNOR_FS_GPT_HEADER_BLOCK || entries_block >= block->geometry.count ||
        !entry_count || entry_count > CNOR_FS_GPT_MAX_ENTRIES ||
        entry_size < CNOR_FS_GPT_ENTRY_MIN_BYTES || entry_size > CNOR_FS_GPT_ENTRY_MAX_BYTES ||
        (entry_size % 8u) || index >= entry_count)
    {
        return lh_bool_false;
    }
    /* Both products fit: the table factors are bounded 32-bit values, and the
     * first table block lies inside a volume of a representable capacity. */
    lh_u64_t total = (lh_u64_t)entry_count * entry_size;
    lh_u64_t span = entries_block * unit;
    if (!lh_interval_ropen_contains_range_by_size(0u, capacity, span, total))
    {
        return lh_bool_false;
    }

    /* The backup header must agree with the primary one. */
    if (!cnor_fs_block_read(block, backup, 1, scratch, scratch_size) ||
        !lh_memory_is_equal(scratch + CNOR_FS_GPT_SIGNATURE_OFFSET, CNOR_FS_GPT_SIGNATURE_VALUE,
                            CNOR_FS_GPT_SIGNATURE_LENGTH) ||
        lh_bit_unpack_le64(scratch + CNOR_FS_GPT_CURRENT_OFFSET) != backup)
    {
        return lh_bool_false;
    }
    lh_u32_t backup_size = lh_bit_unpack_le32(scratch + CNOR_FS_GPT_HEADER_SIZE_OFFSET);
    if (backup_size < CNOR_FS_GPT_HEADER_MIN_BYTES || backup_size > unit ||
        header_crc(scratch, backup_size) !=
            lh_bit_unpack_le32(scratch + CNOR_FS_GPT_HEADER_CRC_OFFSET))
    {
        return lh_bool_false;
    }

    /* Every entry is checked, so the array checksum and the extents agree. */
    struct gpt_reader reader = {block, scratch, scratch_size, entries_block, 0, 0};
    lh_u8_t entry[CNOR_FS_GPT_ENTRY_MAX_BYTES];
    unsigned used = 0;
    lh_u32_t crc = 0;
    for (unsigned i = 0; i < entry_count; ++i)
    {
        if (!take(&reader, entry, entry_size))
        {
            return lh_bool_false;
        }
        crc = lh_hash_crc32_update(crc, entry, entry_size);
        lh_u64_t first = lh_bit_unpack_le64(entry + CNOR_FS_GPT_ENTRY_FIRST_OFFSET);
        lh_u64_t last = lh_bit_unpack_le64(entry + CNOR_FS_GPT_ENTRY_LAST_OFFSET);
        if (blank(entry + CNOR_FS_GPT_ENTRY_TYPE_OFFSET))
        {
            /* An unused entry must not reserve any extent. */
            if (!blank(entry + CNOR_FS_GPT_ENTRY_ID_OFFSET) || first || last)
            {
                return lh_bool_false;
            }
            continue;
        }
        if (blank(entry + CNOR_FS_GPT_ENTRY_ID_OFFSET) || first > last || first < first_usable ||
            last > last_usable)
        {
            return lh_bool_false;
        }
        for (unsigned j = 0; j < used; ++j)
        {
            if (first <= ranges[j].last && ranges[j].first <= last)
            {
                return lh_bool_false;
            }
        }
        if (used == range_capacity)
        {
            return lh_bool_false;
        }
        ranges[used].first = first;
        ranges[used].last = last;
        ++used;
    }
    if (crc != entries_crc)
    {
        return lh_bool_false;
    }

    /* The requested entry is read again to report it outside the loop. */
    struct gpt_reader again = {block, scratch, scratch_size, entries_block, 0, 0};
    for (unsigned i = 0; i <= index; ++i)
    {
        if (!take(&again, entry, entry_size))
        {
            return lh_bool_false;
        }
    }
    if (blank(entry + CNOR_FS_GPT_ENTRY_TYPE_OFFSET))
    {
        return lh_bool_false;
    }
    lh_u64_t first = lh_bit_unpack_le64(entry + CNOR_FS_GPT_ENTRY_FIRST_OFFSET);
    lh_u64_t last = lh_bit_unpack_le64(entry + CNOR_FS_GPT_ENTRY_LAST_OFFSET);
    lh_u64_t base = first << shift;
    lh_u64_t length = (last - first + 1u) << shift;
    if (!lh_interval_ropen_contains_range_by_size(0u, capacity, base, length))
    {
        return lh_bool_false;
    }
    for (lh_usize_t k = 0; k < CNOR_FS_GPT_GUID_BYTES; ++k)
    {
        partition->type[k] = entry[CNOR_FS_GPT_ENTRY_TYPE_OFFSET + k];
        partition->id[k] = entry[CNOR_FS_GPT_ENTRY_ID_OFFSET + k];
    }
    partition->base = base;
    partition->length = length;
    partition->attributes = lh_bit_unpack_le64(entry + CNOR_FS_GPT_ENTRY_ATTRIBUTES_OFFSET);
    return lh_bool_true;
}
