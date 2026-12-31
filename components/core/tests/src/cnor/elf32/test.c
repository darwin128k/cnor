/**
 * @file
 * @brief Static ELF parser bounds, permission and entry validation.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/elf32.h"
#include "fixture.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Return failure at the assertion site.
 * @param[in] condition Assertion expression.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Execute the selected ELF parser test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t bytes[CNOR_TEST_ELF_BYTES];
    cnor_test_elf_fixture(bytes);
    cnor_elf32_t elf;
    uint8_t *text = bytes + CNOR_ELF32_HEADER_BYTES;
    uint8_t *data = text + CNOR_ELF32_PROGRAM_BYTES;
    if (!strcmp(argv[1], "valid"))
    {
        cnor_elf32_segment_t segment;
        CHECK(cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_X86));
        CHECK(elf.entry == CNOR_TEST_ELF_CODE && elf.count == 2);
        CHECK(cnor_elf32_segment(&elf, 0, &segment) && segment.executable && !segment.writable);
        CHECK(cnor_elf32_segment(&elf, 1, &segment) && !segment.executable && segment.writable &&
              segment.memory_bytes == 4104 && segment.file_bytes == 4);
        CHECK(!cnor_elf32_segment(&elf, 2, &segment));
        CHECK(!cnor_elf32_segment(NULL, 0, &segment));
        return 0;
    }
    else if (!strcmp(argv[1], "truncated"))
    {
        CHECK(!cnor_elf32_open(&elf, bytes, 51, CNOR_ELF32_MACHINE_X86));
        CHECK(!cnor_elf32_open(&elf, bytes, CNOR_ELF32_HEADER_BYTES + 32, CNOR_ELF32_MACHINE_X86));
        CHECK(!cnor_elf32_open(&elf, bytes, CNOR_TEST_ELF_DATA_OFFSET + 3, CNOR_ELF32_MACHINE_X86));
        return 0;
    }
    else if (!strcmp(argv[1], "machine"))
    {
        CHECK(!cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_ARM));
        return 0;
    }
    else if (!strcmp(argv[1], "magic"))
    {
        bytes[0] = 0;
    }
    else if (!strcmp(argv[1], "encoding"))
    {
        bytes[CNOR_ELF32_DATA_OFFSET] = 2;
    }
    else if (!strcmp(argv[1], "class"))
    {
        bytes[CNOR_ELF32_CLASS_OFFSET] = 2;
    }
    else if (!strcmp(argv[1], "table"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_PROGRAM_OFFSET, UINT32_MAX);
    }
    else if (!strcmp(argv[1], "count"))
    {
        cnor_test_elf_write16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET, UINT16_MAX);
    }
    else if (!strcmp(argv[1], "sizes"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_MEMSZ, 3);
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, 0xfffff000);
    }
    else if (!strcmp(argv[1], "writable_exec"))
    {
        cnor_test_elf_write32(text + CNOR_ELF32_P_FLAGS, 7);
    }
    else if (!strcmp(argv[1], "alignment"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_ALIGN, 3);
    }
    else if (!strcmp(argv[1], "congruence"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_DATA + 4);
    }
    else if (!strcmp(argv[1], "entry"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 4);
    }
    else if (!strcmp(argv[1], "overlap"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE);
    }
    else if (!strcmp(argv[1], "unsupported"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_TYPE, 2);
    }
    else
    {
        return 2;
    }
    elf.entry = 123;
    CHECK(!cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_X86));
    CHECK(elf.entry == 123);
    return 0;
}
