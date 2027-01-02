/**
 * @file task.c
 * @brief Verify module task pinning across yields, waits, termination and retirement.
 */
#include "cnor/module/task.h"
#include "cnor/service.h"
#include "cnor/scheduler.h"
#include "cnor/event.h"
#include "cnor/test/list.h"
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
     * @brief Managed task binding.
     */
    cnor_module_task_t *binding;
    /**
     * @brief Active module instance.
     */
    cnor_module_runtime_entry_t *entry;
    /**
     * @brief Scheduler that owns the registration.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Event on which the task waits.
     */
    cnor_event_t event;
    /**
     * @brief Number of resumed intervals.
     */
    unsigned calls;
    /**
     * @brief Number of module shutdowns.
     */
    unsigned stopped;
    /**
     * @brief Inject a failed task interval.
     */
    lh_bool_t fail;
    /**
     * @brief Reentrant detachment result.
     */
    cnor_status_t detach;
    /**
     * @brief Reentrant cancellation result.
     */
    cnor_status_t cancel;
    /**
     * @brief Reentrant lifetime release result.
     */
    cnor_status_t release;
    /**
     * @brief Reentrant module shutdown result.
     */
    cnor_status_t shutdown;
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
 * @brief Yield, wait and finish, checking that running code stays pinned.
 * @param[in,out] context Fixture state.
 * @return Explicit interval result.
 */
static cnor_task_result_t
resume(void *context)
{
    struct fixture *f = context;
    ++f->calls;
    f->detach = cnor_module_task_detach(f->binding);
    f->cancel = cnor_module_task_cancel(f->binding);
    f->release = cnor_module_task_release(f->binding);
    f->shutdown = cnor_module_runtime_stop(f->entry);
    if (f->fail)
    {
        return CNOR_TASK_ERROR;
    }
    if (f->calls == 1)
    {
        return CNOR_TASK_YIELDED;
    }
    if (f->calls == 2)
    {
        return cnor_scheduler_wait(f->scheduler, &f->event) == CNOR_WAIT_BLOCKED ? CNOR_TASK_BLOCKED
                                                                                 : CNOR_TASK_ERROR;
    }
    return CNOR_TASK_FINISHED;
}

/**
 * @brief Complete an unrelated raw task.
 * @param[in,out] context Counter.
 * @return Finished.
 */
static cnor_task_result_t
other(void *context)
{
    ++*(unsigned *)context;
    return CNOR_TASK_FINISHED;
}

/**
 * @brief Exercise a managed active-module task registration.
 * @param[in,out] test Running case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_module_task_t binding = {0}, second = {0};
    cnor_module_runtime_t runtime;
    cnor_module_runtime_entry_t entry = {0};
    cnor_scheduler_t scheduler;
    cnor_task_slot_t slots[2];
    struct fixture f = {0};
    f.binding = &binding;
    f.entry = &entry;
    f.scheduler = &scheduler;
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, lh_null};
    const cnor_service_t *services[2];
    cnor_module_t module = {CNOR_MODULE_VERSION, 1, lh_null, 0, start, stop, &f};
    unsigned unrelated = 0, another = 0;
    lh_test_require(test, cnor_module_runtime_init(&runtime, services, 2, &boot));
    lh_test_require(test, cnor_module_runtime_start(&runtime, &entry, &module) == CNOR_OK);
    lh_test_require(test, cnor_scheduler_init(&scheduler, slots, 2));
    lh_test_require(test, cnor_event_init(&f.event));
    if (!strcmp(selected, "failed_add"))
    {
        lh_test_require(test, cnor_module_task_add(&binding, &runtime, 1, &scheduler, lh_null,
                                                   &f) == CNOR_INVALID);
        lh_test_require(test, cnor_module_task_add(&binding, &runtime, 2, &scheduler, resume, &f) ==
                                  CNOR_DEPENDENCY);
        lh_test_require(test, cnor_scheduler_add(&scheduler, other, &unrelated));
        lh_test_require(test, cnor_module_task_add(&binding, &runtime, 1, &scheduler, other,
                                                   &unrelated) == CNOR_BUSY);
        lh_test_require(test, cnor_scheduler_add(&scheduler, other, &another));
        lh_test_require(test, cnor_module_task_add(&binding, &runtime, 1, &scheduler, resume, &f) ==
                                  CNOR_BUSY);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS);
        lh_test_require(test, unrelated == 1 && another == 1 && !f.calls);
        return;
    }
    lh_test_require(test,
                    cnor_module_task_add(&binding, &runtime, 1, &scheduler, resume, &f) == CNOR_OK);
    lh_test_require(test, slots[0].resume == resume && slots[0].context == &f);
    lh_test_require(test, cnor_module_task_add(&second, &runtime, 1, &scheduler, resume, &f) ==
                              CNOR_BUSY);
    lh_test_require(test, !second.self && cnor_service_ref_count(&runtime.registry, 0) == 1);
    cnor_module_task_t copied = binding;
    lh_test_require(test, cnor_module_task_detach(&copied) == CNOR_INVALID &&
                              cnor_module_task_cancel(&copied) == CNOR_INVALID &&
                              cnor_module_task_release(&copied) == CNOR_INVALID);
    lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_BUSY &&
                              cnor_module_task_release(&binding) == CNOR_BUSY &&
                              cnor_module_runtime_stop(&entry) == CNOR_BUSY);
    if (!strcmp(selected, "mismatch"))
    {
        /* Deliberately violate ownership, replacing the registered raw pair. */
        cnor_task_slot_t saved = slots[0];
        slots[0].resume = other;
        slots[0].context = &unrelated;
        lh_test_require(test, cnor_module_task_cancel(&binding) == CNOR_BUSY);
        lh_test_require(test, slots[0].resume == other && slots[0].context == &unrelated &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        slots[0] = saved;
    }
    if (!strcmp(selected, "cancel_ready") || !strcmp(selected, "mismatch"))
    {
        lh_test_require(test, cnor_module_task_cancel(&binding) == CNOR_OK && !f.calls);
    }
    else
    {
        f.fail = !strcmp(selected, "failed_task");
        cnor_scheduler_result_t expected =
            f.fail ? CNOR_SCHEDULER_FAILURE : CNOR_SCHEDULER_PROGRESS;
        lh_test_require(test, cnor_scheduler_step(&scheduler) == expected && f.calls == 1);
        lh_test_require(test, f.detach == CNOR_BUSY && f.cancel == CNOR_BUSY &&
                                  f.release == CNOR_BUSY && f.shutdown == CNOR_BUSY);
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
        if (f.fail)
        {
            lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_OK);
        }
        else
        {
            lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_BUSY);
            lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                      f.calls == 2 &&
                                      cnor_scheduler_has_waiter(&scheduler, &f.event));
            lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
                                      cnor_module_runtime_stop(&entry) == CNOR_BUSY);
            if (!strcmp(selected, "cancel_waiting"))
            {
                lh_test_require(test, cnor_module_task_cancel(&binding) == CNOR_OK);
                lh_test_require(test, !cnor_scheduler_has_waiter(&scheduler, &f.event));
                lh_test_require(test, cnor_scheduler_signal(&scheduler, &f.event) &&
                                          cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
                                          f.calls == 2);
            }
            else
            {
                lh_test_require(test,
                                cnor_scheduler_signal(&scheduler, &f.event) &&
                                    cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                    f.calls == 3);
                lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
                lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_OK);
            }
        }
    }
    lh_test_require(test, !binding.registered && binding.self == &binding && !scheduler.count &&
                              cnor_service_ref_count(&runtime.registry, 0) == 1);
    /* A detached continuation's owner still holds the lease during backend cleanup. */
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
    lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_OK &&
                              cnor_module_task_cancel(&binding) == CNOR_OK);
    lh_test_require(test, cnor_scheduler_add(&scheduler, other, &unrelated));
    lh_test_require(test,
                    cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && unrelated == 1);
    if (!strcmp(selected, "release_retry"))
    {
        runtime.busy = lh_bool_true;
        lh_test_require(test, cnor_module_task_release(&binding) == CNOR_RELEASE_FAILED);
        runtime.busy = lh_bool_false;
        lh_test_require(test, binding.self == &binding && !binding.registered &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1 &&
                                  cnor_module_runtime_stop(&entry) == CNOR_BUSY);
    }
    lh_test_require(test, cnor_module_task_release(&binding) == CNOR_OK && !binding.self &&
                              !cnor_service_ref_count(&runtime.registry, 0));
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
    lh_test_require(test, cnor_module_task_release(&binding) == CNOR_OK &&
                              cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module.task", "complete", run_case),
    lh_test_entry_initializer("module.task", "cancel_ready", run_case),
    lh_test_entry_initializer("module.task", "cancel_waiting", run_case),
    lh_test_entry_initializer("module.task", "failed_task", run_case),
    lh_test_entry_initializer("module.task", "failed_add", run_case),
    lh_test_entry_initializer("module.task", "mismatch", run_case),
    lh_test_entry_initializer("module.task", "release_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
