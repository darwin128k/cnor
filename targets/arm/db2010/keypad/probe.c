/**
 * @file
 * @brief Verify key input through the generic service without a display or UI.
 */
#include "targets/arm/db2010/keypad/probe.h"
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "targets/qemu/arm/semihost.h"
#include "cnor/device/binding.h"
#include "cnor/service.h"

/**
 * @brief Ordered transitions expected from the external contact-injection fixture.
 */
static const cnor_input_event_t expected[] = {
    {CNOR_KEY_UP, CNOR_KEY_PRESS},      {CNOR_KEY_SOFT_RIGHT, CNOR_KEY_PRESS},
    {CNOR_KEY_UP, CNOR_KEY_RELEASE},    {CNOR_KEY_SOFT_RIGHT, CNOR_KEY_RELEASE},
    {CNOR_KEY_5, CNOR_KEY_PRESS},       {CNOR_KEY_5, CNOR_KEY_RELEASE},
    {CNOR_KEY_ENTER, CNOR_KEY_PRESS},   {CNOR_KEY_RIGHT, CNOR_KEY_PRESS},
    {CNOR_KEY_ENTER, CNOR_KEY_RELEASE}, {CNOR_KEY_RIGHT, CNOR_KEY_RELEASE}};

/**
 * @brief Read the specified physical event sequence through the leased interface.
 * @param[in] source Live input service.
 * @return true if every transition arrives in the expected order.
 */
static bool
consume(const cnor_input_source_t *source)
{
    if (!source || !source->poll)
    {
        return false;
    }
    cnor_arm_semihost_write("CNOR DB2010: keypad ready\n");
    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]);)
    {
        cnor_input_event_t event;
        cnor_input_status_t status = source->poll(source->context, &event);
        if (status == CNOR_INPUT_EMPTY)
        {
            continue;
        }
        if (status != CNOR_INPUT_EVENT || event.key != expected[i].key ||
            event.action != expected[i].action)
        {
            return false;
        }
        ++i;
    }
    return true;
}

bool
cnor_db2010_keypad_probe(void)
{
    const char *compatible[] = {"cnor,db2010-w810-keypad"};
    cnor_resource_t resource = {"registers",
                                CNOR_RESOURCE_MMIO,
                                {.range = {CNOR_DB2010_KEYPAD_BASE, CNOR_DB2010_KEYPAD_EXTENT}}};
    cnor_device_t device = {1, compatible, 1, &resource, 1};
    const cnor_driver_t *drivers[] = {&cnor_db2010_keypad_driver};
    cnor_device_binding_t binding = {0};
    static cnor_db2010_keypad_t keypad;
    if (cnor_device_bind(&binding, &device, drivers, 1, &keypad) != CNOR_BINDING_OK)
    {
        return false;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *slots[1];
    cnor_service_capability_t capability = {CNOR_INPUT_SOURCE_CONTRACT, CNOR_INPUT_SOURCE_VERSION,
                                            &keypad.source};
    cnor_service_t service = {1, 0, NULL, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    if (!cnor_service_init(&registry, slots, sizeof(slots) / sizeof(slots[0])) ||
        cnor_service_publish(&registry, &service) != CNOR_SERVICE_OK)
    {
        (void)cnor_device_unbind(&binding);
        return false;
    }
    bool ok = cnor_service_acquire(&registry, service.id, CNOR_INPUT_SOURCE_CONTRACT,
                                   CNOR_INPUT_SOURCE_VERSION, &lease) == CNOR_SERVICE_OK;
    if (ok)
    {
        const cnor_input_source_t *source = cnor_service_interface(&lease);
        ok = consume(source) && cnor_service_withdraw(&registry, service.id) == CNOR_SERVICE_BUSY;
    }
    if (!cnor_service_release(&lease) ||
        cnor_service_withdraw(&registry, service.id) != CNOR_SERVICE_OK)
    {
        return false;
    }
    bool stopped = cnor_device_unbind(&binding) == CNOR_BINDING_OK;
    return ok && stopped;
}
