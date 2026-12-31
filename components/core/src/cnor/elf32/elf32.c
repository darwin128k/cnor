/**
 * @file
 * @brief Decode bounded little-endian ELF32 records without native struct casts.
 */
#include "lh/math/align.h"
#include "lh/math/pow2.h"
#include "lh/null.h"
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"
#include "lh/bit/endian.h"
#include "lh/math/multiply.h"
#include "lh/math/range.h"
#include "lh/memory/view.h"

/**
 * @brief Find one full bounded program header.
 * @param[in] image File view.
 * @param[in] index Original program table index.
 * @return Borrowed header bytes or null for invalid bounds.
 */
static const lh_uint8_t *
header(const cnor_elf32_t *image, lh_size_t index)
{
    lh_size_t offset;
    if (!image || !image->bytes || image->table > image->size || index >= image->count ||
        !lh_math_multiply_size(index, CNOR_ELF32_PROGRAM_BYTES, &offset) ||
        offset > image->size - image->table)
    {
        return LH_NULL;
    }
    return lh_memory_view_read(image->bytes, image->size, image->table + offset,
                               CNOR_ELF32_PROGRAM_BYTES);
}

lh_bool_t
cnor_elf32_segment(const cnor_elf32_t *image, lh_size_t index, cnor_elf32_segment_t *segment)
{
    const lh_uint8_t *program = header(image, index);
    if (!program || !segment ||
        lh_bit_endian_read_le32(program + CNOR_ELF32_P_TYPE) != CNOR_ELF32_LOAD)
    {
        return LH_FALSE;
    }
    lh_uint32_t flags = lh_bit_endian_read_le32(program + CNOR_ELF32_P_FLAGS);
    lh_uint32_t align = lh_bit_endian_read_le32(program + CNOR_ELF32_P_ALIGN);
    cnor_elf32_segment_t decoded = {lh_bit_endian_read_le32(program + CNOR_ELF32_P_OFFSET),
                                    lh_bit_endian_read_le32(program + CNOR_ELF32_P_VADDR),
                                    lh_bit_endian_read_le32(program + CNOR_ELF32_P_FILESZ),
                                    lh_bit_endian_read_le32(program + CNOR_ELF32_P_MEMSZ),
                                    (flags & CNOR_ELF32_FLAG_WRITE) != 0,
                                    (flags & CNOR_ELF32_FLAG_EXECUTE) != 0};
    lh_uint32_t allowed = CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_WRITE | CNOR_ELF32_FLAG_EXECUTE;
    if ((flags & ~allowed) || !(flags & CNOR_ELF32_FLAG_READ) ||
        (decoded.writable && decoded.executable) || !decoded.memory_bytes ||
        decoded.file_bytes > decoded.memory_bytes ||
        !lh_math_range_u64(image->size, decoded.offset, decoded.file_bytes) ||
        (lh_uint64_t)decoded.address + decoded.memory_bytes > CNOR_ELF32_ADDRESS_LIMIT ||
        (align > 1u &&
         (!lh_math_pow2_is_u32(align) || lh_math_align_offset_u64(decoded.offset, align) !=
                                             lh_math_align_offset_u64(decoded.address, align))))
    {
        return LH_FALSE;
    }
    *segment = decoded;
    return LH_TRUE;
}

lh_bool_t
cnor_elf32_open(cnor_elf32_t *image, const lh_uint8_t *bytes, lh_size_t size, lh_uint16_t machine)
{
    if (!image || !bytes || size < CNOR_ELF32_HEADER_BYTES || !machine ||
        lh_bit_endian_read_le32(bytes) != CNOR_ELF32_MAGIC ||
        bytes[CNOR_ELF32_CLASS_OFFSET] != CNOR_ELF32_CLASS ||
        bytes[CNOR_ELF32_DATA_OFFSET] != CNOR_ELF32_LITTLE_ENDIAN ||
        bytes[CNOR_ELF32_IDENT_VERSION_OFFSET] != CNOR_ELF32_VERSION ||
        lh_bit_endian_read_le16(bytes + CNOR_ELF32_TYPE_OFFSET) != CNOR_ELF32_EXECUTABLE ||
        lh_bit_endian_read_le16(bytes + CNOR_ELF32_MACHINE_OFFSET) != machine ||
        lh_bit_endian_read_le32(bytes + CNOR_ELF32_VERSION_OFFSET) != CNOR_ELF32_VERSION ||
        lh_bit_endian_read_le16(bytes + CNOR_ELF32_HEADER_SIZE_OFFSET) != CNOR_ELF32_HEADER_BYTES ||
        lh_bit_endian_read_le16(bytes + CNOR_ELF32_PROGRAM_SIZE_OFFSET) != CNOR_ELF32_PROGRAM_BYTES)
    {
        return LH_FALSE;
    }
    lh_uint32_t table = lh_bit_endian_read_le32(bytes + CNOR_ELF32_PROGRAM_OFFSET);
    lh_uint16_t count = lh_bit_endian_read_le16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET);
    lh_uint32_t entry = lh_bit_endian_read_le32(bytes + CNOR_ELF32_ENTRY_OFFSET);
    if (!entry || !count || count > CNOR_ELF32_MAX_PROGRAMS || table < CNOR_ELF32_HEADER_BYTES ||
        table > size || count > (size - table) / CNOR_ELF32_PROGRAM_BYTES)
    {
        return LH_FALSE;
    }
    cnor_elf32_t candidate = {bytes, size, entry, table, count};
    lh_bool_t entry_valid = LH_FALSE;
    lh_uint64_t previous_end = 0;
    for (lh_size_t i = 0; i < count; ++i)
    {
        if (lh_bit_endian_read_le32(header(&candidate, i) + CNOR_ELF32_P_TYPE) == CNOR_ELF32_NULL)
        {
            continue;
        }
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&candidate, i, &segment) || segment.address < previous_end)
        {
            return LH_FALSE;
        }
        previous_end = (lh_uint64_t)segment.address + segment.memory_bytes;
        if (segment.executable && entry >= segment.address &&
            (lh_uint64_t)entry < (lh_uint64_t)segment.address + segment.file_bytes)
        {
            entry_valid = LH_TRUE;
        }
    }
    if (!entry_valid)
    {
        return LH_FALSE;
    }
    *image = candidate;
    return LH_TRUE;
}
