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
#include "lh/bit/endian.h"
#include "lh/hash/crc32.h"
#include "lh/math/multiply.h"
#include "lh/math/range.h"
#include "lh/memory/bytes.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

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
    lh_uint8_t *scratch;
    /**
     * @brief Accessible scratch bytes.
     */
    lh_size_t scratch_size;
    /**
     * @brief Next logical block to load.
     */
    lh_uint64_t next;
    /**
     * @brief Valid bytes currently held in scratch.
     */
    lh_size_t filled;
    /**
     * @brief Consumed bytes within scratch.
     */
    lh_size_t position;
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
        return LH_FALSE;
    }
    ++reader->next;
    reader->filled = reader->block->geometry.bytes;
    reader->position = 0;
    return LH_TRUE;
}

/**
 * @brief Copy the next bytes of the reader into a caller-owned buffer.
 * @param[in,out] reader Live reader.
 * @param[out] data Writable destination.
 * @param[in] size Byte count to copy.
 * @return true when all bytes were available.
 */
static lh_bool_t
take(struct gpt_reader *reader, lh_uint8_t *data, lh_size_t size)
{
    for (lh_size_t i = 0; i < size; ++i)
    {
        if (reader->position == reader->filled && !load(reader))
        {
            return LH_FALSE;
        }
        data[i] = reader->scratch[reader->position++];
    }
    return LH_TRUE;
}

/**
 * @brief Test whether an identifier field is entirely zero.
 * @param[in] bytes Identifier bytes.
 * @return true for an all-zero identifier.
 */
static lh_bool_t
blank(const lh_uint8_t *bytes)
{
    return lh_memory_bytes_is_zero(bytes, CNOR_FS_GPT_GUID_BYTES);
}

/**
 * @brief Compute the checksum of one header copy with its own field cleared.
 * @param[in] header Complete header bytes.
 * @param[in] size Declared header size.
 * @return Finished checksum over the header.
 */
static lh_uint32_t
header_crc(const lh_uint8_t *header, lh_size_t size)
{
    static const lh_uint8_t zeros[CNOR_FS_GPT_CRC_BYTES] = {0u, 0u, 0u, 0u};
    lh_uint32_t crc =
        lh_hash_crc32_update(lh_hash_crc32_init(), header, CNOR_FS_GPT_HEADER_CRC_OFFSET);
    crc = lh_hash_crc32_update(crc, zeros, CNOR_FS_GPT_CRC_BYTES);
    crc = lh_hash_crc32_update(crc, header + CNOR_FS_GPT_HEADER_CRC_OFFSET + CNOR_FS_GPT_CRC_BYTES,
                               size - CNOR_FS_GPT_HEADER_CRC_OFFSET - CNOR_FS_GPT_CRC_BYTES);
    return lh_hash_crc32_final(crc);
}

lh_bool_t
cnor_fs_gpt_read(const cnor_fs_block_t *block, unsigned index, cnor_fs_gpt_partition_t *partition,
                 cnor_fs_gpt_range_t *ranges, lh_size_t range_capacity, lh_uint8_t *scratch,
                 lh_size_t scratch_size)
{
    lh_uint32_t shift;
    lh_size_t unit;
    lh_uint64_t capacity;
    if (!block || !partition || !scratch || !cnor_fs_block_capacity(block, &capacity) ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.bytes < CNOR_FS_GPT_MIN_SECTOR_BYTES ||
        scratch_size < block->geometry.bytes)
    {
        return LH_FALSE;
    }
    unit = block->geometry.bytes;

    /* The protective record must announce a protective partition. */
    if (!cnor_fs_block_read(block, 0, 1, scratch, scratch_size) ||
        lh_bit_endian_read_le16(scratch + CNOR_FS_GPT_PROTECTIVE_SIGNATURE_OFFSET) !=
            CNOR_FS_GPT_PROTECTIVE_SIGNATURE ||
        scratch[CNOR_FS_GPT_PROTECTIVE_TYPE_OFFSET] != CNOR_FS_GPT_PROTECTIVE_TYPE)
    {
        return LH_FALSE;
    }

    /* The primary header carries its own checksum over its declared size. */
    if (!cnor_fs_block_read(block, CNOR_FS_GPT_HEADER_BLOCK, 1, scratch, scratch_size))
    {
        return LH_FALSE;
    }
    if (!lh_memory_bytes_equal(scratch + CNOR_FS_GPT_SIGNATURE_OFFSET, CNOR_FS_GPT_SIGNATURE_VALUE,
                               CNOR_FS_GPT_SIGNATURE_LENGTH) ||
        lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_REVISION_OFFSET) != CNOR_FS_GPT_REVISION)
    {
        return LH_FALSE;
    }
    lh_uint32_t header_size = lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_HEADER_SIZE_OFFSET);
    if (header_size < CNOR_FS_GPT_HEADER_MIN_BYTES || header_size > unit ||
        header_crc(scratch, header_size) !=
            lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_HEADER_CRC_OFFSET))
    {
        return LH_FALSE;
    }
    lh_uint64_t current = lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_CURRENT_OFFSET);
    lh_uint64_t backup = lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_BACKUP_OFFSET);
    lh_uint64_t first_usable = lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_FIRST_USABLE_OFFSET);
    lh_uint64_t last_usable = lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_LAST_USABLE_OFFSET);
    lh_uint64_t entries_block = lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_ENTRY_BLOCK_OFFSET);
    lh_uint32_t entry_count = lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_ENTRY_COUNT_OFFSET);
    lh_uint32_t entry_size = lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_ENTRY_SIZE_OFFSET);
    lh_uint32_t entries_crc = lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_ENTRY_CRC_OFFSET);
    if (current != CNOR_FS_GPT_HEADER_BLOCK || backup <= CNOR_FS_GPT_HEADER_BLOCK ||
        backup >= block->geometry.count || first_usable > last_usable ||
        first_usable <= CNOR_FS_GPT_HEADER_BLOCK || last_usable >= block->geometry.count ||
        entries_block <= CNOR_FS_GPT_HEADER_BLOCK || entries_block >= block->geometry.count ||
        !entry_count || entry_count > CNOR_FS_GPT_MAX_ENTRIES ||
        entry_size < CNOR_FS_GPT_ENTRY_MIN_BYTES || entry_size > CNOR_FS_GPT_ENTRY_MAX_BYTES ||
        (entry_size % 8u) || index >= entry_count)
    {
        return LH_FALSE;
    }
    lh_uint64_t total;
    lh_uint64_t span;
    if (!lh_math_multiply_u64(entry_count, entry_size, &total) ||
        !lh_math_multiply_u64(entries_block, unit, &span) ||
        !lh_math_range_u64(capacity, span, total))
    {
        return LH_FALSE;
    }

    /* The backup header must agree with the primary one. */
    if (!cnor_fs_block_read(block, backup, 1, scratch, scratch_size) ||
        !lh_memory_bytes_equal(scratch + CNOR_FS_GPT_SIGNATURE_OFFSET, CNOR_FS_GPT_SIGNATURE_VALUE,
                               CNOR_FS_GPT_SIGNATURE_LENGTH) ||
        lh_bit_endian_read_le64(scratch + CNOR_FS_GPT_CURRENT_OFFSET) != backup)
    {
        return LH_FALSE;
    }
    lh_uint32_t backup_size = lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_HEADER_SIZE_OFFSET);
    if (backup_size < CNOR_FS_GPT_HEADER_MIN_BYTES || backup_size > unit ||
        header_crc(scratch, backup_size) !=
            lh_bit_endian_read_le32(scratch + CNOR_FS_GPT_HEADER_CRC_OFFSET))
    {
        return LH_FALSE;
    }

    /* Every entry is checked, so the array checksum and the extents agree. */
    struct gpt_reader reader = {block, scratch, scratch_size, entries_block, 0, 0};
    lh_uint8_t entry[CNOR_FS_GPT_ENTRY_MAX_BYTES];
    unsigned used = 0;
    lh_uint32_t crc = lh_hash_crc32_init();
    for (unsigned i = 0; i < entry_count; ++i)
    {
        if (!take(&reader, entry, entry_size))
        {
            return LH_FALSE;
        }
        crc = lh_hash_crc32_update(crc, entry, entry_size);
        lh_uint64_t first = lh_bit_endian_read_le64(entry + CNOR_FS_GPT_ENTRY_FIRST_OFFSET);
        lh_uint64_t last = lh_bit_endian_read_le64(entry + CNOR_FS_GPT_ENTRY_LAST_OFFSET);
        if (blank(entry + CNOR_FS_GPT_ENTRY_TYPE_OFFSET))
        {
            /* An unused entry must not reserve any extent. */
            if (!blank(entry + CNOR_FS_GPT_ENTRY_ID_OFFSET) || first || last)
            {
                return LH_FALSE;
            }
            continue;
        }
        if (blank(entry + CNOR_FS_GPT_ENTRY_ID_OFFSET) || first > last || first < first_usable ||
            last > last_usable)
        {
            return LH_FALSE;
        }
        for (unsigned j = 0; j < used; ++j)
        {
            if (first <= ranges[j].last && ranges[j].first <= last)
            {
                return LH_FALSE;
            }
        }
        if (used == range_capacity)
        {
            return LH_FALSE;
        }
        ranges[used].first = first;
        ranges[used].last = last;
        ++used;
    }
    if (lh_hash_crc32_final(crc) != entries_crc)
    {
        return LH_FALSE;
    }

    /* The requested entry is read again to report it outside the loop. */
    struct gpt_reader again = {block, scratch, scratch_size, entries_block, 0, 0};
    for (unsigned i = 0; i <= index; ++i)
    {
        if (!take(&again, entry, entry_size))
        {
            return LH_FALSE;
        }
    }
    if (blank(entry + CNOR_FS_GPT_ENTRY_TYPE_OFFSET))
    {
        return LH_FALSE;
    }
    lh_uint64_t first = lh_bit_endian_read_le64(entry + CNOR_FS_GPT_ENTRY_FIRST_OFFSET);
    lh_uint64_t last = lh_bit_endian_read_le64(entry + CNOR_FS_GPT_ENTRY_LAST_OFFSET);
    lh_uint64_t base = first << shift;
    lh_uint64_t length = (last - first + 1u) << shift;
    if (!lh_math_range_u64(capacity, base, length))
    {
        return LH_FALSE;
    }
    for (lh_size_t k = 0; k < CNOR_FS_GPT_GUID_BYTES; ++k)
    {
        partition->type[k] = entry[CNOR_FS_GPT_ENTRY_TYPE_OFFSET + k];
        partition->id[k] = entry[CNOR_FS_GPT_ENTRY_ID_OFFSET + k];
    }
    partition->base = base;
    partition->length = length;
    partition->attributes = lh_bit_endian_read_le64(entry + CNOR_FS_GPT_ENTRY_ATTRIBUTES_OFFSET);
    return LH_TRUE;
}
