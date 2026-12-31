/**
 * @file
 * @brief Runtime dependency graph ordering, signed policy and rollback tests.
 */
#include "cnor/module/resolver.h"
#include "cnor/module/image/signed/format.h"
#include "cnor/service.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Report failed case assertion.
 * @param[in] x Assertion expression.
 */
#ifndef CHECK
#    define CHECK(x)                                                                               \
        do                                                                                         \
        {                                                                                          \
            if (!(x))                                                                              \
            {                                                                                      \
                fprintf(stderr, "%d: %s\n", __LINE__, #x);                                         \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */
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
    size_t count;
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
    uint32_t id;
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
put(uint8_t *data, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (uint8_t)(value >> (i * 8));
    }
}

/**
 * @brief Construct a signed fixture with a plain dependency.
 * @param[out] data Writable fixture buffer.
 * @param[in] id Module identity.
 * @param[in] dep Required module, zero for none.
 * @return Exact file size.
 */
static size_t
image(uint8_t *data, uint32_t id, uint32_t dep)
{
    size_t size = CNOR_MODULE_IMAGE_HEADER_BYTES + (dep ? 4u : 0u) + 8u;
    memset(data, 0, IMAGE_MAX);
    put(data, CNOR_MODULE_SIGNED_MAGIC);
    put(data + CNOR_MODULE_SIGNED_VERSION_OFFSET, CNOR_MODULE_SIGNED_VERSION);
    put(data + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET, 1);
    put(data + CNOR_MODULE_SIGNED_KEY_OFFSET, 7);
    put(data + CNOR_MODULE_SIGNED_IMAGE_OFFSET, (uint32_t)size);
    put(data + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET, 1);
    uint8_t *inner = data + CNOR_MODULE_SIGNED_HEADER_BYTES;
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
    uint8_t a[IMAGE_MAX];
    /**
     * @brief Root module image.
     */
    uint8_t b[IMAGE_MAX];
    /**
     * @brief First image length.
     */
    size_t a_size;
    /**
     * @brief Root image length.
     */
    size_t b_size;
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
read_source(void *context, const char *locator, uint8_t *bytes, size_t capacity, size_t *size)
{
    source_state_t *source = context;
    ++source->reads;
    lh_bool_t a = !strcmp(locator, "a");
    if (!a && strcmp(locator, "b"))
    {
        return false;
    }
    size_t length = a ? source->a_size : source->b_size;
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
verify(void *context, uint32_t algorithm, uint32_t key, const uint8_t *message, size_t message_size,
       const uint8_t *signature, size_t signature_size)
{
    (void)context;
    return algorithm == 1 && key == 7 && message && message_size && signature_size == 1 &&
           *signature == 0x5a;
}

/**
 * @brief Exercise one resolver regression.
 * @param[in] argc Argument count.
 * @param[in] argv Test case.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    const char *test = argv[1];
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    cnor_module_runtime_t runtime;
    const cnor_service_t *services[4];
    CHECK(cnor_module_runtime_init(&runtime, services, !strcmp(test, "runtime_capacity") ? 2 : 4,
                                   &boot));
    trace_t trace = {{0}, 0};
    fixture_t a = {1, &trace, false, false, 0, 0};
    fixture_t b = {2, &trace, false, false, 0, 0};
    fixture_t c = {3, &trace, false, false, 0, 0};
    uint32_t b_dep = 1, c_deps[] = {2, 1};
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
    uint8_t scratch[IMAGE_MAX];
    lh_bool_t signed_case = !strncmp(test, "signed_", 7);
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
    size_t capacity = 3;
    uint32_t root = 3;
    unsigned exported_value = 42;
    const void *imported = NULL;
    cnor_service_capability_t export = {"test.value", 1, &exported_value};
    cnor_module_bindings_t provider = {NULL, 0, NULL, &export, 1};
    cnor_module_import_t import = {1, "test.value", 1};
    cnor_module_bindings_t consumer = {&import, 1, &imported, NULL, 0};
    if (!strcmp(test, "cycle"))
    {
        b_dep = 3;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(test, "missing"))
    {
        b_dep = 9;
        specs[0].requires_count = 1;
        mc.requires_count = 1;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(test, "capacity"))
    {
        capacity = 2;
        expected = CNOR_CAPACITY;
    }
    else if (!strcmp(test, "runtime_capacity"))
    {
        expected = CNOR_CAPACITY;
    }
    else if (!strcmp(test, "duplicate"))
    {
        specs[2].id = 2;
        expected = CNOR_DUPLICATE;
    }
    else if (!strcmp(test, "import") || !strcmp(test, "version"))
    {
        specs[2].bindings = &provider;
        specs[1].bindings = &consumer;
        if (!strcmp(test, "version"))
        {
            import.version = 2;
            expected = CNOR_DEPENDENCY;
        }
    }
    else if (!strcmp(test, "root_busy"))
    {
        CHECK(cnor_module_runtime_start(&runtime, &existing, &ma) == CNOR_OK);
        root = 1;
        expected = CNOR_BUSY;
    }
    else if (!strcmp(test, "borrowed_version"))
    {
        CHECK(cnor_module_runtime_start_bound(&runtime, &existing, &ma, &provider) == CNOR_OK);
        specs[1].bindings = &consumer;
        import.version = 2;
        expected = CNOR_DEPENDENCY;
    }
    else if (!strcmp(test, "borrowed") || !strcmp(test, "borrowed_failure"))
    {
        CHECK(cnor_module_runtime_start(&runtime, &existing, &ma) == CNOR_OK);
        if (!strcmp(test, "borrowed_failure"))
        {
            c.fail_start = true;
            expected = CNOR_START_FAILED;
        }
    }
    else if (!strcmp(test, "start_failure"))
    {
        c.fail_start = true;
        expected = CNOR_START_FAILED;
    }
    else if (!strcmp(test, "signed_missing_source"))
    {
        expected = CNOR_INVALID;
    }
    else if (!strcmp(test, "signed_tamper"))
    {
        source.b[source.b_size - 1u] = 0;
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(test, "signed_key"))
    {
        specs[0].key = 8;
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(test, "signed_graph"))
    {
        source.b_size = image(source.b, 3, 1);
        expected = CNOR_AUTH_FAILED;
    }
    else if (!strcmp(test, "signed_rollback_retry"))
    {
        c.fail_start = true;
        c.fail_release = true;
        expected = CNOR_RELEASE_FAILED;
    }
    cnor_status_t result = cnor_module_resolver_load(
        &resolver, &runtime, slots, capacity, specs, 3, root,
        signed_case && strcmp(test, "signed_missing_source") ? &reader : NULL,
        signed_case ? scratch : NULL, signed_case ? sizeof(scratch) : 0,
        signed_case ? &verifier : NULL);
    CHECK(result == expected);
    if (!strcmp(test, "root_busy") || !strcmp(test, "borrowed_version"))
    {
        CHECK(trace.count == 1 && runtime.registry.count == 1 && !resolver.self &&
              !runtime.registry.leases && !source.reads);
        CHECK(cnor_module_runtime_stop(&existing) == CNOR_OK);
        return 0;
    }
    if (expected == CNOR_DEPENDENCY || expected == CNOR_DUPLICATE || expected == CNOR_CAPACITY ||
        expected == CNOR_INVALID)
    {
        CHECK(!trace.count && !source.reads && !runtime.registry.count && !resolver.self);
        return 0;
    }
    if (expected == CNOR_RELEASE_FAILED)
    {
        CHECK(resolver.self == &resolver && runtime.registry.count == 2 && c.stages == 1);
        c.fail_release = false;
        CHECK(cnor_module_resolver_unload(&resolver) == CNOR_OK);
        CHECK(!runtime.registry.count && !runtime.registry.leases && trace.count == 4);
        return 0;
    }
    if (expected != CNOR_OK)
    {
        CHECK(!resolver.self); /* Root never completed activation. */
        CHECK(trace.count == (existing.owner ? 3u : 4u));
        CHECK(trace.events[0] == 1 && trace.events[1] == 2 && trace.events[2] == -2);
        if (existing.owner)
        {
            CHECK(runtime.registry.count == 1 && cnor_module_runtime_stop(&existing) == CNOR_OK);
        }
        else
        {
            CHECK(!runtime.registry.count && trace.events[3] == -1);
        }
        CHECK(!runtime.registry.leases);
        return 0;
    }
    CHECK(trace.count == 3 && trace.events[0] == 1 && trace.events[1] == 2 && trace.events[2] == 3);
    CHECK(runtime.registry.count == 3 && resolver.self == &resolver);
    if (!strcmp(test, "import"))
    {
        CHECK(imported == &exported_value);
    }
    if (signed_case)
    {
        CHECK(source.reads == 2 && b.stages == 1 && c.stages == 1);
    }
    cnor_module_resolver_t copied = resolver;
    CHECK(cnor_module_resolver_unload(&copied) == CNOR_INVALID);
    if (!strcmp(test, "lease_retry"))
    {
        cnor_service_lease_t external = {0};
        CHECK(cnor_module_runtime_acquire(&runtime, 3, &external));
        CHECK(cnor_module_resolver_unload(&resolver) == CNOR_BUSY && trace.count == 3);
        CHECK(cnor_service_release(&external));
    }
    if (!strcmp(test, "signed_release_retry"))
    {
        c.fail_release = true;
        CHECK(cnor_module_resolver_unload(&resolver) == CNOR_RELEASE_FAILED);
        CHECK(trace.count == 4 && trace.events[3] == -3 && runtime.registry.count == 2);
        c.fail_release = false;
    }
    if (existing.owner)
    {
        CHECK(cnor_module_runtime_stop(&existing) == CNOR_BUSY);
    }
    CHECK(cnor_module_resolver_unload(&resolver) == CNOR_OK);
    CHECK(!resolver.self && !imported && trace.events[3] == -3 && trace.events[4] == -2);
    if (existing.owner)
    {
        CHECK(trace.count == 5 && runtime.registry.count == 1);
        CHECK(cnor_module_runtime_stop(&existing) == CNOR_OK);
    }
    CHECK(trace.count == 6 && trace.events[5] == -1 && !runtime.registry.count &&
          !runtime.registry.leases);
    CHECK(cnor_module_resolver_unload(&resolver) == CNOR_OK);
    if (!strcmp(test, "reuse"))
    {
        CHECK(cnor_module_resolver_load(&resolver, &runtime, slots, 3, specs, 3, 3, &reader,
                                        scratch, sizeof(scratch), &verifier) == CNOR_OK);
        CHECK(cnor_module_resolver_unload(&resolver) == CNOR_OK);
        CHECK(trace.count == 12 && !runtime.registry.count && !runtime.registry.leases);
    }
    return 0;
}
