/**
 * @file timer.c
 * @brief Verify timer callback ownership across module shutdown and failures.
 */
#include "cnor/module/timer.h"
#include "cnor/service.h"
#include "cnor/timer.h"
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
     * @brief Managed timer binding.
     */
    cnor_module_timer_t *binding;
    /**
     * @brief Borrowed runtime.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Module instance used to verify pinning during callbacks.
     */
    cnor_module_runtime_entry_t *entry;
    /**
     * @brief Number of callback-time shutdown attempts rejected as busy.
     */
    unsigned pinned;
    /**
     * @brief Backend program calls.
     */
    unsigned programs;
    /**
     * @brief Backend stop calls.
     */
    unsigned stops;
    /**
     * @brief Module listener calls.
     */
    unsigned ticks;
    /**
     * @brief Module stop calls.
     */
    unsigned stopped;
    /**
     * @brief Last requested frequency in hertz.
     */
    lh_u32_t frequency;
    /**
     * @brief Injected programming failure.
     */
    lh_bool_t fail;
    /**
     * @brief Inject a busy runtime during failed programming.
     */
    lh_bool_t fail_release;
    /**
     * @brief Reentrant backend programming stop result.
     */
    cnor_status_t during_program;
    /**
     * @brief Reentrant listener stop result.
     */
    cnor_status_t during_tick;
    /**
     * @brief Reentrant backend stop result.
     */
    cnor_status_t during_stop;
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
 * @brief Program the test timer and try a prohibited reentrant detach.
 * @param[in,out] context Fixture state.
 * @param[in] frequency_hz Requested frequency.
 * @return true unless a failure is injected.
 */
static lh_bool_t
program(void *context, lh_u32_t frequency_hz)
{
    struct fixture *f = context;
    ++f->programs;
    f->frequency = frequency_hz;
    f->during_program = cnor_module_timer_stop(f->binding);
    if (f->binding->self && cnor_module_runtime_stop(f->entry) == CNOR_BUSY)
    {
        ++f->pinned;
    }
    if (f->fail_release)
    {
        f->runtime->busy = lh_bool_true;
    }
    return !f->fail;
}

/**
 * @brief Stop the test timer and try a prohibited reentrant detach.
 * @param[in,out] context Fixture state.
 */
static void
stop_timer(void *context)
{
    struct fixture *f = context;
    ++f->stops;
    f->during_stop = cnor_module_timer_stop(f->binding);
    if (f->binding->self && cnor_module_runtime_stop(f->entry) == CNOR_BUSY)
    {
        ++f->pinned;
    }
}

/**
 * @brief Count the module notification and attempt self-detach.
 * @param[in,out] context Fixture state.
 */
static void
tick(void *context)
{
    struct fixture *f = context;
    ++f->ticks;
    f->during_tick = cnor_module_timer_stop(f->binding);
    if (cnor_module_runtime_stop(f->entry) == CNOR_BUSY)
    {
        ++f->pinned;
    }
}

/**
 * @brief Record an unrelated timer listener.
 * @param[in,out] context Fixture state.
 */
static void
other_tick(void *context)
{
    ++((struct fixture *)context)->ticks;
}

/**
 * @brief Exercise a managed active-module timer registration.
 * @param[in,out] test Running test; name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_module_timer_t binding = {0}, second = {0};
    cnor_module_runtime_t runtime;
    struct fixture f = {0};
    f.binding = &binding;
    f.runtime = &runtime;
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, lh_null};
    const cnor_service_t *services[2];
    cnor_module_runtime_entry_t entry = {0};
    f.entry = &entry;
    cnor_module_t module = {CNOR_MODULE_VERSION, 1, lh_null, 0, start, stop, &f};
    cnor_timer_backend_t backend = {program, stop_timer, &f};
    cnor_timer_t timer;
    lh_test_require(test, cnor_module_runtime_init(&runtime, services, 2, &boot));
    lh_test_require(test, cnor_timer_init(&timer, &backend));
    lh_test_require(test, cnor_module_runtime_start(&runtime, &entry, &module) == CNOR_OK);
    if (!strcmp(selected, "failed_start") || !strcmp(selected, "rollback_retry"))
    {
        lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 1, &timer, 0, tick, &f) ==
                                  CNOR_INVALID);
        lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 2, &timer, 100, tick,
                                                      &f) == CNOR_DEPENDENCY);
        lh_test_require(test, !binding.self && !f.programs &&
                                  !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_timer_start(&timer, 100, other_tick, &f));
        lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 1, &timer, 100, tick,
                                                      &f) == CNOR_BUSY);
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        cnor_timer_stop(&timer);
        f.fail = lh_bool_true;
        f.fail_release = !strcmp(selected, "rollback_retry");
        cnor_status_t expected = f.fail_release ? CNOR_RELEASE_FAILED : CNOR_START_FAILED;
        lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 1, &timer, 100, tick,
                                                      &f) == expected);
        lh_test_require(test, !timer.active && !timer.listener && f.programs == 2 && f.stops == 1 &&
                                  f.during_program == CNOR_BUSY && f.pinned == 1);
        if (f.fail_release)
        {
            runtime.busy = lh_bool_false;
            lh_test_require(test, binding.self == &binding && !binding.registered &&
                                      cnor_service_ref_count(&runtime.registry, 0) == 1);
            lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
            lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_OK && f.stops == 1);
        }
        lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
        return;
    }
    lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 1, &timer, 100, tick, &f) ==
                              CNOR_OK);
    lh_test_require(test, f.programs == 1 && f.frequency == 100 && f.during_program == CNOR_BUSY &&
                              !binding.busy);
    lh_test_require(test, cnor_module_timer_start(&second, &runtime, 1, &timer, 200, tick, &f) ==
                              CNOR_BUSY);
    lh_test_require(test, !second.self && cnor_service_ref_count(&runtime.registry, 0) == 1);
    cnor_module_timer_t copied = binding;
    lh_test_require(test, cnor_module_timer_stop(&copied) == CNOR_INVALID);
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY && !f.stopped);
    lh_test_require(test, cnor_timer_notify(&timer) && f.ticks == 1 && f.during_tick == CNOR_BUSY &&
                              binding.registered && !binding.busy);
    if (!strcmp(selected, "mismatch"))
    {
        /* Violate raw-timer ownership deliberately; leave the other listener untouched. */
        cnor_timer_listener_fn_t saved = timer.listener;
        timer.listener = other_tick;
        lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_INVALID);
        lh_test_require(test, timer.active && timer.listener == other_tick && !f.stops &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
        timer.listener = saved;
    }
    if (!strcmp(selected, "release_retry"))
    {
        runtime.busy = lh_bool_true;
        lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_RELEASE_FAILED);
        lh_test_require(test, binding.self == &binding && !binding.registered &&
                                  cnor_service_ref_count(&runtime.registry, 0) == 1);
        lh_test_require(test, !cnor_timer_notify(&timer) && f.stops == 1);
        runtime.busy = lh_bool_false;
        lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_BUSY);
    }
    lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_OK);
    lh_test_require(test, !binding.self && !cnor_service_ref_count(&runtime.registry, 0) &&
                              f.stops == 1 && f.during_stop == CNOR_BUSY && f.pinned == 3);
    lh_test_require(test, !cnor_timer_notify(&timer) && f.ticks == 1);
    lh_test_require(test, cnor_module_runtime_stop(&entry) == CNOR_OK && f.stopped == 1);
    lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_OK && f.stops == 1);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module.timer", "lifetime", run_case),
    lh_test_entry_initializer("module.timer", "failed_start", run_case),
    lh_test_entry_initializer("module.timer", "rollback_retry", run_case),
    lh_test_entry_initializer("module.timer", "mismatch", run_case),
    lh_test_entry_initializer("module.timer", "release_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
