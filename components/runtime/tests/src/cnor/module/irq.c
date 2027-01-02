/**
 * @file irq.c
 * @brief Verify the lifetime boundary between IRQ callbacks and module shutdown.
 */
#include "cnor/service.h"
#include "cnor/module/irq.h"
#include "cnor/irq.h"
#include "cnor/test/list.h"
#include "lh/core/null.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Resident test state.
 */
struct fixture
{
    /**
     * @brief Registered handler count.
     */
    unsigned handled;
    /**
     * @brief Controller completion count.
     */
    unsigned completed;
    /**
     * @brief Module stop count.
     */
    unsigned stopped;
    /**
     * @brief Managed binding tested for reentrant removal.
     */
    cnor_module_irq_t *binding;
    /**
     * @brief In-handler detach status.
     */
    cnor_status_t detach;
};

/**
 * @brief Activate the ordinary test module.
 * @param[in,out] context Fixture state.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK after activation.
 */
static cnor_status_t
start(void *context, const cnor_boot_info_t *boot)
{
    (void)context;
    return boot ? CNOR_OK : CNOR_INVALID;
}

/**
 * @brief Record module shutdown.
 * @param[in,out] context Fixture state.
 */
static void
stop(void *context)
{
    ++((struct fixture *)context)->stopped;
}

/**
 * @brief Record an IRQ and attempt prohibited self-detach.
 * @param[in,out] context Fixture state.
 * @param[in] source Controller-local line.
 */
static void
handle(void *context, lh_u32_t source)
{
    struct fixture *f = context;
    (void)source;
    ++f->handled;
    f->detach = cnor_module_irq_unbind(f->binding);
}

/**
 * @brief Record completion of the delivered interrupt.
 * @param[in,out] context Fixture state.
 * @param[in] source Controller-local line.
 */
static void
complete(void *context, lh_u32_t source)
{
    (void)source;
    ++((struct fixture *)context)->completed;
}

/**
 * @brief Exercise a managed active-module IRQ registration.
 * @param[in,out] test Running test; name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_module_irq_t binding = {0}, second = {0};
    struct fixture f = {0, 0, 0, &binding, CNOR_OK};
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, lh_null};
    const cnor_service_t *services[2];
    cnor_module_runtime_t runtime;
    cnor_module_runtime_entry_t entry = {0};
    cnor_module_t module = {CNOR_MODULE_VERSION, 1, lh_null, 0, start, stop, &f};
    cnor_irq_dispatcher_t dispatcher;
    cnor_irq_slot_t slots[1];
    lh_test_require(test, cnor_module_runtime_init(&runtime, services, 2, &boot));
    lh_test_require(test, cnor_irq_init(&dispatcher, slots, 1, complete, &f));
    lh_test_require(test, cnor_module_runtime_start(&runtime, &entry, &module) == CNOR_OK);
    if (!strcmp(selected, "failed_bind"))
    {
        lh_test_require(test, cnor_module_irq_bind(&binding, &runtime, 2, &dispatcher, 0, handle,
                                                   &f) == CNOR_DEPENDENCY);
        lh_test_require(test, !cnor_service_ref_count(&runtime.registry, 0) && !binding.self);
        lh_test_require(test, cnor_irq_bind(&dispatcher, 0, handle, &f));
        lh_test_require(test, cnor_module_irq_bind(&binding, &runtime, 1, &dispatcher, 0, handle,
                                                   &f) == CNOR_BUSY);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_irq_unbind_exact(&dispatcher, 0, handle, &f));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
        return;
    }
    lh_test_require(test, cnor_module_irq_bind(&binding, &runtime, 1, &dispatcher, 0, handle, &f) ==
                              CNOR_OK);
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
    lh_test_require(test, cnor_module_irq_bind(&second, &runtime, 1, &dispatcher, 0, handle, &f) ==
                              CNOR_BUSY);
    lh_test_require(test, !second.self && (cnor_service_ref_count(&runtime.registry, 0) == 1 &&
                                           lh_ref_set_ref_is_live(&binding.lease.reference)));
    cnor_module_irq_t copied = binding;
    lh_test_require(test, cnor_module_irq_unbind(&copied) == CNOR_INVALID);
    lh_test_require(test, cnor_irq_dispatch(&dispatcher, 0) && f.handled == 1 && f.completed == 1);
    lh_test_require(test, f.detach == CNOR_BUSY && binding.registered && !binding.running);
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
    if (!strcmp(selected, "mismatch"))
    {
        /* Simulate a caller violating the managed registration contract. */
        cnor_irq_slot_t saved = slots[0];
        lh_test_require(test, cnor_irq_unbind(&dispatcher, 0));
        lh_test_require(test, cnor_irq_bind(&dispatcher, 0, handle, &f));
        lh_test_require(test, cnor_module_irq_unbind(&binding) == CNOR_INVALID);
        lh_test_require(test, slots[0].handler == handle &&
                                  (cnor_service_ref_count(&runtime.registry, 0) == 1 &&
                                   lh_ref_set_ref_is_live(&binding.lease.reference)));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
        lh_test_require(test, cnor_irq_unbind_exact(&dispatcher, 0, handle, &f));
        lh_test_require(test, cnor_irq_bind(&dispatcher, 0, saved.handler, saved.context));
    }
    if (!strcmp(selected, "release_retry"))
    {
        runtime.busy = lh_bool_true;
        lh_test_require(test, cnor_module_irq_unbind(&binding) == CNOR_RELEASE_FAILED);
        lh_test_require(test, binding.self == &binding && !binding.registered &&
                                  (cnor_service_ref_count(&runtime.registry, 0) == 1 &&
                                   lh_ref_set_ref_is_live(&binding.lease.reference)));
        runtime.busy = lh_bool_false;
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 0) && f.completed == 2);
    }
    lh_test_require(test, cnor_module_irq_unbind(&binding) == CNOR_OK);
    lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
    lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 0) && f.handled == 1 &&
                              f.completed == (!strcmp(selected, "release_retry") ? 3u : 2u));
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
    lh_test_require(test, cnor_module_irq_unbind(&binding) == CNOR_OK);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module.irq", "lifetime", run_case),
    lh_test_entry_initializer("module.irq", "failed_bind", run_case),
    lh_test_entry_initializer("module.irq", "mismatch", run_case),
    lh_test_entry_initializer("module.irq", "release_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
