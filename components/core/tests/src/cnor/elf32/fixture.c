/**
 * @file
 * @brief Build explicit portable ELF32 byte records without host struct layout.
 */
#include <stdint.h>
#include "fixture.h"
#include <string.h>

void
cnor_test_elf_write16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
}

void
cnor_test_elf_write32(uint8_t *bytes, uint32_t value)
{
    cnor_test_elf_write16(bytes, (uint16_t)value);
    cnor_test_elf_write16(bytes + 2, (uint16_t)(value >> 16));
}

void
cnor_test_elf_fixture(uint8_t *bytes)
{
    memset(bytes, 0, CNOR_TEST_ELF_BYTES);
    cnor_test_elf_write32(bytes, CNOR_ELF32_MAGIC);
    bytes[CNOR_ELF32_CLASS_OFFSET] = CNOR_ELF32_CLASS;
    bytes[CNOR_ELF32_DATA_OFFSET] = CNOR_ELF32_LITTLE_ENDIAN;
    bytes[CNOR_ELF32_IDENT_VERSION_OFFSET] = CNOR_ELF32_VERSION;
    cnor_test_elf_write16(bytes + CNOR_ELF32_TYPE_OFFSET, CNOR_ELF32_EXECUTABLE);
    cnor_test_elf_write16(bytes + CNOR_ELF32_MACHINE_OFFSET, CNOR_ELF32_MACHINE_X86);
    cnor_test_elf_write32(bytes + CNOR_ELF32_VERSION_OFFSET, CNOR_ELF32_VERSION);
    cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE);
    cnor_test_elf_write32(bytes + CNOR_ELF32_PROGRAM_OFFSET, CNOR_ELF32_HEADER_BYTES);
    cnor_test_elf_write16(bytes + CNOR_ELF32_HEADER_SIZE_OFFSET, CNOR_ELF32_HEADER_BYTES);
    cnor_test_elf_write16(bytes + CNOR_ELF32_PROGRAM_SIZE_OFFSET, CNOR_ELF32_PROGRAM_BYTES);
    cnor_test_elf_write16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET, 2);
    uint8_t *text = bytes + CNOR_ELF32_HEADER_BYTES;
    uint8_t *data = text + CNOR_ELF32_PROGRAM_BYTES;
    cnor_test_elf_write32(text + CNOR_ELF32_P_TYPE, CNOR_ELF32_LOAD);
    cnor_test_elf_write32(text + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_CODE_OFFSET);
    cnor_test_elf_write32(text + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE);
    cnor_test_elf_write32(text + CNOR_ELF32_P_FILESZ, 4);
    cnor_test_elf_write32(text + CNOR_ELF32_P_MEMSZ, 16);
    cnor_test_elf_write32(text + CNOR_ELF32_P_FLAGS,
                          CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_EXECUTE);
    cnor_test_elf_write32(text + CNOR_ELF32_P_ALIGN, 4096);
    cnor_test_elf_write32(data + CNOR_ELF32_P_TYPE, CNOR_ELF32_LOAD);
    cnor_test_elf_write32(data + CNOR_ELF32_P_OFFSET, CNOR_TEST_ELF_DATA_OFFSET);
    cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_DATA);
    cnor_test_elf_write32(data + CNOR_ELF32_P_FILESZ, 4);
    cnor_test_elf_write32(data + CNOR_ELF32_P_MEMSZ, 4104);
    cnor_test_elf_write32(data + CNOR_ELF32_P_FLAGS, CNOR_ELF32_FLAG_READ | CNOR_ELF32_FLAG_WRITE);
    cnor_test_elf_write32(data + CNOR_ELF32_P_ALIGN, 4096);
    cnor_test_elf_write32(bytes + CNOR_TEST_ELF_CODE_OFFSET, 0x1234abcd);
    cnor_test_elf_write32(bytes + CNOR_TEST_ELF_DATA_OFFSET, 0x5678ef90);
}
