/**
 * @file
 * @brief Decode bounded little-endian ELF32 records without native struct casts.
 */
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/math/ops.h"
#include "lh/core/null.h"
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/interval.h"
#include "lh/core/size/limits.h"

/**
 * @brief Find one full bounded program header.
 * @param[in] image File view.
 * @param[in] index Original program table index.
 * @return Borrowed header bytes or null for invalid bounds.
 */
static const lh_u8_t *
header(const cnor_elf32_t *image, lh_usize_t index)
{
    if (!image || !image->bytes || image->table > image->size || index >= image->count ||
        lh_interval_closed_is_mul_overflow(index, CNOR_ELF32_PROGRAM_BYTES, 0u, LH_USIZE_T_MAX))
    {
        return lh_null;
    }
    lh_usize_t offset = index * CNOR_ELF32_PROGRAM_BYTES;
    lh_usize_t available = image->size - image->table;
    return lh_interval_ropen_contains_range_by_size(0u, available, offset, CNOR_ELF32_PROGRAM_BYTES)
               ? image->bytes + image->table + offset
               : lh_null;
}

lh_bool_t
cnor_elf32_segment(const cnor_elf32_t *image, lh_usize_t index, cnor_elf32_segment_t *segment)
{
    const lh_u8_t *program = header(image, index);
    if (!program || !segment || lh_bit_unpack_le32(program + CNOR_ELF32_P_TYPE) != CNOR_ELF32_LOAD)
    {
        return lh_bool_false;
    }
    lh_u32_t flags = lh_bit_unpack_le32(program + CNOR_ELF32_P_FLAGS);
    lh_u32_t align = lh_bit_unpack_le32(program + CNOR_ELF32_P_ALIGN);
    cnor_elf32_segment_t decoded = {lh_bit_unpack_le32(program + CNOR_ELF32_P_OFFSET),
                                    lh_bit_unpack_le32(program + CNOR_ELF32_P_VADDR),
                                    lh_bit_unpack_le32(program + CNOR_ELF32_P_FILESZ),
                                    lh_bit_unpack_le32(program + CNOR_ELF32_P_MEMSZ),
                                    (flags & CNOR_ELF32_FLAG_WRITE) != 0,
                                    (flags & CNOR_ELF32_FLAG_EXECUTE) != 0};
    lh_u32_t allowed = CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_WRITE | CNOR_ELF32_FLAG_EXECUTE;
    if ((flags & ~allowed) || !(flags & CNOR_ELF32_FLAG_READ) ||
        (decoded.writable && decoded.executable) || !decoded.memory_bytes ||
        decoded.file_bytes > decoded.memory_bytes ||
        !lh_interval_ropen_contains_range_by_size(0u, image->size, decoded.offset,
                                                  decoded.file_bytes) ||
        (lh_u64_t)decoded.address + decoded.memory_bytes > CNOR_ELF32_ADDRESS_LIMIT ||
        (align > 1u &&
         (!lh_math_is_power_of_two(align) || lh_addr_align_by_offset(decoded.offset, align) !=
                                                 lh_addr_align_by_offset(decoded.address, align))))
    {
        return lh_bool_false;
    }
    *segment = decoded;
    return lh_bool_true;
}

lh_bool_t
cnor_elf32_open(cnor_elf32_t *image, const lh_u8_t *bytes, lh_usize_t size, lh_u16_t machine)
{
    if (!image || !bytes || size < CNOR_ELF32_HEADER_BYTES || !machine ||
        lh_bit_unpack_le32(bytes) != CNOR_ELF32_MAGIC ||
        bytes[CNOR_ELF32_CLASS_OFFSET] != CNOR_ELF32_CLASS ||
        bytes[CNOR_ELF32_DATA_OFFSET] != CNOR_ELF32_LITTLE_ENDIAN ||
        bytes[CNOR_ELF32_IDENT_VERSION_OFFSET] != CNOR_ELF32_VERSION ||
        lh_bit_unpack_le16(bytes + CNOR_ELF32_TYPE_OFFSET) != CNOR_ELF32_EXECUTABLE ||
        lh_bit_unpack_le16(bytes + CNOR_ELF32_MACHINE_OFFSET) != machine ||
        lh_bit_unpack_le32(bytes + CNOR_ELF32_VERSION_OFFSET) != CNOR_ELF32_VERSION ||
        lh_bit_unpack_le16(bytes + CNOR_ELF32_HEADER_SIZE_OFFSET) != CNOR_ELF32_HEADER_BYTES ||
        lh_bit_unpack_le16(bytes + CNOR_ELF32_PROGRAM_SIZE_OFFSET) != CNOR_ELF32_PROGRAM_BYTES)
    {
        return lh_bool_false;
    }
    lh_u32_t table = lh_bit_unpack_le32(bytes + CNOR_ELF32_PROGRAM_OFFSET);
    lh_u16_t count = lh_bit_unpack_le16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET);
    lh_u32_t entry = lh_bit_unpack_le32(bytes + CNOR_ELF32_ENTRY_OFFSET);
    if (!entry || !count || count > CNOR_ELF32_MAX_PROGRAMS || table < CNOR_ELF32_HEADER_BYTES ||
        table > size || count > (size - table) / CNOR_ELF32_PROGRAM_BYTES)
    {
        return lh_bool_false;
    }
    cnor_elf32_t candidate = {bytes, size, entry, table, count};
    lh_bool_t entry_valid = lh_bool_false;
    lh_u64_t previous_end = 0;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (lh_bit_unpack_le32(header(&candidate, i) + CNOR_ELF32_P_TYPE) == CNOR_ELF32_NULL)
        {
            continue;
        }
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&candidate, i, &segment) || segment.address < previous_end)
        {
            return lh_bool_false;
        }
        previous_end = (lh_u64_t)segment.address + segment.memory_bytes;
        if (segment.executable && entry >= segment.address &&
            (lh_u64_t)entry < (lh_u64_t)segment.address + segment.file_bytes)
        {
            entry_valid = lh_bool_true;
        }
    }
    if (!entry_valid)
    {
        return lh_bool_false;
    }
    *image = candidate;
    return lh_bool_true;
}
