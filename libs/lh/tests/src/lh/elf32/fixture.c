/**
 * @file
 * @brief Build explicit portable ELF32 byte records without host struct layout.
 */
#include <stdint.h>
#include "fixture.h"
#include <string.h>

void
lh_test_elf_write16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
}

void
lh_test_elf_write32(uint8_t *bytes, uint32_t value)
{
    lh_test_elf_write16(bytes, (uint16_t)value);
    lh_test_elf_write16(bytes + 2, (uint16_t)(value >> 16));
}

void
lh_test_elf_fixture(uint8_t *bytes)
{
    memset(bytes, 0, LH_TEST_ELF_BYTES);
    lh_test_elf_write32(bytes, LH_ELF32_MAGIC);
    bytes[LH_ELF32_CLASS_OFFSET] = LH_ELF32_CLASS;
    bytes[LH_ELF32_DATA_OFFSET] = LH_ELF32_LITTLE_ENDIAN;
    bytes[LH_ELF32_IDENT_VERSION_OFFSET] = LH_ELF32_VERSION;
    lh_test_elf_write16(bytes + LH_ELF32_TYPE_OFFSET, LH_ELF32_EXECUTABLE);
    lh_test_elf_write16(bytes + LH_ELF32_MACHINE_OFFSET, LH_ELF32_MACHINE_X86);
    lh_test_elf_write32(bytes + LH_ELF32_VERSION_OFFSET, LH_ELF32_VERSION);
    lh_test_elf_write32(bytes + LH_ELF32_ENTRY_OFFSET, LH_TEST_ELF_CODE);
    lh_test_elf_write32(bytes + LH_ELF32_PROGRAM_OFFSET, LH_ELF32_HEADER_BYTES);
    lh_test_elf_write16(bytes + LH_ELF32_HEADER_SIZE_OFFSET, LH_ELF32_HEADER_BYTES);
    lh_test_elf_write16(bytes + LH_ELF32_PROGRAM_SIZE_OFFSET, LH_ELF32_PROGRAM_BYTES);
    lh_test_elf_write16(bytes + LH_ELF32_PROGRAM_COUNT_OFFSET, 2);
    uint8_t *text = bytes + LH_ELF32_HEADER_BYTES;
    uint8_t *data = text + LH_ELF32_PROGRAM_BYTES;
    lh_test_elf_write32(text + LH_ELF32_P_TYPE, LH_ELF32_LOAD);
    lh_test_elf_write32(text + LH_ELF32_P_OFFSET, LH_TEST_ELF_CODE_OFFSET);
    lh_test_elf_write32(text + LH_ELF32_P_VADDR, LH_TEST_ELF_CODE);
    lh_test_elf_write32(text + LH_ELF32_P_FILESZ, 4);
    lh_test_elf_write32(text + LH_ELF32_P_MEMSZ, 16);
    lh_test_elf_write32(text + LH_ELF32_P_FLAGS, LH_ELF32_FLAG_READ | LH_ELF32_FLAG_EXECUTE);
    lh_test_elf_write32(text + LH_ELF32_P_ALIGN, 4096);
    lh_test_elf_write32(data + LH_ELF32_P_TYPE, LH_ELF32_LOAD);
    lh_test_elf_write32(data + LH_ELF32_P_OFFSET, LH_TEST_ELF_DATA_OFFSET);
    lh_test_elf_write32(data + LH_ELF32_P_VADDR, LH_TEST_ELF_DATA);
    lh_test_elf_write32(data + LH_ELF32_P_FILESZ, 4);
    lh_test_elf_write32(data + LH_ELF32_P_MEMSZ, 4104);
    lh_test_elf_write32(data + LH_ELF32_P_FLAGS, LH_ELF32_FLAG_READ | LH_ELF32_FLAG_WRITE);
    lh_test_elf_write32(data + LH_ELF32_P_ALIGN, 4096);
    lh_test_elf_write32(bytes + LH_TEST_ELF_CODE_OFFSET, 0x1234abcd);
    lh_test_elf_write32(bytes + LH_TEST_ELF_DATA_OFFSET, 0x5678ef90);
}
