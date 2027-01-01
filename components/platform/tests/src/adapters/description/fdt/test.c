/**
 * @file
 * @brief Hosted FDT structural validation and Versatile resource normalization tests.
 */
#include "tests/src/adapters/description/fdt/fixture.h"
#include "adapters/description/fdt/fdt.h"
#include "adapters/description/fdt/format.h"
#include "targets/arm/versatile/clock/normalize.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Store a big-endian test cell.
 * @param[out] p Writable four-byte cell.
 * @param[in] value Native value.
 */
static void
put32(lh_u8_t *p, lh_u32_t value)
{
    p[0] = (lh_u8_t)(value >> 24);
    p[1] = (lh_u8_t)(value >> 16);
    p[2] = (lh_u8_t)(value >> 8);
    p[3] = (lh_u8_t)value;
}

/**
 * @brief Execute the selected FDT test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t storage[1024];
    lh_u8_t *bytes = storage + 1;
    cnor_fdt_t tree;
    cnor_fdt_property_t p;
    lh_usize_t size = cnor_test_fdt_size;
    lh_test_require(test, size < sizeof(storage));
    memcpy(bytes, cnor_test_fdt, size);
    lh_test_require(test, cnor_fdt_open(&tree, bytes, size));
    lh_usize_t timer = cnor_fdt_child(&tree, tree.root, "timer@101e2000");
    lh_usize_t vic = cnor_fdt_child(&tree, tree.root, "interrupt-controller@10140000");
    lh_test_require(test, timer != SIZE_MAX && vic != SIZE_MAX);
    if (!strcmp(selected, "lookup"))
    {
        lh_u32_t cell;
        const char *names[2];
        lh_usize_t count = 0;
        lh_test_require(test, cnor_fdt_child(&tree, tree.root, "timer") == SIZE_MAX);
        lh_test_require(test, cnor_fdt_property(&tree, tree.root, "reg", &p) == CNOR_FDT_ABSENT);
        lh_test_require(test, cnor_fdt_property(&tree, timer, "reg", &p) == CNOR_FDT_FOUND);
        lh_test_require(test, cnor_fdt_cell(&p, 0, &cell) && cell == 0x101e2000);
        lh_test_require(test, cnor_fdt_cell(&p, 1, &cell) && cell == 0x20);
        lh_test_require(test, !cnor_fdt_cell(&p, 2, &cell) && cell == 0x20);
        lh_test_require(test, cnor_fdt_property(&tree, timer, "compatible", &p) == CNOR_FDT_FOUND);
        lh_test_require(test, cnor_fdt_strings(&p, names, 2, &count) && count == 1);
        lh_test_require(test, !strcmp(names[0], "arm,sp804"));
        lh_test_require(test, cnor_fdt_property(&tree, vic, "interrupt-controller", &p) ==
                                  CNOR_FDT_FOUND);
        lh_test_require(test, p.size == 0);
    }
    else if (!strcmp(selected, "truncation"))
    {
        for (lh_usize_t i = 0; i < size; ++i)
        {
            lh_test_require(test, !cnor_fdt_open(&tree, bytes, i));
        }
    }
    else if (!strcmp(selected, "header"))
    {
        bytes[0] = 0;
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + CNOR_FDT_VERSION_OFFSET, 16);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + CNOR_FDT_TOTAL_OFFSET, UINT32_MAX);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + CNOR_FDT_STRINGS_OFFSET, 40);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + CNOR_FDT_STRUCT_SIZE_OFFSET, UINT32_MAX);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
    }
    else if (!strcmp(selected, "reservation"))
    {
        lh_u8_t *reserve = bytes + CNOR_FDT_HEADER_SIZE;
        reserve[0] = 1;
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
    }
    else if (!strcmp(selected, "structure"))
    {
        lh_usize_t off = (lh_usize_t)(tree.structure - bytes);
        put32(bytes + off + tree.root, CNOR_FDT_END_NODE);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + off + tree.structure_size - CNOR_FDT_CELL_BYTES, CNOR_FDT_NOP);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        lh_test_require(test, cnor_fdt_property(&tree, timer, "reg", &p) == CNOR_FDT_FOUND);
        put32(bytes + (p.bytes - bytes) - 2u * CNOR_FDT_CELL_BYTES, UINT32_MAX);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        put32(bytes + (p.bytes - bytes) - CNOR_FDT_CELL_BYTES, UINT32_MAX);
        lh_test_require(test, !cnor_fdt_open(&tree, bytes, size));
    }
    else if (!strcmp(selected, "duplicate"))
    {
        cnor_fdt_property_t address, extent;
        lh_test_require(test, cnor_fdt_property(&tree, tree.root, "#address-cells", &address) ==
                                  CNOR_FDT_FOUND);
        lh_test_require(test, cnor_fdt_property(&tree, tree.root, "#size-cells", &extent) ==
                                  CNOR_FDT_FOUND);
        memcpy(bytes + (extent.bytes - bytes) - CNOR_FDT_CELL_BYTES,
               address.bytes - CNOR_FDT_CELL_BYTES, CNOR_FDT_CELL_BYTES);
        lh_test_require(test, cnor_fdt_open(&tree, bytes, size));
        lh_test_require(test, cnor_fdt_property(&tree, tree.root, "#address-cells", &p) ==
                                  CNOR_FDT_INVALID);
        cnor_versatile_timer_description_t description;
        lh_test_require(test, !cnor_versatile_timer_from_dtb(&description, bytes, size));
    }
    else if (!strcmp(selected, "mutations"))
    {
        for (lh_usize_t i = 0; i < size; ++i)
        {
            bytes[i] ^= 0xffu;
            if (cnor_fdt_open(&tree, bytes, size))
            {
                lh_usize_t child = cnor_fdt_child(&tree, tree.root, "timer@101e2000");
                if (child != SIZE_MAX)
                {
                    (void)cnor_fdt_property(&tree, child, "compatible", &p);
                }
                cnor_versatile_timer_description_t description;
                (void)cnor_versatile_timer_from_dtb(&description, bytes, size);
            }
            bytes[i] ^= 0xffu;
        }
    }
    else if (!strcmp(selected, "strings"))
    {
        const lh_u8_t good[] = {'a', 0, 'b', 0};
        const lh_u8_t unterminated[] = {'a', 'b'};
        const lh_u8_t empty[] = {0};
        const char *names[2];
        lh_usize_t count = 99;
        p = (cnor_fdt_property_t){good, sizeof(good)};
        lh_test_require(test, !cnor_fdt_strings(&p, names, 1, &count) && count == 99);
        lh_test_require(test, cnor_fdt_strings(&p, names, 2, &count) && count == 2);
        lh_test_require(test, !strcmp(names[0], "a") && !strcmp(names[1], "b"));
        p = (cnor_fdt_property_t){unterminated, sizeof(unterminated)};
        lh_test_require(test, !cnor_fdt_strings(&p, names, 2, &count));
        p = (cnor_fdt_property_t){empty, sizeof(empty)};
        lh_test_require(test, !cnor_fdt_strings(&p, names, 2, &count));
    }
    else if (!strcmp(selected, "normalize"))
    {
        cnor_versatile_timer_description_t description;
        lh_test_require(test, cnor_versatile_timer_from_dtb(&description, bytes, size));
        lh_test_require(test, description.device.resource_count == 3 &&
                                  description.device.compatible_count == 1);
        lh_test_require(test, !strcmp(description.device.compatible[0], "arm,sp804"));
        lh_test_require(test, description.resources[0].value.range.base == 0x101e2000 &&
                                  description.resources[0].value.range.size == 0x20);
        lh_test_require(test, description.resources[1].value.irq.line == 4);
        lh_test_require(test, description.resources[2].value.clock_hz == 1000000);
        lh_test_require(test,
                        cnor_fdt_property(&tree, timer, "clock-frequency", &p) == CNOR_FDT_FOUND);
        put32(bytes + (p.bytes - bytes), 2000000);
        lh_test_require(test, cnor_versatile_timer_from_dtb(&description, bytes, size));
        lh_test_require(test, description.resources[2].value.clock_hz == 2000000);
    }
    else if (!strcmp(selected, "unsupported"))
    {
        cnor_versatile_timer_description_t description;
        lh_test_require(test,
                        cnor_fdt_property(&tree, timer, "interrupt-parent", &p) == CNOR_FDT_FOUND);
        put32(bytes + (p.bytes - bytes), 999);
        lh_test_require(test, !cnor_versatile_timer_from_dtb(&description, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        lh_test_require(test, cnor_fdt_property(&tree, tree.root, "#address-cells", &p) ==
                                  CNOR_FDT_FOUND);
        put32(bytes + (p.bytes - bytes), 2);
        lh_test_require(test, !cnor_versatile_timer_from_dtb(&description, bytes, size));
        memcpy(bytes, cnor_test_fdt, size);
        lh_test_require(test, cnor_fdt_property(&tree, timer, "status", &p) == CNOR_FDT_FOUND);
        memcpy(bytes + (p.bytes - bytes), "fail", 5);
        lh_test_require(test, !cnor_versatile_timer_from_dtb(&description, bytes, size));
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fdt", "lookup", run_case),
    lh_test_entry_initializer("fdt", "truncation", run_case),
    lh_test_entry_initializer("fdt", "header", run_case),
    lh_test_entry_initializer("fdt", "reservation", run_case),
    lh_test_entry_initializer("fdt", "structure", run_case),
    lh_test_entry_initializer("fdt", "duplicate", run_case),
    lh_test_entry_initializer("fdt", "mutations", run_case),
    lh_test_entry_initializer("fdt", "strings", run_case),
    lh_test_entry_initializer("fdt", "normalize", run_case),
    lh_test_entry_initializer("fdt", "unsupported", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
