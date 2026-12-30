/**
 * @file
 * @brief Checked GUID partition table discovery without filesystem knowledge.
 *
 * The provider's logical block is the table's unit, matching the primary
 * partition adapter. The adapter never allocates: the caller supplies the
 * scratch block and the working storage for validated entry ranges.
 */
#include "adapters/storage/gpt/gpt.h"
#include "adapters/storage/gpt/format.h"
#include "cnor/binary.h"
#include "cnor/checksum/crc32.h"
#include "cnor/math.h"
#include "cnor/memory/bytes.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Largest accepted partition entry size in bytes.
 */
#ifndef CNOR_GPT_ENTRY_MAX_BYTES
#    define CNOR_GPT_ENTRY_MAX_BYTES 256u
#endif

/**
 * @brief Byte width of the GUID partition table header signature.
 */
#ifndef CNOR_GPT_SIGNATURE_LENGTH
#    define CNOR_GPT_SIGNATURE_LENGTH 8u
#endif

/**
 * @brief Required GUID partition table header signature.
 */
#ifndef CNOR_GPT_SIGNATURE_VALUE
#    define CNOR_GPT_SIGNATURE_VALUE "EFI PART"
#endif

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
    const cnor_block_t *block;
    /**
     * @brief Borrowed scratch holding one logical block.
     */
    cnor_uint8_t *scratch;
    /**
     * @brief Accessible scratch bytes.
     */
    cnor_size_t scratch_size;
    /**
     * @brief Next logical block to load.
     */
    cnor_uint64_t next;
    /**
     * @brief Valid bytes currently held in scratch.
     */
    cnor_size_t filled;
    /**
     * @brief Consumed bytes within scratch.
     */
    cnor_size_t position;
};

/**
 * @brief Load the next logical block of the reader.
 * @param[in,out] reader Live reader.
 * @return true when a block was loaded.
 */
static cnor_bool_t
load(struct gpt_reader *reader)
{
    if (reader->next >= reader->block->geometry.count ||
        !cnor_block_read(reader->block, reader->next, 1, reader->scratch, reader->scratch_size))
    {
        return CNOR_FALSE;
    }
    ++reader->next;
    reader->filled = reader->block->geometry.bytes;
    reader->position = 0;
    return CNOR_TRUE;
}

/**
 * @brief Copy the next bytes of the reader into a caller-owned buffer.
 * @param[in,out] reader Live reader.
 * @param[out] data Writable destination.
 * @param[in] size Byte count to copy.
 * @return true when all bytes were available.
 */
static cnor_bool_t
take(struct gpt_reader *reader, cnor_uint8_t *data, cnor_size_t size)
{
    for (cnor_size_t i = 0; i < size; ++i)
    {
        if (reader->position == reader->filled && !load(reader))
        {
            return CNOR_FALSE;
        }
        data[i] = reader->scratch[reader->position++];
    }
    return CNOR_TRUE;
}

/**
 * @brief Test whether an identifier field is entirely zero.
 * @param[in] bytes Identifier bytes.
 * @return true for an all-zero identifier.
 */
static cnor_bool_t
blank(const cnor_uint8_t *bytes)
{
    return cnor_memory_bytes_is_zero(bytes, CNOR_GPT_GUID_BYTES);
}

/**
 * @brief Compute the checksum of one header copy with its own field cleared.
 * @param[in] header Complete header bytes.
 * @param[in] size Declared header size.
 * @return Finished checksum over the header.
 */
static cnor_uint32_t
header_crc(const cnor_uint8_t *header, cnor_size_t size)
{
    static const cnor_uint8_t zeros[CNOR_GPT_CRC_BYTES] = {0u, 0u, 0u, 0u};
    cnor_uint32_t crc = cnor_checksum_crc32_update(cnor_checksum_crc32_init(), header,
                                                    CNOR_GPT_HEADER_CRC_OFFSET);
    crc = cnor_checksum_crc32_update(crc, zeros, CNOR_GPT_CRC_BYTES);
    crc = cnor_checksum_crc32_update(crc, header + CNOR_GPT_HEADER_CRC_OFFSET + CNOR_GPT_CRC_BYTES,
                                      size - CNOR_GPT_HEADER_CRC_OFFSET - CNOR_GPT_CRC_BYTES);
    return cnor_checksum_crc32_final(crc);
}

/**
 * @brief Read one partition of a validated GUID partition table.
 * @param[in] block Initialized provider.
 * @param[in] index Zero-based entry index.
 * @param[out] partition Validated partition.
 * @param[out] ranges Caller-owned working storage for validated entry ranges.
 * @param[in] range_capacity Number of range slots in ranges.
 * @param[out] scratch Scratch of at least one logical block.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for a valid allocated in-range partition.
 */
cnor_bool_t
cnor_gpt_read(const cnor_block_t *block, unsigned index, cnor_gpt_partition_t *partition,
              cnor_gpt_range_t *ranges, cnor_size_t range_capacity, cnor_uint8_t *scratch,
              cnor_size_t scratch_size)
{
    cnor_uint32_t shift;
    cnor_size_t unit;
    cnor_uint64_t capacity;
    if (!block || !partition || !scratch || !cnor_block_capacity(block, &capacity) ||
        !cnor_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.bytes < CNOR_GPT_MIN_SECTOR_BYTES || scratch_size < block->geometry.bytes)
    {
        return CNOR_FALSE;
    }
    unit = block->geometry.bytes;

    /* The protective record must announce a protective partition. */
    if (!cnor_block_read(block, 0, 1, scratch, scratch_size) ||
        cnor_binary_read_le16(scratch + CNOR_GPT_PROTECTIVE_SIGNATURE_OFFSET) !=
            CNOR_GPT_PROTECTIVE_SIGNATURE ||
        scratch[CNOR_GPT_PROTECTIVE_TYPE_OFFSET] != CNOR_GPT_PROTECTIVE_TYPE)
    {
        return CNOR_FALSE;
    }

    /* The primary header carries its own checksum over its declared size. */
    if (!cnor_block_read(block, CNOR_GPT_HEADER_BLOCK, 1, scratch, scratch_size))
    {
        return CNOR_FALSE;
    }
    if (!cnor_memory_bytes_equal(scratch + CNOR_GPT_SIGNATURE_OFFSET, CNOR_GPT_SIGNATURE_VALUE,
                                  CNOR_GPT_SIGNATURE_LENGTH) ||
        cnor_binary_read_le32(scratch + CNOR_GPT_REVISION_OFFSET) != CNOR_GPT_REVISION)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t header_size = cnor_binary_read_le32(scratch + CNOR_GPT_HEADER_SIZE_OFFSET);
    if (header_size < CNOR_GPT_HEADER_MIN_BYTES || header_size > unit ||
        header_crc(scratch, header_size) !=
            cnor_binary_read_le32(scratch + CNOR_GPT_HEADER_CRC_OFFSET))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t current = cnor_binary_read_le64(scratch + CNOR_GPT_CURRENT_OFFSET);
    cnor_uint64_t backup = cnor_binary_read_le64(scratch + CNOR_GPT_BACKUP_OFFSET);
    cnor_uint64_t first_usable = cnor_binary_read_le64(scratch + CNOR_GPT_FIRST_USABLE_OFFSET);
    cnor_uint64_t last_usable = cnor_binary_read_le64(scratch + CNOR_GPT_LAST_USABLE_OFFSET);
    cnor_uint64_t entries_block = cnor_binary_read_le64(scratch + CNOR_GPT_ENTRY_BLOCK_OFFSET);
    cnor_uint32_t entry_count = cnor_binary_read_le32(scratch + CNOR_GPT_ENTRY_COUNT_OFFSET);
    cnor_uint32_t entry_size = cnor_binary_read_le32(scratch + CNOR_GPT_ENTRY_SIZE_OFFSET);
    cnor_uint32_t entries_crc = cnor_binary_read_le32(scratch + CNOR_GPT_ENTRY_CRC_OFFSET);
    if (current != CNOR_GPT_HEADER_BLOCK || backup <= CNOR_GPT_HEADER_BLOCK ||
        backup >= block->geometry.count || first_usable > last_usable ||
        first_usable <= CNOR_GPT_HEADER_BLOCK || last_usable >= block->geometry.count ||
        entries_block <= CNOR_GPT_HEADER_BLOCK || entries_block >= block->geometry.count ||
        !entry_count || entry_count > CNOR_GPT_MAX_ENTRIES ||
        entry_size < CNOR_GPT_ENTRY_MIN_BYTES || entry_size > CNOR_GPT_ENTRY_MAX_BYTES ||
        (entry_size % 8u) || index >= entry_count)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t total;
    cnor_uint64_t span;
    if (!cnor_math_multiply_u64(entry_count, entry_size, &total) ||
        !cnor_math_multiply_u64(entries_block, unit, &span) ||
        !cnor_math_range_u64(capacity, span, total))
    {
        return CNOR_FALSE;
    }

    /* The backup header must agree with the primary one. */
    if (!cnor_block_read(block, backup, 1, scratch, scratch_size) ||
        !cnor_memory_bytes_equal(scratch + CNOR_GPT_SIGNATURE_OFFSET, CNOR_GPT_SIGNATURE_VALUE,
                                  CNOR_GPT_SIGNATURE_LENGTH) ||
        cnor_binary_read_le64(scratch + CNOR_GPT_CURRENT_OFFSET) != backup)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t backup_size = cnor_binary_read_le32(scratch + CNOR_GPT_HEADER_SIZE_OFFSET);
    if (backup_size < CNOR_GPT_HEADER_MIN_BYTES || backup_size > unit ||
        header_crc(scratch, backup_size) !=
            cnor_binary_read_le32(scratch + CNOR_GPT_HEADER_CRC_OFFSET))
    {
        return CNOR_FALSE;
    }

    /* Every entry is checked, so the array checksum and the extents agree. */
    struct gpt_reader reader = {block, scratch, scratch_size, entries_block, 0, 0};
    cnor_uint8_t entry[CNOR_GPT_ENTRY_MAX_BYTES];
    unsigned used = 0;
    cnor_uint32_t crc = cnor_checksum_crc32_init();
    for (unsigned i = 0; i < entry_count; ++i)
    {
        if (!take(&reader, entry, entry_size))
        {
            return CNOR_FALSE;
        }
        crc = cnor_checksum_crc32_update(crc, entry, entry_size);
        cnor_uint64_t first = cnor_binary_read_le64(entry + CNOR_GPT_ENTRY_FIRST_OFFSET);
        cnor_uint64_t last = cnor_binary_read_le64(entry + CNOR_GPT_ENTRY_LAST_OFFSET);
        if (blank(entry + CNOR_GPT_ENTRY_TYPE_OFFSET))
        {
            /* An unused entry must not reserve any extent. */
            if (!blank(entry + CNOR_GPT_ENTRY_ID_OFFSET) || first || last)
            {
                return CNOR_FALSE;
            }
            continue;
        }
        if (blank(entry + CNOR_GPT_ENTRY_ID_OFFSET) || first > last ||
            first < first_usable || last > last_usable)
        {
            return CNOR_FALSE;
        }
        for (unsigned j = 0; j < used; ++j)
        {
            if (first <= ranges[j].last && ranges[j].first <= last)
            {
                return CNOR_FALSE;
            }
        }
        if (used == range_capacity)
        {
            return CNOR_FALSE;
        }
        ranges[used].first = first;
        ranges[used].last = last;
        ++used;
    }
    if (cnor_checksum_crc32_final(crc) != entries_crc)
    {
        return CNOR_FALSE;
    }

    /* The requested entry is read again to report it outside the loop. */
    struct gpt_reader again = {block, scratch, scratch_size, entries_block, 0, 0};
    for (unsigned i = 0; i <= index; ++i)
    {
        if (!take(&again, entry, entry_size))
        {
            return CNOR_FALSE;
        }
    }
    if (blank(entry + CNOR_GPT_ENTRY_TYPE_OFFSET))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t first = cnor_binary_read_le64(entry + CNOR_GPT_ENTRY_FIRST_OFFSET);
    cnor_uint64_t last = cnor_binary_read_le64(entry + CNOR_GPT_ENTRY_LAST_OFFSET);
    cnor_uint64_t base = first << shift;
    cnor_uint64_t length = (last - first + 1u) << shift;
    if (!cnor_math_range_u64(capacity, base, length))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t k = 0; k < CNOR_GPT_GUID_BYTES; ++k)
    {
        partition->type[k] = entry[CNOR_GPT_ENTRY_TYPE_OFFSET + k];
        partition->id[k] = entry[CNOR_GPT_ENTRY_ID_OFFSET + k];
    }
    partition->base = base;
    partition->length = length;
    partition->attributes = cnor_binary_read_le64(entry + CNOR_GPT_ENTRY_ATTRIBUTES_OFFSET);
    return CNOR_TRUE;
}
