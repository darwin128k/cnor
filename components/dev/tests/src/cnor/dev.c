/**
 * @file
 * @brief Device resource validation and deterministic driver binding tests.
 */
#include "cnor/dev.h"
#include "cnor/dev/binding.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Instrumented per-instance driver context.
 */
struct fixture
{
    /**
     * @brief Number of specific-driver activation attempts.
     */
    unsigned specific;
    /**
     * @brief Number of generic-driver activation attempts.
     */
    unsigned generic;
    /**
     * @brief Number of teardown attempts.
     */
    unsigned removed;
    /**
     * @brief Force activation to fail.
     */
    lh_bool_t fail_probe;
    /**
     * @brief Force teardown to fail.
     */
    lh_bool_t fail_remove;
    /**
     * @brief Optional binding to test recursive operation rejection.
     */
    cnor_dev_binding_t *recursive;
};
/**
 * @brief Alias for test driver context.
 */
typedef struct fixture fixture_t;

/**
 * @brief Probe the preferred device and validate its resources.
 * @param[in,out] context Instrumented driver state.
 * @param[in] device Validated device description.
 * @return true for expected register, IRQ and clock data unless failure requested.
 */
static lh_bool_t
specific_probe(void *context, const cnor_dev_t *device)
{
    fixture_t *fixture = context;
    ++fixture->specific;
    if (fixture->recursive && cnor_dev_unbind(fixture->recursive) != CNOR_DEV_BINDING_BUSY)
    {
        return false;
    }
    const cnor_dev_resource_t *reg = cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_MMIO, "regs");
    const cnor_dev_resource_t *irq = cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_IRQ, "irq");
    const cnor_dev_resource_t *clock =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_CLOCK, "clock");
    return !fixture->fail_probe && reg && irq && clock && reg->value.range.base == 0x1000 &&
           irq->value.irq.controller == 5 && irq->value.irq.line == 0 &&
           clock->value.clock_hz == 1000000;
}

/**
 * @brief Probe a generic compatible device.
 * @param[in,out] context Instrumented driver state.
 * @param[in] device Validated device description.
 * @return true unless a failure was requested.
 */
static lh_bool_t
generic_probe(void *context, const cnor_dev_t *device)
{
    fixture_t *fixture = context;
    ++fixture->generic;
    return device && !fixture->fail_probe;
}

/**
 * @brief Record and optionally fail teardown.
 * @param[in,out] context Instrumented driver state.
 * @return true on successful teardown.
 */
static lh_bool_t
remove_device(void *context)
{
    fixture_t *fixture = context;
    ++fixture->removed;
    return !fixture->fail_remove &&
           (!fixture->recursive || cnor_dev_unbind(fixture->recursive) == CNOR_DEV_BINDING_BUSY);
}

/**
 * @brief Execute the selected resource and driver lifecycle test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    const char *compatible[] = {"test,specific", "test,generic"};
    cnor_dev_resource_t resources[] = {
        {"regs", CNOR_DEV_RESOURCE_MMIO, {.range = {0x1000, 0x100}}},
        {"irq", CNOR_DEV_RESOURCE_IRQ, {.irq = {5, 0}}},
        {"clock", CNOR_DEV_RESOURCE_CLOCK, {.clock_hz = 1000000}},
        {"regs", CNOR_DEV_RESOURCE_IOPORT, {.range = {0, 8}}},
    };
    cnor_dev_t device = {1, compatible, 2, resources, 4};
    cnor_dev_driver_t specific = {"test,specific", specific_probe, remove_device};
    cnor_dev_driver_t generic = {"test,generic", generic_probe, remove_device};
    cnor_dev_driver_t unrelated = {"test,spec", generic_probe, remove_device};
    const cnor_dev_driver_t *drivers[] = {&generic, &specific, &unrelated};
    cnor_dev_binding_t binding = {0};
    fixture_t fixture = {0};
    lh_test_require(test, cnor_dev_validate(&device));
    if (!strcmp(selected, "lookup"))
    {
        lh_test_require(test, cnor_dev_find_resource(&device, CNOR_DEV_RESOURCE_MMIO, "regs") ==
                                  &resources[0]);
        lh_test_require(test, cnor_dev_find_resource(&device, CNOR_DEV_RESOURCE_IOPORT, "regs") ==
                                  &resources[3]);
        lh_test_require(test, cnor_dev_find_resource(&device, CNOR_DEV_RESOURCE_IRQ, "irq") ==
                                  &resources[1]);
        lh_test_require(test, !cnor_dev_find_resource(&device, CNOR_DEV_RESOURCE_MMIO, "reg"));
        lh_test_require(test, !cnor_dev_find_resource(NULL, CNOR_DEV_RESOURCE_MMIO, "regs"));
        lh_test_require(test, !cnor_dev_find_resource(&device, CNOR_DEV_RESOURCE_MMIO, NULL));
        lh_test_require(test, cnor_dev_compatible_rank(&device, "test,specific") == 0);
        lh_test_require(test, cnor_dev_compatible_rank(&device, "test,generic") == 1);
        lh_test_require(test, cnor_dev_compatible_rank(&device, "test,spec") == SIZE_MAX);
        device.resources = NULL;
        device.resource_count = 0;
        lh_test_require(test, cnor_dev_validate(&device));
    }
    else if (!strcmp(selected, "resource"))
    {
        lh_test_require(test, !cnor_dev_resource_validate(NULL));
        resources[0].value.range.size = 0;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[0].value.range.base = UINT64_MAX;
        resources[0].value.range.size = 2;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[0].value.range.size = 1;
        lh_test_require(test, cnor_dev_validate(&device));
        resources[1].value.irq.controller = 0;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[1].value.irq.controller = 5;
        resources[2].value.clock_hz = 0;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[2].value.clock_hz = 1;
        resources[3].kind = (cnor_dev_resource_kind_t)0;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[3].kind = CNOR_DEV_RESOURCE_IOPORT;
        resources[3].name = "";
        lh_test_require(test, !cnor_dev_validate(&device));
    }
    else if (!strcmp(selected, "descriptor"))
    {
        lh_test_require(test, !cnor_dev_validate(NULL));
        device.id = 0;
        lh_test_require(test, !cnor_dev_validate(&device));
        device.id = 1;
        device.compatible_count = 0;
        lh_test_require(test, !cnor_dev_validate(&device));
        device.compatible_count = 2;
        compatible[1] = NULL;
        lh_test_require(test, !cnor_dev_validate(&device));
        compatible[1] = compatible[0];
        lh_test_require(test, !cnor_dev_validate(&device));
        compatible[1] = "test,generic";
        resources[3].kind = CNOR_DEV_RESOURCE_MMIO;
        lh_test_require(test, !cnor_dev_validate(&device));
        resources[3].kind = CNOR_DEV_RESOURCE_IOPORT;
        device.resources = NULL;
        lh_test_require(test, !cnor_dev_validate(&device));
    }
    else if (!strcmp(selected, "preference"))
    {
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, fixture.specific == 1 && fixture.generic == 0);
        lh_test_require(test, binding.device == &device && binding.driver == &specific);
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_BUSY);
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK);
        lh_test_require(test, !binding.driver && !binding.device && !binding.context);
        lh_test_require(test,
                        cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK && fixture.removed == 1);
    }
    else if (!strcmp(selected, "fallback"))
    {
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 1, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, fixture.generic == 1 && fixture.specific == 0);
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK);
    }
    else if (!strcmp(selected, "unmatched"))
    {
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers + 2, 1, &fixture) ==
                                  CNOR_DEV_BINDING_NO_MATCH);
        lh_test_require(test, cnor_dev_bind(&binding, &device, NULL, 0, &fixture) ==
                                  CNOR_DEV_BINDING_NO_MATCH);
        lh_test_require(test, !fixture.specific && !fixture.generic && !binding.driver);
    }
    else if (!strcmp(selected, "ambiguous"))
    {
        cnor_dev_driver_t duplicate = specific;
        const cnor_dev_driver_t *ambiguous[] = {&duplicate, &generic, &specific};
        lh_test_require(test, cnor_dev_bind(&binding, &device, ambiguous, 3, &fixture) ==
                                  CNOR_DEV_BINDING_AMBIGUOUS);
        lh_test_require(test, !fixture.specific && !fixture.generic && !binding.driver);
        ambiguous[0] = &generic;
        lh_test_require(test, cnor_dev_bind(&binding, &device, ambiguous, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, fixture.specific == 1);
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK);
    }
    else if (!strcmp(selected, "invalid_driver"))
    {
        lh_test_require(test, cnor_dev_bind(NULL, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_INVALID);
        lh_test_require(test, cnor_dev_bind(&binding, &device, NULL, 1, &fixture) ==
                                  CNOR_DEV_BINDING_INVALID);
        unrelated.remove = NULL;
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_INVALID);
        lh_test_require(test, !fixture.specific && !fixture.generic);
    }
    else if (!strcmp(selected, "probe_failure"))
    {
        fixture.fail_probe = true;
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_PROBE_FAILED);
        lh_test_require(test, fixture.specific == 1 && !fixture.generic && !binding.driver &&
                                  !binding.busy);
        fixture.fail_probe = false;
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK);
    }
    else if (!strcmp(selected, "remove_retry"))
    {
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        fixture.fail_remove = true;
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_REMOVE_FAILED);
        lh_test_require(test, binding.device == &device && binding.driver == &specific &&
                                  binding.context == &fixture && !binding.busy);
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_BUSY);
        fixture.fail_remove = false;
        lh_test_require(test,
                        cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK && fixture.removed == 2);
    }
    else if (!strcmp(selected, "instances"))
    {
        cnor_dev_t peer_device = device;
        peer_device.id = 2;
        cnor_dev_binding_t peer_binding = {0};
        fixture_t peer_fixture = {0};
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, cnor_dev_bind(&peer_binding, &peer_device, drivers, 3,
                                            &peer_fixture) == CNOR_DEV_BINDING_OK);
        lh_test_require(test, binding.device == &device && peer_binding.device == &peer_device &&
                                  binding.context == &fixture &&
                                  peer_binding.context == &peer_fixture);
        lh_test_require(test,
                        cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK && !peer_fixture.removed);
        lh_test_require(test, cnor_dev_unbind(&peer_binding) == CNOR_DEV_BINDING_OK &&
                                  peer_fixture.removed == 1);
    }
    else if (!strcmp(selected, "recursive"))
    {
        fixture.recursive = &binding;
        lh_test_require(test, cnor_dev_bind(&binding, &device, drivers, 3, &fixture) ==
                                  CNOR_DEV_BINDING_OK);
        lh_test_require(test, cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK);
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
    lh_test_entry_initializer("dev", "lookup", run_case),
    lh_test_entry_initializer("dev", "resource", run_case),
    lh_test_entry_initializer("dev", "descriptor", run_case),
    lh_test_entry_initializer("dev", "preference", run_case),
    lh_test_entry_initializer("dev", "fallback", run_case),
    lh_test_entry_initializer("dev", "unmatched", run_case),
    lh_test_entry_initializer("dev", "ambiguous", run_case),
    lh_test_entry_initializer("dev", "invalid_driver", run_case),
    lh_test_entry_initializer("dev", "probe_failure", run_case),
    lh_test_entry_initializer("dev", "remove_retry", run_case),
    lh_test_entry_initializer("dev", "instances", run_case),
    lh_test_entry_initializer("dev", "recursive", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
