/**
 * @file deadline.c
 * @brief Verify one-shot callback ownership, cancellation and release retry.
 */
#include "cnor/module/deadline.h"
#include "cnor/service.h"
#include "cnor/time/deadline.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/null.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Observable resident test state.
 */
struct fixture
{
    /**
     * @brief Managed deadline binding.
     */
    cnor_module_deadline_t *binding;
    /**
     * @brief Optional peer binding used for queue reentry checks.
     */
    cnor_module_deadline_t *peer;
    /**
     * @brief Runtime namespace.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Active module instance.
     */
    cnor_module_runtime_entry_t *entry;
    /**
     * @brief Number of callbacks delivered.
     */
    unsigned calls;
    /**
     * @brief Number of module shutdowns.
     */
    unsigned stopped;
    /**
     * @brief Logical tick observed by the listener.
     */
    lh_u64_t now;
    /**
     * @brief Reentrant cancellation result.
     */
    cnor_status_t cancel;
    /**
     * @brief Reentrant module shutdown result.
     */
    cnor_status_t shutdown;
    /**
     * @brief Reentrant peer cancellation result.
     */
    cnor_status_t cancel_peer;
    /**
     * @brief Reentrant scheduling result.
     */
    cnor_status_t reschedule;
    /**
     * @brief Inject busy runtime when the trampoline releases its lease.
     */
    lh_bool_t fail_release;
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
 * @brief Record a module callback and attempt prohibited reentrant operations.
 * @param[in,out] context Fixture state.
 * @param[in] now Current logical time.
 */
static void
handle(void *context, lh_u64_t now)
{
    struct fixture *f = context;
    ++f->calls;
    f->now = now;
    f->cancel = cnor_module_deadline_cancel(f->binding);
    f->shutdown = cnor_module_runtime_stop(f->entry);
    cnor_module_deadline_t empty = {0};
    f->reschedule =
        cnor_module_deadline_schedule(&empty, f->runtime, 1, f->binding->queue, 1, handle, f);
    if (f->peer)
    {
        f->cancel_peer = cnor_module_deadline_cancel(f->peer);
    }
    if (f->fail_release)
    {
        f->runtime->busy = lh_bool_true;
    }
}

/**
 * @brief Record an unrelated raw deadline.
 * @param[in,out] context Counter.
 * @param[in] now Current logical time.
 */
static void
other(void *context, lh_u64_t now)
{
    (void)now;
    ++*(unsigned *)context;
}

/**
 * @brief Exercise a managed active-module deadline registration.
 * @param[in,out] test Running case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_module_deadline_t binding = {0}, peer = {0};
    cnor_module_runtime_t runtime;
    cnor_module_runtime_entry_t entry = {0};
    struct fixture f = {0};
    f.binding = &binding;
    f.runtime = &runtime;
    f.entry = &entry;
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, lh_null};
    const cnor_service_t *services[2];
    cnor_module_t module = {CNOR_MODULE_VERSION, 1, lh_null, 0, start, stop, &f};
    cnor_deadline_queue_t queue;
    cnor_deadline_slot_t slots[2];
    unsigned unrelated = 0;
    lh_test_require(test, cnor_module_runtime_init(&runtime, services, 2, &boot));
    lh_test_require(test, cnor_module_runtime_start(&runtime, &entry, &module) == CNOR_OK);
    lh_test_require(test, cnor_deadline_init(&queue, slots, 2, 10));
    if (!strcmp(selected, "queue_failure"))
    {
        lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, 0,
                                                            handle, &f) == CNOR_INVALID);
        lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 2, &queue, 1,
                                                            handle, &f) == CNOR_DEPENDENCY);
        lh_test_require(test,
                        cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, LH_U64_T_MAX,
                                                      handle, &f) == CNOR_START_FAILED);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_deadline_schedule(&queue, 2, other, &unrelated));
        lh_test_require(test, cnor_deadline_schedule(&queue, 3, other, &f.calls));
        lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, 1,
                                                            handle, &f) == CNOR_START_FAILED);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
        lh_test_require(test, cnor_deadline_advance(&queue, 3) && unrelated == 1 && f.calls == 1);
        return;
    }
    lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, 3, handle,
                                                        &f) == CNOR_OK);
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
    lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, 1, handle,
                                                        &f) == CNOR_BUSY);
    cnor_module_deadline_t copied = binding;
    lh_test_require(test, cnor_module_deadline_cancel(&copied) == CNOR_INVALID);
    lh_test_require(test, cnor_service_ref_count(&runtime.registry, 0) == 1);
    if (!strcmp(selected, "mismatch"))
    {
        /* Simulate prohibited raw replacement of the exact queue registration. */
        cnor_deadline_slot_t saved = slots[0];
        slots[0].handler = other;
        slots[0].context = &unrelated;
        lh_test_require(test, cnor_module_deadline_cancel(&binding) == CNOR_INVALID);
        lh_test_require(test, slots[0].handler == other && slots[0].context == &unrelated &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
        slots[0] = saved;
    }
    if (!strcmp(selected, "cancel") || !strcmp(selected, "mismatch") ||
        !strcmp(selected, "cancel_retry"))
    {
        if (!strcmp(selected, "cancel_retry"))
        {
            runtime.busy = lh_bool_true;
            lh_test_require(test, cnor_module_deadline_cancel(&binding) == CNOR_RELEASE_FAILED);
            lh_test_require(test, binding.self == &binding && !binding.registered &&
                                      cnor_service_ref_count(&runtime.registry, 0) == 1);
            lh_test_require(test, cnor_deadline_advance(&queue, 3) && !f.calls);
            runtime.busy = lh_bool_false;
            lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
        }
        lh_test_require(test, cnor_module_deadline_cancel(&binding) == CNOR_OK);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
        lh_test_require(test, cnor_deadline_advance(&queue, 3) && !f.calls && !unrelated);
        return;
    }
    if (!strcmp(selected, "multiple"))
    {
        /* The same callback and context may own distinct managed registrations. */
        f.peer = &peer;
        lh_test_require(test, cnor_module_deadline_schedule(&peer, &runtime, 1, &queue, 5, handle,
                                                            &f) == CNOR_OK);
        lh_test_require(test, cnor_service_ref_count(&runtime.registry, 0) == 2);
    }
    f.fail_release = !strcmp(selected, "expire_retry");
    lh_test_require(test, cnor_deadline_advance(&queue, 2) && !f.calls);
    lh_test_require(test, cnor_deadline_advance(&queue, 1) && f.calls == 1 && f.now == 13);
    lh_test_require(test, f.cancel == CNOR_BUSY && f.shutdown == CNOR_BUSY &&
                              f.reschedule == CNOR_BUSY && !f.stopped);
    if (!strcmp(selected, "multiple"))
    {
        lh_test_require(test, !binding.self && peer.self == &peer && f.cancel_peer == CNOR_BUSY &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
        f.binding = &peer;
        f.peer = lh_null;
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && f.calls == 2 && f.now == 15);
        lh_test_require(test, !peer.self && f.shutdown == CNOR_BUSY);
    }
    if (f.fail_release)
    {
        lh_test_require(test, binding.self == &binding && !binding.registered && !binding.running &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        runtime.busy = lh_bool_false;
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
        lh_test_require(test, cnor_module_deadline_cancel(&binding) == CNOR_OK);
    }
    lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
    if (!strcmp(selected, "expire"))
    {
        lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 1, &queue, 1,
                                                            handle, &f) == CNOR_OK);
        lh_test_require(test, cnor_deadline_advance(&queue, 1) && f.calls == 2 && f.now == 14);
    }
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
    lh_test_require(test, cnor_module_deadline_cancel(&binding) == CNOR_OK);
    lh_test_require(
        test,
        cnor_deadline_advance(&queue, 5) &&
            f.calls == ((!strcmp(selected, "expire") || !strcmp(selected, "multiple")) ? 2u : 1u));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module.deadline", "expire", run_case),
    lh_test_entry_initializer("module.deadline", "cancel", run_case),
    lh_test_entry_initializer("module.deadline", "queue_failure", run_case),
    lh_test_entry_initializer("module.deadline", "mismatch", run_case),
    lh_test_entry_initializer("module.deadline", "expire_retry", run_case),
    lh_test_entry_initializer("module.deadline", "cancel_retry", run_case),
    lh_test_entry_initializer("module.deadline", "multiple", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
