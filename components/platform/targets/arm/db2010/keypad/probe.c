/**
 * @file
 * @brief Verify key input through the generic service without a display or UI.
 */
#include "targets/arm/db2010/keypad/probe.h"
#include "adapters/hardware/db2010/keypad/keypad.h"
#include "targets/qemu/arm/semihost.h"
#include "cnor/dev/binding.h"
#include "cnor/service.h"
#include "targets/arm/db2010/clock.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Ordered transitions expected from the external contact-injection fixture.
 */
static const cnor_dev_input_event_t expected[] = {
    {CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_ACTION_PRESS},
    {CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS},
    {CNOR_DEV_INPUT_KEY_UP, CNOR_DEV_INPUT_ACTION_RELEASE},
    {CNOR_DEV_INPUT_KEY_SOFT_RIGHT, CNOR_DEV_INPUT_ACTION_RELEASE},
    {CNOR_DEV_INPUT_KEY_5, CNOR_DEV_INPUT_ACTION_PRESS},
    {CNOR_DEV_INPUT_KEY_5, CNOR_DEV_INPUT_ACTION_RELEASE},
    {CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_PRESS},
    {CNOR_DEV_INPUT_KEY_RIGHT, CNOR_DEV_INPUT_ACTION_PRESS},
    {CNOR_DEV_INPUT_KEY_ENTER, CNOR_DEV_INPUT_ACTION_RELEASE},
    {CNOR_DEV_INPUT_KEY_RIGHT, CNOR_DEV_INPUT_ACTION_RELEASE}};

/**
 * @brief Record only the timer's post-acknowledgment scheduling hook.
 * @param[in,out] context Writable hook delivery counter.
 */
static void
timer_hook(void *context)
{
    volatile lh_u32_t *ticks = context;
    ++*ticks;
}

/**
 * @brief Read the specified physical event sequence through the leased interface.
 * @param[in] source Live input service.
 * @return true if every transition arrives in the expected order.
 */
static lh_bool_t
consume(const cnor_dev_input_source_t *source)
{
    if (!source || !source->poll)
    {
        return lh_bool_false;
    }
    cnor_arm_semihost_write("CNOR DB2010: keypad ready\n");
    for (lh_usize_t i = 0; i < sizeof(expected) / sizeof(expected[0]);)
    {
        cnor_dev_input_event_t event;
        cnor_dev_input_status_t status = source->poll(source->context, &event);
        if (status == CNOR_DEV_INPUT_EMPTY)
        {
            cnor_arm_irq_wait();
            continue;
        }
        if (status != CNOR_DEV_INPUT_EVENT || event.key != expected[i].key ||
            event.action != expected[i].action)
        {
            return lh_bool_false;
        }
        ++i;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_db2010_keypad_probe(void)
{
    static const char *const compatible[] = {"cnor,db2010-w810-keypad"};
    static const cnor_dev_resource_t resources[] = {
        {"registers",
         CNOR_DEV_RESOURCE_MMIO,
         {.range = {CNOR_DB2010_KEYPAD_BASE, CNOR_DB2010_KEYPAD_EXTENT}}},
        {"interrupt",
         CNOR_DEV_RESOURCE_IRQ,
         {.irq = {CNOR_DB2010_IRQ_TERTIARY_DOMAIN, CNOR_DB2010_IRQ_KEYPAD_LINE}}}};
    cnor_dev_t device = {1, compatible, 1, resources, sizeof(resources) / sizeof(resources[0])};
    const cnor_dev_driver_t *drivers[] = {&cnor_db2010_keypad_driver};
    cnor_dev_binding_t binding = {0};
    static cnor_db2010_keypad_t keypad;
    cnor_db2010_clock_t clock;
    if (!cnor_db2010_clock_start(&clock))
    {
        return lh_bool_false;
    }
    keypad.dispatcher = &clock.dispatcher;
    if (cnor_dev_bind(&binding, &device, drivers, 1, &keypad) != CNOR_DEV_BINDING_OK)
    {
        cnor_db2010_clock_stop(&clock);
        return lh_bool_false;
    }
    cnor_service_registry_t registry;
    const cnor_service_t *slots[1];
    cnor_service_capability_t capability = {CNOR_DEV_INPUT_SOURCE_CONTRACT,
                                            CNOR_DEV_INPUT_SOURCE_VERSION, &keypad.source};
    cnor_service_t service = {1, 0, lh_null, 0, &capability, 1};
    cnor_service_lease_t lease = {0};
    if (!cnor_service_init(&registry, slots, sizeof(slots) / sizeof(slots[0])) ||
        cnor_service_publish(&registry, &service) != CNOR_SERVICE_OK)
    {
        (void)cnor_dev_unbind(&binding);
        cnor_db2010_clock_stop(&clock);
        return lh_bool_false;
    }
    lh_bool_t ok = cnor_service_acquire(&registry, service.id, CNOR_DEV_INPUT_SOURCE_CONTRACT,
                                        CNOR_DEV_INPUT_SOURCE_VERSION, &lease) == CNOR_SERVICE_OK;
    if (ok)
    {
        const cnor_dev_input_source_t *source = cnor_service_interface(&lease);
        lh_u32_t start = clock.ticks;
        lh_u32_t hook_ticks = 0;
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
    lh_bool_t stopped = cnor_dev_unbind(&binding) == CNOR_DEV_BINDING_OK;
    /* Check that disabling keypad did not disable TIMER1. */
    lh_u32_t before = clock.ticks;
    cnor_arm_irq_wait();
    lh_bool_t timer_alive = clock.ticks > before;
    cnor_db2010_clock_stop(&clock);
    if (ok && stopped && timer_alive)
    {
        cnor_arm_semihost_write("CNOR DB2010: keypad IRQ and timer coexist OK\n");
    }
    return ok && stopped && timer_alive;
}
