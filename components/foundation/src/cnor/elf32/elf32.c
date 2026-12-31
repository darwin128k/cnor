/**
 * @file
 * @brief Decode bounded little-endian ELF32 records without native struct casts.
 */
#include "cnor/types/null.h"
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"
#include "cnor/binary.h"
#include "cnor/math.h"
#include "cnor/memory/view.h"

/**
 * @brief Find one full bounded program header.
 * @param[in] image File view.
 * @param[in] index Original program table index.
 * @return Borrowed header bytes or null for invalid bounds.
 */
static const cnor_uint8_t *
header(const cnor_elf32_t *image, cnor_size_t index)
{
    cnor_size_t offset;
    if (!image || !image->bytes || image->table > image->size || index >= image->count ||
        !cnor_math_multiply_size(index, CNOR_ELF32_PROGRAM_BYTES, &offset) ||
        offset > image->size - image->table)
    {
        return CNOR_NULL;
    }
    return cnor_memory_view_read(image->bytes, image->size, image->table + offset,
                                 CNOR_ELF32_PROGRAM_BYTES);
}

cnor_bool_t
cnor_elf32_segment(const cnor_elf32_t *image, cnor_size_t index, cnor_elf32_segment_t *segment)
{
    const cnor_uint8_t *program = header(image, index);
    if (!program || !segment ||
        cnor_binary_read_le32(program + CNOR_ELF32_P_TYPE) != CNOR_ELF32_LOAD)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t flags = cnor_binary_read_le32(program + CNOR_ELF32_P_FLAGS);
    cnor_uint32_t align = cnor_binary_read_le32(program + CNOR_ELF32_P_ALIGN);
    cnor_elf32_segment_t decoded = {cnor_binary_read_le32(program + CNOR_ELF32_P_OFFSET),
                                    cnor_binary_read_le32(program + CNOR_ELF32_P_VADDR),
                                    cnor_binary_read_le32(program + CNOR_ELF32_P_FILESZ),
                                    cnor_binary_read_le32(program + CNOR_ELF32_P_MEMSZ),
                                    (flags & CNOR_ELF32_FLAG_WRITE) != 0,
                                    (flags & CNOR_ELF32_FLAG_EXECUTE) != 0};
    cnor_uint32_t allowed = CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_WRITE | CNOR_ELF32_FLAG_EXECUTE;
    if ((flags & ~allowed) || !(flags & CNOR_ELF32_FLAG_READ) ||
        (decoded.writable && decoded.executable) || !decoded.memory_bytes ||
        decoded.file_bytes > decoded.memory_bytes ||
        !cnor_math_range_u64(image->size, decoded.offset, decoded.file_bytes) ||
        (cnor_uint64_t)decoded.address + decoded.memory_bytes > CNOR_ELF32_ADDRESS_LIMIT ||
        (align > 1u && ((align & (align - 1u)) ||
                        (decoded.offset & (align - 1u)) != (decoded.address & (align - 1u)))))
    {
        return CNOR_FALSE;
    }
    *segment = decoded;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_elf32_open(cnor_elf32_t *image, const cnor_uint8_t *bytes, cnor_size_t size,
                cnor_uint16_t machine)
{
    if (!image || !bytes || size < CNOR_ELF32_HEADER_BYTES || !machine ||
        cnor_binary_read_le32(bytes) != CNOR_ELF32_MAGIC ||
        bytes[CNOR_ELF32_CLASS_OFFSET] != CNOR_ELF32_CLASS ||
        bytes[CNOR_ELF32_DATA_OFFSET] != CNOR_ELF32_LITTLE_ENDIAN ||
        bytes[CNOR_ELF32_IDENT_VERSION_OFFSET] != CNOR_ELF32_VERSION ||
        cnor_binary_read_le16(bytes + CNOR_ELF32_TYPE_OFFSET) != CNOR_ELF32_EXECUTABLE ||
        cnor_binary_read_le16(bytes + CNOR_ELF32_MACHINE_OFFSET) != machine ||
        cnor_binary_read_le32(bytes + CNOR_ELF32_VERSION_OFFSET) != CNOR_ELF32_VERSION ||
        cnor_binary_read_le16(bytes + CNOR_ELF32_HEADER_SIZE_OFFSET) != CNOR_ELF32_HEADER_BYTES ||
        cnor_binary_read_le16(bytes + CNOR_ELF32_PROGRAM_SIZE_OFFSET) != CNOR_ELF32_PROGRAM_BYTES)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t table = cnor_binary_read_le32(bytes + CNOR_ELF32_PROGRAM_OFFSET);
    cnor_uint16_t count = cnor_binary_read_le16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET);
    cnor_uint32_t entry = cnor_binary_read_le32(bytes + CNOR_ELF32_ENTRY_OFFSET);
    if (!entry || !count || count > CNOR_ELF32_MAX_PROGRAMS || table < CNOR_ELF32_HEADER_BYTES ||
        table > size || count > (size - table) / CNOR_ELF32_PROGRAM_BYTES)
    {
        return CNOR_FALSE;
    }
    cnor_elf32_t candidate = {bytes, size, entry, table, count};
    cnor_bool_t entry_valid = CNOR_FALSE;
    cnor_uint64_t previous_end = 0;
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (cnor_binary_read_le32(header(&candidate, i) + CNOR_ELF32_P_TYPE) == CNOR_ELF32_NULL)
        {
            continue;
        }
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&candidate, i, &segment) || segment.address < previous_end)
        {
            return CNOR_FALSE;
        }
        previous_end = (cnor_uint64_t)segment.address + segment.memory_bytes;
        if (segment.executable && entry >= segment.address &&
            (cnor_uint64_t)entry < (cnor_uint64_t)segment.address + segment.file_bytes)
        {
            entry_valid = CNOR_TRUE;
        }
    }
    if (!entry_valid)
    {
        return CNOR_FALSE;
    }
    *image = candidate;
    return CNOR_TRUE;
}
