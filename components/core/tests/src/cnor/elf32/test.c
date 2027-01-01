/**
 * @file
 * @brief Static ELF parser bounds, permission and entry validation.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/elf32.h"
#include "fixture.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Execute the selected ELF parser test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t bytes[CNOR_TEST_ELF_BYTES];
    cnor_test_elf_fixture(bytes);
    cnor_elf32_t elf;
    lh_u8_t *text = bytes + CNOR_ELF32_HEADER_BYTES;
    lh_u8_t *data = text + CNOR_ELF32_PROGRAM_BYTES;
    if (!strcmp(selected, "valid"))
    {
        cnor_elf32_segment_t segment;
        lh_test_require(test, cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_X86));
        lh_test_require(test, elf.entry == CNOR_TEST_ELF_CODE && elf.count == 2);
        lh_test_require(test, cnor_elf32_segment(&elf, 0, &segment) && segment.executable &&
                                  !segment.writable);
        lh_test_require(test, cnor_elf32_segment(&elf, 1, &segment) && !segment.executable &&
                                  segment.writable && segment.memory_bytes == 4104 &&
                                  segment.file_bytes == 4);
        lh_test_require(test, !cnor_elf32_segment(&elf, 2, &segment));
        lh_test_require(test, !cnor_elf32_segment(NULL, 0, &segment));
        return;
    }
    else if (!strcmp(selected, "truncated"))
    {
        lh_test_require(test, !cnor_elf32_open(&elf, bytes, 51, CNOR_ELF32_MACHINE_X86));
        lh_test_require(test, !cnor_elf32_open(&elf, bytes, CNOR_ELF32_HEADER_BYTES + 32,
                                               CNOR_ELF32_MACHINE_X86));
        lh_test_require(test, !cnor_elf32_open(&elf, bytes, CNOR_TEST_ELF_DATA_OFFSET + 3,
                                               CNOR_ELF32_MACHINE_X86));
        return;
    }
    else if (!strcmp(selected, "machine"))
    {
        lh_test_require(test, !cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_ARM));
        return;
    }
    else if (!strcmp(selected, "magic"))
    {
        bytes[0] = 0;
    }
    else if (!strcmp(selected, "encoding"))
    {
        bytes[CNOR_ELF32_DATA_OFFSET] = 2;
    }
    else if (!strcmp(selected, "class"))
    {
        bytes[CNOR_ELF32_CLASS_OFFSET] = 2;
    }
    else if (!strcmp(selected, "table"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_PROGRAM_OFFSET, UINT32_MAX);
    }
    else if (!strcmp(selected, "count"))
    {
        cnor_test_elf_write16(bytes + CNOR_ELF32_PROGRAM_COUNT_OFFSET, UINT16_MAX);
    }
    else if (!strcmp(selected, "sizes"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_MEMSZ, 3);
    }
    else if (!strcmp(selected, "overflow"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, 0xfffff000);
    }
    else if (!strcmp(selected, "writable_exec"))
    {
        cnor_test_elf_write32(text + CNOR_ELF32_P_FLAGS, 7);
    }
    else if (!strcmp(selected, "alignment"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_ALIGN, 3);
    }
    else if (!strcmp(selected, "congruence"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_DATA + 4);
    }
    else if (!strcmp(selected, "entry"))
    {
        cnor_test_elf_write32(bytes + CNOR_ELF32_ENTRY_OFFSET, CNOR_TEST_ELF_CODE + 4);
    }
    else if (!strcmp(selected, "overlap"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_VADDR, CNOR_TEST_ELF_CODE);
    }
    else if (!strcmp(selected, "unsupported"))
    {
        cnor_test_elf_write32(data + CNOR_ELF32_P_TYPE, 2);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    elf.entry = 123;
    lh_test_require(test, !cnor_elf32_open(&elf, bytes, sizeof(bytes), CNOR_ELF32_MACHINE_X86));
    lh_test_require(test, elf.entry == 123);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("elf32", "valid", run_case),
    lh_test_entry_initializer("elf32", "truncated", run_case),
    lh_test_entry_initializer("elf32", "machine", run_case),
    lh_test_entry_initializer("elf32", "magic", run_case),
    lh_test_entry_initializer("elf32", "encoding", run_case),
    lh_test_entry_initializer("elf32", "class", run_case),
    lh_test_entry_initializer("elf32", "table", run_case),
    lh_test_entry_initializer("elf32", "count", run_case),
    lh_test_entry_initializer("elf32", "sizes", run_case),
    lh_test_entry_initializer("elf32", "overflow", run_case),
    lh_test_entry_initializer("elf32", "writable_exec", run_case),
    lh_test_entry_initializer("elf32", "alignment", run_case),
    lh_test_entry_initializer("elf32", "congruence", run_case),
    lh_test_entry_initializer("elf32", "entry", run_case),
    lh_test_entry_initializer("elf32", "overlap", run_case),
    lh_test_entry_initializer("elf32", "unsupported", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
