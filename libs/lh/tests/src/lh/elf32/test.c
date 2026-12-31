/**
 * @file
 * @brief Static ELF parser bounds, permission and entry validation.
 */
#include <stdint.h>
#include <stddef.h>
#include "lh/elf32.h"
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
    uint8_t bytes[LH_TEST_ELF_BYTES];
    lh_test_elf_fixture(bytes);
    lh_elf32_t elf;
    uint8_t *text = bytes + LH_ELF32_HEADER_BYTES;
    uint8_t *data = text + LH_ELF32_PROGRAM_BYTES;
    if (!strcmp(argv[1], "valid"))
    {
        lh_elf32_segment_t segment;
        CHECK(lh_elf32_open(&elf, bytes, sizeof(bytes), LH_ELF32_MACHINE_X86));
        CHECK(elf.entry == LH_TEST_ELF_CODE && elf.count == 2);
        CHECK(lh_elf32_segment(&elf, 0, &segment) && segment.executable && !segment.writable);
        CHECK(lh_elf32_segment(&elf, 1, &segment) && !segment.executable && segment.writable &&
              segment.memory_bytes == 4104 && segment.file_bytes == 4);
        CHECK(!lh_elf32_segment(&elf, 2, &segment));
        CHECK(!lh_elf32_segment(NULL, 0, &segment));
        return 0;
    }
    else if (!strcmp(argv[1], "truncated"))
    {
        CHECK(!lh_elf32_open(&elf, bytes, 51, LH_ELF32_MACHINE_X86));
        CHECK(!lh_elf32_open(&elf, bytes, LH_ELF32_HEADER_BYTES + 32, LH_ELF32_MACHINE_X86));
        CHECK(!lh_elf32_open(&elf, bytes, LH_TEST_ELF_DATA_OFFSET + 3, LH_ELF32_MACHINE_X86));
        return 0;
    }
    else if (!strcmp(argv[1], "machine"))
    {
        CHECK(!lh_elf32_open(&elf, bytes, sizeof(bytes), LH_ELF32_MACHINE_ARM));
        return 0;
    }
    else if (!strcmp(argv[1], "magic"))
    {
        bytes[0] = 0;
    }
    else if (!strcmp(argv[1], "encoding"))
    {
        bytes[LH_ELF32_DATA_OFFSET] = 2;
    }
    else if (!strcmp(argv[1], "class"))
    {
        bytes[LH_ELF32_CLASS_OFFSET] = 2;
    }
    else if (!strcmp(argv[1], "table"))
    {
        lh_test_elf_write32(bytes + LH_ELF32_PROGRAM_OFFSET, UINT32_MAX);
    }
    else if (!strcmp(argv[1], "count"))
    {
        lh_test_elf_write16(bytes + LH_ELF32_PROGRAM_COUNT_OFFSET, UINT16_MAX);
    }
    else if (!strcmp(argv[1], "sizes"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_MEMSZ, 3);
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_VADDR, 0xfffff000);
    }
    else if (!strcmp(argv[1], "writable_exec"))
    {
        lh_test_elf_write32(text + LH_ELF32_P_FLAGS, 7);
    }
    else if (!strcmp(argv[1], "alignment"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_ALIGN, 3);
    }
    else if (!strcmp(argv[1], "congruence"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_VADDR, LH_TEST_ELF_DATA + 4);
    }
    else if (!strcmp(argv[1], "entry"))
    {
        lh_test_elf_write32(bytes + LH_ELF32_ENTRY_OFFSET, LH_TEST_ELF_CODE + 4);
    }
    else if (!strcmp(argv[1], "overlap"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_VADDR, LH_TEST_ELF_CODE);
    }
    else if (!strcmp(argv[1], "unsupported"))
    {
        lh_test_elf_write32(data + LH_ELF32_P_TYPE, 2);
    }
    else
    {
        return 2;
    }
    elf.entry = 123;
    CHECK(!lh_elf32_open(&elf, bytes, sizeof(bytes), LH_ELF32_MACHINE_X86));
    CHECK(elf.entry == 123);
    return 0;
}
