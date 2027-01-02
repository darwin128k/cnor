/**
 * @file
 * @brief Runtime dependency graph ordering, signed policy and rollback tests.
 */
#include "cnor/module/resolver.h"
#include "cnor/module/irq.h"
#include "cnor/module/timer.h"
#include "cnor/module/deadline.h"
#include "cnor/module/task.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"
#include "cnor/timer.h"
#include "cnor/irq.h"
#include "cnor/load/source/memory.h"
#include "cnor/module/image/signed/format.h"
#include "cnor/service.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Test trace capacity.
 */
#ifndef TRACE_MAX
#    define TRACE_MAX 32u
#endif /* TRACE_MAX */
/**
 * @brief Maximum test image buffer in bytes.
 */
#ifndef IMAGE_MAX
#    define IMAGE_MAX 256u
#endif /* IMAGE_MAX */

/**
 * @brief Ordered test callback history.
 */
struct trace
{
    /**
     * @brief Recorded activation and shutdown identities.
     */
    int events[TRACE_MAX];
    /**
     * @brief Current event count.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for one trace.
 */
typedef struct trace trace_t;

/**
 * @brief Per-module test native state.
 */
struct fixture
{
    /**
     * @brief Module identity.
     */
    lh_u32_t id;
    /**
     * @brief Shared callback trace.
     */
    trace_t *trace;
    /**
     * @brief Inject start failure.
     */
    lh_bool_t fail_start;
    /**
     * @brief Inject release failure.
     */
    lh_bool_t fail_release;
    /**
     * @brief Count native stage attempts.
     */
    unsigned stages;
    /**
     * @brief Count native release attempts.
     */
    unsigned releases;
};
/**
 * @brief Alias for a test module context.
 */
typedef struct fixture fixture_t;

/**
 * @brief Append a callback event.
 * @param[in,out] f Fixture state.
 * @param[in] event Signed event identity.
 */
static void
record(fixture_t *f, int event)
{
    if (f->trace->count < TRACE_MAX)
    {
        f->trace->events[f->trace->count++] = event;
    }
}

/**
 * @brief Start one fixture.
 * @param[in,out] context Fixture state.
 * @param[in] boot Boot contract.
 * @return Activation status.
 */
static cnor_status_t
start(void *context, const cnor_boot_info_t *boot)
{
    fixture_t *f = context;
    if (!boot || f->fail_start)
    {
        return CNOR_START_FAILED;
    }
    record(f, (int)f->id);
    return CNOR_OK;
}

/**
 * @brief Stop one fixture.
 * @param[in,out] context Fixture state.
 */
static void
stop(void *context)
{
    fixture_t *f = context;
    record(f, -(int)f->id);
}

/**
 * @brief Stage validated fixture code without executing machine instructions.
 * @param[in,out] context Fixture state.
 * @param[in] view Validated native view.
 * @param[out] start_fn Module start callback.
 * @param[out] stop_fn Module stop callback.
 * @return true on matching image.
 */
static lh_bool_t
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start_fn,
      cnor_module_stop_fn_t *stop_fn)
{
    fixture_t *f = context;
    ++f->stages;
    *start_fn = start;
    *stop_fn = stop;
    return view->id == f->id && view->payload_size == 8;
}

/**
 * @brief Release test code ownership.
 * @param[in,out] context Fixture state.
 * @return true after successful release.
 */
static lh_bool_t
release(void *context)
{
    fixture_t *f = context;
    ++f->releases;
    return !f->fail_release;
}

/**
 * @brief Encode one little-endian fixture word.
 * @param[out] data Four writable bytes.
 * @param[in] value Test value.
 */
static void
put(lh_u8_t *data, lh_u32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * 8));
    }
}

/**
 * @brief Construct a signed fixture with a plain dependency.
 * @param[out] data Writable fixture buffer.
 * @param[in] id Module identity.
 * @param[in] dep Required module, zero for none.
 * @return Exact file size.
 */
static lh_usize_t
image(lh_u8_t *data, lh_u32_t id, lh_u32_t dep)
{
    lh_usize_t size = CNOR_MODULE_IMAGE_HEADER_BYTES + (dep ? 4u : 0u) + 8u;
    memset(data, 0, IMAGE_MAX);
    put(data, CNOR_MODULE_SIGNED_MAGIC);
    put(data + CNOR_MODULE_SIGNED_VERSION_OFFSET, CNOR_MODULE_SIGNED_VERSION);
    put(data + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET, 1);
    put(data + CNOR_MODULE_SIGNED_KEY_OFFSET, 7);
    put(data + CNOR_MODULE_SIGNED_IMAGE_OFFSET, (lh_u32_t)size);
    put(data + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET, 1);
    lh_u8_t *inner = data + CNOR_MODULE_SIGNED_HEADER_BYTES;
    put(inner, CNOR_MODULE_IMAGE_MAGIC);
    put(inner + CNOR_MODULE_IMAGE_FORMAT_OFFSET, CNOR_MODULE_IMAGE_FORMAT);
    put(inner + CNOR_MODULE_IMAGE_ABI_OFFSET, CNOR_MODULE_VERSION);
    put(inner + CNOR_MODULE_IMAGE_MACHINE_OFFSET, 40);
    put(inner + CNOR_MODULE_IMAGE_ID_OFFSET, id);
    put(inner + CNOR_MODULE_IMAGE_REQUIRES_OFFSET, dep ? 1u : 0u);
    put(inner + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET, 8);
    put(inner + CNOR_MODULE_IMAGE_STOP_OFFSET, 4);
    if (dep)
    {
        put(inner + CNOR_MODULE_IMAGE_HEADER_BYTES, dep);
    }
    data[CNOR_MODULE_SIGNED_HEADER_BYTES + size] = 0x5a;
    return CNOR_MODULE_SIGNED_HEADER_BYTES + size + 1u;
}

/**
 * @brief Test source with two independently selectable native images.
 */
struct source_state
{
    /**
     * @brief First module image.
     */
    lh_u8_t a[IMAGE_MAX];
    /**
     * @brief Root module image.
     */
    lh_u8_t b[IMAGE_MAX];
    /**
     * @brief First image length.
     */
    lh_usize_t a_size;
    /**
     * @brief Root image length.
     */
    lh_usize_t b_size;
    /**
     * @brief Read count.
     */
    unsigned reads;
};
/**
 * @brief Alias for signed fixture source.
 */
typedef struct source_state source_state_t;

/**
 * @brief Read selected complete fixture bytes.
 * @param[in,out] context Source state.
 * @param[in] locator Trusted locator.
 * @param[out] bytes Destination buffer.
 * @param[in] capacity Buffer capacity.
 * @param[out] size Exact bytes read.
 * @return true after successful complete read.
 */
static lh_bool_t
read_source(void *context, const char *locator, lh_u8_t *bytes, lh_usize_t capacity,
            lh_usize_t *size)
{
    source_state_t *source = context;
    ++source->reads;
    lh_bool_t a = !strcmp(locator, "a");
    if (!a && strcmp(locator, "b"))
    {
        return false;
    }
    lh_usize_t length = a ? source->a_size : source->b_size;
    if (length > capacity)
    {
        return false;
    }
    memcpy(bytes, a ? source->a : source->b, length);
    *size = length;
    return true;
}

/**
 * @brief Fake signature verifier for graph control-flow testing.
 * @param[in,out] context Source state, unused.
 * @param[in] algorithm Test algorithm.
 * @param[in] key Test trusted key.
 * @param[in] message Signed message bytes.
 * @param[in] message_size Message length.
 * @param[in] signature Fake signature.
 * @param[in] signature_size Signature length.
 * @return true for test policy; this is not cryptographic verification.
 */
static lh_bool_t
verify(void *context, lh_u32_t algorithm, lh_u32_t key, const lh_u8_t *message,
       lh_usize_t message_size, const lh_u8_t *signature, lh_usize_t signature_size)
{
    (void)context;
    return algorithm == 1 && key == 7 && message && message_size && signature_size == 1 &&
           *signature == 0x5a;
}

/**
 * @brief Record one delivered interrupt or completion.
 * @param[in,out] context Counter.
 * @param[in] source Controller-local source.
 */
static void
irq_count(void *context, lh_u32_t source)
{
    (void)source;
    ++*(unsigned *)context;
}

/**
 * @brief Accept a nonzero timer frequency.
 * @param[in,out] context Borrowed counter, unused during programming.
 * @param[in] frequency_hz Requested frequency.
 * @return true for nonzero frequency.
 */
static lh_bool_t
timer_program(void *context, lh_u32_t frequency_hz)
{
    (void)context;
    return frequency_hz != 0;
}

/**
 * @brief Count a timer callback or stop.
 * @param[in,out] context Counter.
 */
static void
timer_count(void *context)
{
    ++*(unsigned *)context;
}

/**
 * @brief Count one deadline notification.
 * @param[in,out] context Counter.
 * @param[in] now Current logical time.
 */
static void
deadline_count(void *context, lh_u64_t now)
{
    (void)now;
    ++*(unsigned *)context;
}

/**
 * @brief Finish a synthetic module task.
 * @param[in,out] context Counter.
 * @return Finished.
 */
static cnor_task_result_t
task_count(void *context)
{
    ++*(unsigned *)context;
    return CNOR_TASK_FINISHED;
}

/**
 * @brief Exercise one resolver regression.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    cnor_module_runtime_t runtime;
    const cnor_service_t *services[4];
    lh_test_require(test,
                    cnor_module_runtime_init(&runtime, services,
                                             !strcmp(selected, "runtime_capacity") ? 2 : 4, &boot));
    trace_t trace = {{0}, 0};
    fixture_t a = {1, &trace, false, false, 0, 0};
    fixture_t b = {2, &trace, false, false, 0, 0};
    fixture_t c = {3, &trace, false, false, 0, 0};
    lh_u32_t b_dep = 1, c_deps[] = {2, 1};
    cnor_module_t ma = {CNOR_MODULE_VERSION, 1, NULL, 0, start, stop, &a};
    cnor_module_t mb = {CNOR_MODULE_VERSION, 2, &b_dep, 1, start, stop, &b};
    cnor_module_t mc = {CNOR_MODULE_VERSION, 3, c_deps, 2, start, stop, &c};
    cnor_module_resolver_spec_t specs[] = {{3, c_deps, 2, NULL, &mc, NULL, 0, 0, NULL, NULL},
                                           {2, &b_dep, 1, NULL, &mb, NULL, 0, 0, NULL, NULL},
                                           {1, NULL, 0, NULL, &ma, NULL, 0, 0, NULL, NULL}};
    cnor_module_resolver_slot_t slots[3] = {0};
    cnor_module_resolver_t resolver = {0};
    cnor_module_runtime_entry_t existing = {0};
    source_state_t source = {0};
    source.a_size = image(source.a, 2, 1);
    source.b_size = image(source.b, 3, 2);
    cnor_module_source_t reader = {read_source, &source};
    cnor_module_verifier_t verifier = {verify, NULL};
    cnor_module_image_backend_t backend_b = {40, 4, stage, release, &b};
    cnor_module_image_backend_t backend_c = {40, 4, stage, release, &c};
    lh_u8_t scratch[IMAGE_MAX];
    lh_bool_t signed_case = !strncmp(selected, "signed_", 7);
    if (signed_case)
    {
        specs[0].requires_count = 1;
        specs[0].builtin = NULL;
        specs[0].locator = "b";
        specs[0].algorithm = 1;
        specs[0].key = 7;
        specs[0].backend = &backend_c;
        specs[0].context = &c;
        specs[1].builtin = NULL;
        specs[1].locator = "a";
        specs[1].algorithm = 1;
        specs[1].key = 7;
        specs[1].backend = &backend_b;
        specs[1].context = &b;
    }
    cnor_status_t expected = CNOR_OK;
    lh_usize_t capacity = 3;
    lh_u32_t root = 3;
    unsigned exported_value = 42;
    const void *imported = NULL;
    cnor_service_capability_t export = {"test.value", 1, &exported_value};
    cnor_module_bindings_t provider = {NULL, 0, NULL, &export, 1};
    cnor_module_import_t import = {1, "test.value", 1};
    cnor_module_bindings_t consumer = {&import, 1, &imported, NULL, 0};
    if (!strcmp(selected, "cycle"))
    {
        b_dep = 3;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(selected, "missing"))
    {
        b_dep = 9;
        specs[0].requires_count = 1;
        mc.requires_count = 1;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(selected, "capacity"))
    {
        capacity = 2;
        expected = CNOR_CAPACITY;
    }
    else if (!strcmp(selected, "runtime_capacity"))
    {
        expected = CNOR_CAPACITY;
    }
    else if (!strcmp(selected, "duplicate"))
    {
        specs[2].id = 2;
        expected = CNOR_DUPLICATE;
    }
    else if (!strcmp(selected, "import") || !strcmp(selected, "version"))
    {
        specs[2].bindings = &provider;
        specs[1].bindings = &consumer;
        if (!strcmp(selected, "version"))
        {
            import.version = 2;
            expected = CNOR_DEPENDENCY;
        }
    }
    else if (!strcmp(selected, "root_busy"))
    {
        lh_test_require(test, cnor_module_runtime_start(&runtime, &existing, &ma) == CNOR_OK);
        root = 1;
        expected = CNOR_BUSY;
    }
    else if (!strcmp(selected, "borrowed_version"))
    {
        lh_test_require(
            test, cnor_module_runtime_start_bound(&runtime, &existing, &ma, &provider) == CNOR_OK);
        specs[1].bindings = &consumer;
        import.version = 2;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(selected, "borrowed") || !strcmp(selected, "borrowed_failure"))
    {
        lh_test_require(test, cnor_module_runtime_start(&runtime, &existing, &ma) == CNOR_OK);
        if (!strcmp(selected, "borrowed_failure"))
        {
            c.fail_start = true;
            expected = CNOR_START_FAILED;
        }
    }
    else if (!strcmp(selected, "start_failure"))
    {
        c.fail_start = true;
        expected = CNOR_START_FAILED;
    }
    else if (!strcmp(selected, "signed_missing_source"))
    {
        expected = CNOR_INVALID;
    }
    else if (!strcmp(selected, "signed_tamper") || !strcmp(selected, "signed_memory_tamper"))
    {
        source.b[source.b_size - 1u] = 0;
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(selected, "signed_key"))
    {
        specs[0].key = 8;
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(selected, "signed_graph"))
    {
        source.b_size = image(source.b, 3, 1);
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(selected, "signed_rollback_retry"))
    {
        c.fail_start = true;
        c.fail_release = true;
        expected = CNOR_RELEASE_FAILED;
    }
    cnor_load_source_memory_t memory_source;
    const cnor_load_source_memory_entry_t images[] = {
        {"a", source.a, source.a_size},
        {"b", source.b, source.b_size},
    };
    lh_bool_t use_memory = !strncmp(selected, "signed_memory_", 14);
    if (use_memory)
    {
        lh_usize_t image_count = 2;
        if (!strcmp(selected, "signed_memory_missing"))
        {
            image_count = 1;
            expected = CNOR_LOAD_FAILED;
        }
        lh_test_require(test, cnor_load_source_memory_init(&memory_source, images, image_count));
    }
    const cnor_module_source_t *selected_source = use_memory ? &memory_source.source : &reader;
    cnor_status_t result = cnor_module_resolver_load(
        &resolver, &runtime, slots, capacity, specs, 3, root,
        signed_case && strcmp(selected, "signed_missing_source") ? selected_source : NULL,
        signed_case ? scratch : NULL, signed_case ? sizeof(scratch) : 0,
        signed_case ? &verifier : NULL);
    lh_test_require(test, result == expected);
    if (!strcmp(selected, "root_busy") || !strcmp(selected, "borrowed_version"))
    {
        lh_test_require(test, trace.count == 1 && runtime.registry.count == 1 && !resolver.self &&
                                  !cnor_service_ref_count(&runtime.registry, 0) && !source.reads);
        lh_test_require(test, cnor_module_runtime_stop(&existing) == CNOR_OK);
        return;
    }
    if (expected == CNOR_DEPENDENCY || expected == CNOR_DUPLICATE || expected == CNOR_CAPACITY ||
        expected == CNOR_INVALID)
    {
        lh_test_require(test,
                        !trace.count && !source.reads && !runtime.registry.count && !resolver.self);
        return;
    }
    if (expected == CNOR_RELEASE_FAILED)
    {
        lh_test_require(test,
                        resolver.self == &resolver && runtime.registry.count == 2 && c.stages == 1);
        c.fail_release = false;
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_OK);
        lh_test_require(test, !runtime.registry.count &&
                                  !cnor_service_ref_count(&runtime.registry, 0) &&
                                  trace.count == 4);
        return;
    }
    if (expected != CNOR_OK)
    {
        if (use_memory)
        {
            lh_test_require(test, b.stages == 1 && b.releases == 1 && !c.stages);
        }
        lh_test_require(test, !resolver.self); /* Root never completed activation. */
        lh_test_require(test, trace.count == (existing.owner ? 3u : 4u));
        lh_test_require(test,
                        trace.events[0] == 1 && trace.events[1] == 2 && trace.events[2] == -2);
        if (existing.owner)
        {
            lh_test_require(test, runtime.registry.count == 1 &&
                                      cnor_module_runtime_stop(&existing) == CNOR_OK);
        }
        else
        {
            lh_test_require(test, !runtime.registry.count && trace.events[3] == -1);
        }
        lh_test_require(test, !cnor_service_ref_count(&runtime.registry, 0));
        return;
    }
    lh_test_require(test, trace.count == 3 && trace.events[0] == 1 && trace.events[1] == 2 &&
                              trace.events[2] == 3);
    lh_test_require(test, runtime.registry.count == 3 && resolver.self == &resolver);
    if (!strcmp(selected, "import"))
    {
        lh_test_require(test, imported == &exported_value);
    }
    if (signed_case)
    {
        lh_test_require(test,
                        source.reads == (use_memory ? 0u : 2u) && b.stages == 1 && c.stages == 1);
    }
    cnor_module_resolver_t copied = resolver;
    lh_test_require(test, cnor_module_resolver_unload(&copied) == CNOR_INVALID);
    if (!strcmp(selected, "signed_irq_lease"))
    {
        cnor_module_irq_t binding = {0};
        cnor_irq_dispatcher_t dispatcher;
        cnor_irq_slot_t irq_slots[1];
        unsigned count = 0;
        lh_test_require(test, cnor_irq_init(&dispatcher, irq_slots, 1, irq_count, &count));
        lh_test_require(test, cnor_module_irq_bind(&binding, &runtime, 3, &dispatcher, 0, irq_count,
                                                   &count) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_BUSY);
        lh_test_require(test, trace.count == 3 && !b.releases && !c.releases &&
                                  runtime.registry.count == 3);
        lh_test_require(test, cnor_irq_dispatch(&dispatcher, 0) && count == 2);
        lh_test_require(test, cnor_module_irq_unbind(&binding) == CNOR_OK);
        lh_test_require(test, !cnor_irq_dispatch(&dispatcher, 0) && count == 3);
    }
    if (!strcmp(selected, "signed_timer_lease"))
    {
        cnor_module_timer_t binding = {0};
        cnor_timer_t timer;
        unsigned count = 0;
        cnor_timer_backend_t backend = {timer_program, timer_count, &count};
        lh_test_require(test, cnor_timer_init(&timer, &backend));
        lh_test_require(test, cnor_module_timer_start(&binding, &runtime, 3, &timer, 100,
                                                      timer_count, &count) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_BUSY);
        lh_test_require(test, trace.count == 3 && !b.releases && !c.releases &&
                                  runtime.registry.count == 3);
        lh_test_require(test, cnor_timer_notify(&timer) && count == 1);
        lh_test_require(test, cnor_module_timer_stop(&binding) == CNOR_OK);
        lh_test_require(test, !cnor_timer_notify(&timer) && count == 2);
    }
    if (!strcmp(selected, "signed_deadline_lease"))
    {
        cnor_module_deadline_t binding = {0};
        cnor_deadline_queue_t queue;
        cnor_deadline_slot_t slot;
        unsigned count = 0;
        lh_test_require(test, cnor_deadline_init(&queue, &slot, 1, 0));
        lh_test_require(test, cnor_module_deadline_schedule(&binding, &runtime, 3, &queue, 2,
                                                            deadline_count, &count) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_BUSY);
        lh_test_require(test, trace.count == 3 && !b.releases && !c.releases &&
                                  runtime.registry.count == 3);
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && count == 1 && !binding.self);
        lh_test_require(test, cnor_deadline_advance(&queue, 2) && count == 1);
    }
    if (!strcmp(selected, "signed_task_lease"))
    {
        cnor_module_task_t binding = {0};
        cnor_scheduler_t scheduler;
        cnor_task_slot_t slot;
        unsigned count = 0;
        lh_test_require(test, cnor_scheduler_init(&scheduler, &slot, 1));
        lh_test_require(test, cnor_module_task_add(&binding, &runtime, 3, &scheduler, task_count,
                                                   &count) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_BUSY);
        lh_test_require(test, trace.count == 3 && !b.releases && !c.releases);
        lh_test_require(test,
                        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && count == 1);
        lh_test_require(test, cnor_module_task_detach(&binding) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_BUSY);
        lh_test_require(test, trace.count == 3 && !b.releases && !c.releases);
        lh_test_require(test, cnor_module_task_release(&binding) == CNOR_OK);
        lh_test_require(test, cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE && count == 1);
    }
    if (!strcmp(selected, "lease_retry"))
    {
        cnor_service_lease_t external = {0};
        lh_test_require(test, cnor_module_runtime_acquire(&runtime, 3, &external));
        lh_test_require(test,
                        cnor_module_resolver_unload(&resolver) == CNOR_BUSY && trace.count == 3);
        lh_test_require(test, cnor_service_release(&external));
    }
    if (!strcmp(selected, "signed_release_retry"))
    {
        c.fail_release = true;
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_RELEASE_FAILED);
        lh_test_require(test,
                        trace.count == 4 && trace.events[3] == -3 && runtime.registry.count == 2);
        c.fail_release = false;
    }
    if (existing.owner)
    {
        lh_test_require(test, cnor_module_runtime_stop(&existing) == CNOR_BUSY);
    }
    lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_OK);
    lh_test_require(test,
                    !resolver.self && !imported && trace.events[3] == -3 && trace.events[4] == -2);
    if (existing.owner)
    {
        lh_test_require(test, trace.count == 5 && runtime.registry.count == 1);
        lh_test_require(test, cnor_module_runtime_stop(&existing) == CNOR_OK);
    }
    lh_test_require(test, trace.count == 6 && trace.events[5] == -1 && !runtime.registry.count &&
                              !cnor_service_ref_count(&runtime.registry, 0));
    lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_OK);
    if (!strcmp(selected, "reuse"))
    {
        lh_test_require(test, cnor_module_resolver_load(&resolver, &runtime, slots, 3, specs, 3, 3,
                                                        &reader, scratch, sizeof(scratch),
                                                        &verifier) == CNOR_OK);
        lh_test_require(test, cnor_module_resolver_unload(&resolver) == CNOR_OK);
        lh_test_require(test, trace.count == 12 && !runtime.registry.count &&
                                  !cnor_service_ref_count(&runtime.registry, 0));
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module_resolver", "order", run_case),
    lh_test_entry_initializer("module_resolver", "cycle", run_case),
    lh_test_entry_initializer("module_resolver", "missing", run_case),
    lh_test_entry_initializer("module_resolver", "capacity", run_case),
    lh_test_entry_initializer("module_resolver", "runtime_capacity", run_case),
    lh_test_entry_initializer("module_resolver", "duplicate", run_case),
    lh_test_entry_initializer("module_resolver", "import", run_case),
    lh_test_entry_initializer("module_resolver", "version", run_case),
    lh_test_entry_initializer("module_resolver", "borrowed", run_case),
    lh_test_entry_initializer("module_resolver", "borrowed_failure", run_case),
    lh_test_entry_initializer("module_resolver", "borrowed_version", run_case),
    lh_test_entry_initializer("module_resolver", "root_busy", run_case),
    lh_test_entry_initializer("module_resolver", "start_failure", run_case),
    lh_test_entry_initializer("module_resolver", "lease_retry", run_case),
    lh_test_entry_initializer("module_resolver", "reuse", run_case),
    lh_test_entry_initializer("module_resolver", "signed_chain", run_case),
    lh_test_entry_initializer("module_resolver", "signed_irq_lease", run_case),
    lh_test_entry_initializer("module_resolver", "signed_timer_lease", run_case),
    lh_test_entry_initializer("module_resolver", "signed_deadline_lease", run_case),
    lh_test_entry_initializer("module_resolver", "signed_task_lease", run_case),
    lh_test_entry_initializer("module_resolver", "signed_memory_chain", run_case),
    lh_test_entry_initializer("module_resolver", "signed_memory_tamper", run_case),
    lh_test_entry_initializer("module_resolver", "signed_memory_missing", run_case),
    lh_test_entry_initializer("module_resolver", "signed_key", run_case),
    lh_test_entry_initializer("module_resolver", "signed_graph", run_case),
    lh_test_entry_initializer("module_resolver", "signed_tamper", run_case),
    lh_test_entry_initializer("module_resolver", "signed_missing_source", run_case),
    lh_test_entry_initializer("module_resolver", "signed_release_retry", run_case),
    lh_test_entry_initializer("module_resolver", "signed_rollback_retry", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
