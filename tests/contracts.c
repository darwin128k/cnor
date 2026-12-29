#include "cnor/kernel.h"
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "line %d: %s\n", __LINE__, #x); return 1; } } while (0)

static unsigned events[16];
static size_t event_count;
struct state { unsigned id; int fail; };
static int start(void *ctx, const struct cnor_boot_info *boot)
{
    struct state *state = ctx;
    if (!boot || state->fail)
        return CNOR_START_FAILED;
    events[event_count++] = state->id;
    return CNOR_OK;
}
static void stop(void *ctx)
{
    struct state *state = ctx;
    events[event_count++] = 100u + state->id;
}
int main(int argc, char **argv)
{
    struct cnor_memory_range memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    struct cnor_boot_info boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    const struct cnor_module *storage[3] = {NULL};
    struct cnor_module_session session = {storage, 3, 0};
    struct state sa = {1, 0}, sb = {2, 0};
    uint32_t req_a = 1, req_b = 2, req_missing = 3;
    struct cnor_module a = {CNOR_MODULE_VERSION, 1, NULL, 0, start, stop, &sa};
    struct cnor_module b = {CNOR_MODULE_VERSION, 2, &req_a, 1, start, stop, &sb};
    const struct cnor_module *modules[] = {&b, &a};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "headless")) {
        CHECK(cnor_kernel_enter(&boot, &session, NULL, 0) == CNOR_OK);
        CHECK(session.count == 0);
    } else if (!strcmp(argv[1], "boot_invalid")) {
        memory.base = UINT64_MAX - 2;
        CHECK(!cnor_boot_validate(&boot));
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_INVALID);
        CHECK(event_count == 0);
    } else if (!strcmp(argv[1], "framebuffer")) {
        struct cnor_framebuffer fb = {0x400000, 800u*600u*4u, 800, 600, 3200, CNOR_PIXEL_RGBX8888};
        boot.framebuffer = &fb;
        CHECK(cnor_boot_validate(&boot));
        --fb.stride;
        CHECK(!cnor_boot_validate(&boot));
    } else if (!strcmp(argv[1], "order")) {
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_OK);
        CHECK(event_count == 2 && events[0] == 1 && events[1] == 2);
        cnor_modules_stop(&session);
        CHECK(event_count == 4 && events[2] == 102 && events[3] == 101 && !session.count);
    } else if (!strcmp(argv[1], "missing")) {
        b.requires = &req_missing;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        CHECK(event_count == 0);
    } else if (!strcmp(argv[1], "cycle")) {
        a.requires = &req_b; a.requires_count = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DEPENDENCY);
        CHECK(!session.count && event_count == 0);
    } else if (!strcmp(argv[1], "duplicate")) {
        b.id = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_DUPLICATE);
    } else if (!strcmp(argv[1], "failure")) {
        sb.fail = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_START_FAILED);
        CHECK(!session.count && event_count == 2 && events[0] == 1 && events[1] == 101);
    } else if (!strcmp(argv[1], "capacity")) {
        session.capacity = 1;
        CHECK(cnor_kernel_enter(&boot, &session, modules, 2) == CNOR_CAPACITY);
        CHECK(event_count == 0);
    } else {
        return 2;
    }
    return 0;
}
