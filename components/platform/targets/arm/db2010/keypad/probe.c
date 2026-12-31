/**
 * @file
 * @brief Verify key input through the generic service without a display or UI.
 */
#include "targets/arm/db2010/keypad/probe.h"
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "targets/qemu/arm/semihost.h"
#include "cnor/device/binding.h"
#include "cnor/service.h"
#include "targets/arm/db2010/clock.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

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
 * @brief Record only the timer's post-acknowledgment scheduling hook.
 * @param[in,out] context Writable hook delivery counter.
 */
static void
timer_hook(void *context)
{
    volatile cnor_uint32_t *ticks = context;
    ++*ticks;
}

/**
 * @brief Read the specified physical event sequence through the leased interface.
 * @param[in] source Live input service.
 * @return true if every transition arrives in the expected order.
 */
static cnor_bool_t
consume(const cnor_input_source_t *source)
{
    if (!source || !source->poll)
    {
        return CNOR_FALSE;
    }
    cnor_arm_semihost_write("CNOR DB2010: keypad ready\n");
    for (cnor_size_t i = 0; i < sizeof(expected) / sizeof(expected[0]);)
    {
        cnor_input_event_t event;
        cnor_input_status_t status = source->poll(source->context, &event);
        if (status == CNOR_INPUT_EMPTY)
        {
            cnor_arm_irq_wait();
            continue;
        }
        if (status != CNOR_INPUT_EVENT || event.key != expected[i].key ||
            event.action != expected[i].action)
        {
            return CNOR_FALSE;
        }
        ++i;
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_db2010_keypad_probe(void)
{
    static const char *const compatible[] = {"cnor,db2010-w810-keypad"};
    static const cnor_resource_t resources[] = {
        {"registers",
         CNOR_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_KEYPAD_BASE, CNOR_DB2010_KEYPAD_EXTENT}}},
        {"interrupt",
         CNOR_RESOURCE_IRQ,
         {.irq = {CNOR_DB2010_IRQ_TERTIARY_DOMAIN, CNOR_DB2010_IRQ_KEYPAD_LINE}}}};
    cnor_device_t device = {1, compatible, 1, resources, sizeof(resources) / sizeof(resources[0])};
    const cnor_driver_t *drivers[] = {&cnor_db2010_keypad_driver};
    cnor_device_binding_t binding = {0};
    static cnor_db2010_keypad_t keypad;
    cnor_db2010_clock_t clock;
    if (!cnor_db2010_clock_start(&clock))
    {
        return CNOR_FALSE;
    }
    keypad.dispatcher = &clock.dispatcher;
    if (cnor_device_bind(&binding, &device, drivers, 1, &keypad) != CNOR_BINDING_OK)
    {
        cnor_db2010_clock_stop(&clock);
        return CNOR_FALSE;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *slots[1];
    cnor_service_capability_t capability = {CNOR_INPUT_SOURCE_CONTRACT, CNOR_INPUT_SOURCE_VERSION,
                                            &keypad.source};
    cnor_service_t service = {1, 0, CNOR_NULL, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    if (!cnor_service_init(&registry, slots, sizeof(slots) / sizeof(slots[0])) ||
        cnor_service_publish(&registry, &service) != CNOR_SERVICE_OK)
    {
        (void)cnor_device_unbind(&binding);
        cnor_db2010_clock_stop(&clock);
        return CNOR_FALSE;
    }
    cnor_bool_t ok = cnor_service_acquire(&registry, service.id, CNOR_INPUT_SOURCE_CONTRACT,
                                          CNOR_INPUT_SOURCE_VERSION, &lease) == CNOR_SERVICE_OK;
    if (ok)
    {
        const cnor_input_source_t *source = cnor_service_interface(&lease);
        cnor_uint32_t start = clock.ticks;
        cnor_uint32_t hook_ticks = 0;
        ok = cnor_db2010_irq_post_attach(timer_hook, &hook_ticks);
        if (ok)
        {
            ok = consume(source) && keypad.deliveries == CNOR_DB2010_KEYPAD_PROBE_IRQS &&
                 clock.ticks > start && hook_ticks == clock.ticks - start &&
                 cnor_service_withdraw(&registry, service.id) == CNOR_SERVICE_BUSY;
            cnor_db2010_irq_post_detach();
        }
        ok = cnor_service_release(&lease) && ok;
    }
    ok = cnor_service_withdraw(&registry, service.id) == CNOR_SERVICE_OK && ok;
    cnor_bool_t stopped = cnor_device_unbind(&binding) == CNOR_BINDING_OK;
    /* Check that disabling keypad did not disable TIMER1. */
    cnor_uint32_t before = clock.ticks;
    cnor_arm_irq_wait();
    cnor_bool_t timer_alive = clock.ticks > before;
    cnor_db2010_clock_stop(&clock);
    if (ok && stopped && timer_alive)
    {
        cnor_arm_semihost_write("CNOR DB2010: keypad IRQ and timer coexist OK\n");
    }
    return ok && stopped && timer_alive;
}
