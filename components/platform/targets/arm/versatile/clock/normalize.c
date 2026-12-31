/**
 * @file
 * @brief Normalize the supported direct-root board timer from a compiled DTB.
 */
#include "targets/arm/versatile/clock/normalize.h"
#include "targets/arm/versatile/layout.h"
#include "adapters/description/fdt/fdt.h"
#include "adapters/description/fdt/format.h"
#include "cnor/dev.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"

/**
 * @brief Read an exact single-cell property.
 * @param[in] tree Validated view.
 * @param[in] node Valid node offset.
 * @param[in] name Property name.
 * @param[out] value Writable decoded cell.
 * @return true when the property has exactly one cell.
 */
static lh_bool_t
one_cell(const cnor_fdt_t *tree, lh_usize_t node, const char *name, lh_u32_t *value)
{
    cnor_fdt_property_t p;
    return cnor_fdt_property(tree, node, name, &p) == CNOR_FDT_FOUND &&
           p.size == CNOR_FDT_CELL_BYTES && cnor_fdt_cell(&p, 0, value);
}

/**
 * @brief Decode a single direct-root address and size tuple.
 * @param[in] tree Validated tree view with one-cell root address and size.
 * @param[in] node Valid node offset.
 * @param[out] range Writable decoded range.
 * @return true when exactly one tuple is supplied.
 */
static lh_bool_t
range(const cnor_fdt_t *tree, lh_usize_t node, cnor_dev_resource_range_t *range)
{
    cnor_fdt_property_t p;
    lh_u32_t base, size;
    if (cnor_fdt_property(tree, node, "reg", &p) != CNOR_FDT_FOUND ||
        p.size != 2u * CNOR_FDT_CELL_BYTES || !cnor_fdt_cell(&p, 0, &base) ||
        !cnor_fdt_cell(&p, 1, &size) || !size)
    {
        return lh_bool_false;
    }
    range->base = base;
    range->size = size;
    return lh_bool_true;
}

/**
 * @brief Accept absent or explicitly enabled status.
 * @param[in] tree Validated tree view.
 * @param[in] node Valid node offset.
 * @return true when the node is available.
 */
static lh_bool_t
available(const cnor_fdt_t *tree, lh_usize_t node)
{
    cnor_fdt_property_t p;
    const char *status;
    lh_usize_t count;
    cnor_fdt_result_t result = cnor_fdt_property(tree, node, "status", &p);
    return result == CNOR_FDT_ABSENT ||
           (result == CNOR_FDT_FOUND && cnor_fdt_strings(&p, &status, 1, &count) &&
            lh_str_ptr_equals(status, "okay", lh_bool_false));
}

lh_bool_t
cnor_versatile_timer_from_dtb(cnor_versatile_timer_description_t *description, const void *bytes,
                              lh_usize_t size)
{
    cnor_fdt_t tree;
    if (!description || !cnor_fdt_open(&tree, bytes, size))
    {
        return lh_bool_false;
    }
    lh_usize_t timer = cnor_fdt_child(&tree, tree.root, "timer@101e2000");
    lh_usize_t vic = cnor_fdt_child(&tree, tree.root, "interrupt-controller@10140000");
    lh_u32_t address_cells, size_cells, interrupt_cells, parent, phandle, irq, hz;
    cnor_fdt_property_t prop;
    cnor_dev_resource_range_t registers, controller;
    const char *vic_compatible[CNOR_VERSATILE_TIMER_COMPATIBLES];
    lh_usize_t vic_count, count;
    if (timer == LH_USIZE_T_MAX || vic == LH_USIZE_T_MAX || !available(&tree, timer) ||
        !available(&tree, vic) || !one_cell(&tree, tree.root, "#address-cells", &address_cells) ||
        address_cells != 1u || !one_cell(&tree, tree.root, "#size-cells", &size_cells) ||
        size_cells != 1u || !range(&tree, timer, &registers) || !range(&tree, vic, &controller) ||
        controller.base != CNOR_VERSATILE_VIC_BASE ||
        cnor_fdt_property(&tree, vic, "compatible", &prop) != CNOR_FDT_FOUND ||
        !cnor_fdt_strings(&prop, vic_compatible, CNOR_VERSATILE_TIMER_COMPATIBLES, &vic_count) ||
        !lh_str_ptr_equals(vic_compatible[0], "arm,pl190", lh_bool_false) ||
        cnor_fdt_property(&tree, vic, "interrupt-controller", &prop) != CNOR_FDT_FOUND ||
        prop.size || !one_cell(&tree, vic, "#interrupt-cells", &interrupt_cells) ||
        interrupt_cells != 1u || !one_cell(&tree, vic, "phandle", &phandle) || !phandle ||
        phandle == LH_U32_T_MAX ||
        cnor_fdt_property(&tree, timer, "interrupts-extended", &prop) != CNOR_FDT_ABSENT ||
        cnor_fdt_property(&tree, timer, "clocks", &prop) != CNOR_FDT_ABSENT ||
        !one_cell(&tree, timer, "interrupt-parent", &parent) || parent != phandle ||
        !one_cell(&tree, timer, "interrupts", &irq) ||
        !one_cell(&tree, timer, "clock-frequency", &hz) || !hz ||
        cnor_fdt_property(&tree, timer, "compatible", &prop) != CNOR_FDT_FOUND ||
        !cnor_fdt_strings(&prop, description->compatible, CNOR_VERSATILE_TIMER_COMPATIBLES, &count))
    {
        return lh_bool_false;
    }
    /* Translate the resolved PL190 node to the board-owned controller domain. */
    description->resources[0] =
        (cnor_dev_resource_t){"registers", CNOR_DEV_RESOURCE_MMIO, {.range = registers}};
    description->resources[1] = (cnor_dev_resource_t){
        "interrupt", CNOR_DEV_RESOURCE_IRQ, {.irq = {CNOR_VERSATILE_VIC_DOMAIN, irq}}};
    description->resources[2] =
        (cnor_dev_resource_t){"input", CNOR_DEV_RESOURCE_CLOCK, {.clock_hz = hz}};
    description->device = (cnor_dev_t){CNOR_VERSATILE_TIMER_DEVICE, description->compatible, count,
                                       description->resources, CNOR_VERSATILE_TIMER_RESOURCES};
    return cnor_dev_validate(&description->device);
}
