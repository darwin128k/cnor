/**
 * @file
 * @brief Decode bounded little-endian ELF32 records without native struct casts.
 */
#include "cnor/elf32.h"
#include "cnor/elf32/layout.h"

/**
 * @brief Decode one little-endian halfword from validated bytes.
 * @param[in] bytes Two readable bytes.
 * @return Host-order unsigned value.
 */
static uint16_t
read16(const uint8_t *bytes)
{
    return (uint16_t)bytes[0] | (uint16_t)((uint16_t)bytes[1] << 8);
}

/**
 * @brief Decode one little-endian word from validated bytes.
 * @param[in] bytes Four readable bytes.
 * @return Host-order unsigned value.
 */
static uint32_t
read32(const uint8_t *bytes)
{
    return (uint32_t)read16(bytes) | ((uint32_t)read16(bytes + 2) << 16);
}

/**
 * @brief Find one full bounded program header.
 * @param[in] image File view.
 * @param[in] index Original program table index.
 * @return Borrowed header bytes or NULL for invalid bounds.
 */
static const uint8_t *
header(const cnor_elf32_t *image, size_t index)
{
    if (!image || !image->bytes || image->table > image->size || index >= image->count ||
        index >= (image->size - image->table) / CNOR_ELF32_PROGRAM_BYTES)
    {
        return NULL;
    }
    return image->bytes + image->table + index * CNOR_ELF32_PROGRAM_BYTES;
}

bool
cnor_elf32_segment(const cnor_elf32_t *image, size_t index, cnor_elf32_segment_t *segment)
{
    const uint8_t *program = header(image, index);
    if (!program || !segment || read32(program + CNOR_ELF32_P_TYPE) != CNOR_ELF32_LOAD)
    {
        return false;
    }
    uint32_t flags = read32(program + CNOR_ELF32_P_FLAGS);
    uint32_t align = read32(program + CNOR_ELF32_P_ALIGN);
    cnor_elf32_segment_t decoded = {
        read32(program + CNOR_ELF32_P_OFFSET), read32(program + CNOR_ELF32_P_VADDR),
        read32(program + CNOR_ELF32_P_FILESZ), read32(program + CNOR_ELF32_P_MEMSZ),
        (flags & CNOR_ELF32_FLAG_WRITE) != 0,  (flags & CNOR_ELF32_FLAG_EXECUTE) != 0};
    uint32_t allowed = CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_WRITE | CNOR_ELF32_FLAG_EXECUTE;
    if ((flags & ~allowed) || !(flags & CNOR_ELF32_FLAG_READ) ||
        (decoded.writable && decoded.executable) || !decoded.memory_bytes ||
        decoded.file_bytes > decoded.memory_bytes || decoded.offset > image->size ||
        decoded.file_bytes > image->size - decoded.offset ||
        (uint64_t)decoded.address + decoded.memory_bytes > CNOR_ELF32_ADDRESS_LIMIT ||
        (align > 1u && ((align & (align - 1u)) ||
                        (decoded.offset & (align - 1u)) != (decoded.address & (align - 1u)))))
    {
        return false;
    }
    *segment = decoded;
    return true;
}

bool
cnor_elf32_open(cnor_elf32_t *image, const uint8_t *bytes, size_t size, uint16_t machine)
{
    if (!image || !bytes || size < CNOR_ELF32_HEADER_BYTES || !machine ||
        read32(bytes) != CNOR_ELF32_MAGIC || bytes[CNOR_ELF32_CLASS_OFFSET] != CNOR_ELF32_CLASS ||
        bytes[CNOR_ELF32_DATA_OFFSET] != CNOR_ELF32_LITTLE_ENDIAN ||
        bytes[CNOR_ELF32_IDENT_VERSION_OFFSET] != CNOR_ELF32_VERSION ||
        read16(bytes + CNOR_ELF32_TYPE_OFFSET) != CNOR_ELF32_EXECUTABLE ||
        read16(bytes + CNOR_ELF32_MACHINE_OFFSET) != machine ||
        read32(bytes + CNOR_ELF32_VERSION_OFFSET) != CNOR_ELF32_VERSION ||
        read16(bytes + CNOR_ELF32_HEADER_SIZE_OFFSET) != CNOR_ELF32_HEADER_BYTES ||
        read16(bytes + CNOR_ELF32_PROGRAM_SIZE_OFFSET) != CNOR_ELF32_PROGRAM_BYTES)
    {
        return false;
    }
    uint32_t table = read32(bytes + CNOR_ELF32_PROGRAM_OFFSET);
    uint16_t count = read16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET);
    uint32_t entry = read32(bytes + CNOR_ELF32_ENTRY_OFFSET);
    if (!entry || !count || count > CNOR_ELF32_MAX_PROGRAMS || table < CNOR_ELF32_HEADER_BYTES ||
        table > size || count > (size - table) / CNOR_ELF32_PROGRAM_BYTES)
    {
        return false;
    }
    cnor_elf32_t candidate = {bytes, size, entry, table, count};
    bool entry_valid = false;
    uint64_t previous_end = 0;
    for (size_t i = 0; i < count; ++i)
    {
        if (read32(header(&candidate, i) + CNOR_ELF32_P_TYPE) == CNOR_ELF32_NULL)
        {
            continue;
        }
        cnor_elf32_segment_t segment;
        if (!cnor_elf32_segment(&candidate, i, &segment) || segment.address < previous_end)
        {
            return false;
        }
        previous_end = (uint64_t)segment.address + segment.memory_bytes;
        if (segment.executable && entry >= segment.address &&
            (uint64_t)entry < (uint64_t)segment.address + segment.file_bytes)
        {
            entry_valid = true;
        }
    }
    if (!entry_valid)
    {
        return false;
    }
    *image = candidate;
    return true;
}
