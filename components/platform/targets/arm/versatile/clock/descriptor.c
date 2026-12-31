/**
 * @file
 * @brief Static board data used instead of a runtime hardware-description parser.
 */
#include "targets/arm/versatile/clock/descriptor.h"
#include "targets/arm/versatile/layout.h"
#include "cnor/types/boolean.h"

/**
 * @brief Most specific timer compatibility.
 */
static const char *const compatible[] = {"arm,sp804"};

/**
 * @brief Physical range, controller-relative interrupt and input frequency.
 */
static const cnor_resource_t resources[] = {
    {"registers",
     CNOR_RESOURCE_MMIO,
     {.range = {CNOR_VERSATILE_TIMER_BASE, CNOR_VERSATILE_TIMER_EXTENT}}},
    {"interrupt",
     CNOR_RESOURCE_IRQ,
     {.irq = {CNOR_VERSATILE_VIC_DOMAIN, CNOR_VERSATILE_TIMER_SOURCE}}},
    {"input", CNOR_RESOURCE_CLOCK, {.clock_hz = CNOR_VERSATILE_TIMER_INPUT}},
};

/**
 * @brief Immutable static resource description.
 */
static const cnor_device_t device = {
    CNOR_VERSATILE_TIMER_DEVICE,
    compatible,
    sizeof(compatible) / sizeof(compatible[0]),
    resources,
    sizeof(resources) / sizeof(resources[0]),
};

cnor_bool_t
cnor_versatile_timer_description(cnor_versatile_timer_description_t *description)
{
    if (!description)
    {
        return CNOR_FALSE;
    }
    description->device = device;
    return CNOR_TRUE;
}
