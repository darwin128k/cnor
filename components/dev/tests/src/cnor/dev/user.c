/**
 * @file
 * @brief Hosted checked user-copy and bounded display/input operation tests.
 */
#include "cnor/dev/user/display.h"
#include "cnor/dev/user/input.h"
#include "cnor/dev/user/abi.h"
#include "cnor/dev/display.h"
#include "cnor/dev/input/source.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Mock page mapping and operation observations.
 */
struct cnor_test_user_memory
{
    /**
     * @brief Whether the second page is mapped to the owned frame.
     */
    lh_bool_t second;
    /**
     * @brief Whether mappings are user readable.
     */
    lh_bool_t user;
    /**
     * @brief Whether the first page was replaced by a foreign frame.
     */
    lh_bool_t foreign;
    /**
     * @brief Native read invocation count.
     */
    lh_u32_t reads;
    /**
     * @brief Display invocation count.
     */
    lh_u32_t presents;
    /**
     * @brief Fixed user wire request.
     */
    lh_u8_t bytes[20];
    /**
     * @brief Next input status.
     */
    cnor_dev_input_status_t input;
};
/**
 * @brief Alias for the mock operation context.
 */
typedef struct cnor_test_user_memory cnor_test_user_memory_t;

/**
 * @brief Resolve only the test's two virtual pages.
 * @param[in,out] context Mock state.
 * @param[in] address Requested page base.
 * @param[out] mapping Resolved mapping.
 * @return true on a present mapping.
 */
static lh_bool_t
lookup(void *context, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    cnor_test_user_memory_t *m = context;
    if (address != 0x1000 && !(address == 0x2000 && m->second))
    {
        return false;
    }
    mapping->physical = address == 0x1000 ? (m->foreign ? 0x9000 : 0x5000) : 0x6000;
    mapping->user = m->user;
    mapping->writable = false;
    return true;
}

/**
 * @brief Reject unused map operations in this read-only test.
 * @param[in,out] context Mock state.
 * @param[in] address Virtual page base.
 * @param[in] physical Physical page base.
 * @param[in] writable Write permission.
 * @param[in] user User visibility.
 * @return false, no mapping made.
 */
static lh_bool_t
map(void *context, lh_u64_t address, lh_u64_t physical, lh_bool_t writable, lh_bool_t user)
{
    (void)context;
    (void)address;
    (void)physical;
    (void)writable;
    (void)user;
    return false;
}

/**
 * @brief Reject unused unmap operations.
 * @param[in,out] context Mock state.
 * @param[in] address Virtual page base.
 * @return false.
 */
static lh_bool_t
unmap(void *context, lh_u64_t address)
{
    (void)context;
    (void)address;
    return false;
}

/**
 * @brief Record one validated read and copy fixture bytes.
 * @param[in,out] context Mock state.
 * @param[in] address Validated virtual address.
 * @param[out] destination Kernel output.
 * @param[in] size Requested size.
 * @return true for a supported read.
 */
static lh_bool_t
read(void *context, lh_u32_t address, lh_u8_t *destination, lh_usize_t size)
{
    (void)address;
    cnor_test_user_memory_t *m = context;
    ++m->reads;
    if (size > sizeof(m->bytes))
    {
        return false;
    }
    memcpy(destination, m->bytes, size);
    return true;
}

/**
 * @brief Check a real validated rectangle and its packed RGB565 contents.
 * @param[in,out] context Mock state.
 * @param[in] region Requested rectangle.
 * @param[in] image Prepared packed pixels.
 * @return true for expected rectangle and color.
 */
static lh_bool_t
present(void *context, const cnor_dev_display_region_t *region,
        const cnor_dev_display_image_t *image)
{
    cnor_test_user_memory_t *m = context;
    ++m->presents;
    return region->x == 1 && region->y == 2 && region->width == 2 && region->height == 2 &&
           image->size == 8 && image->stride == 4 && image->pixels[0] == 0x1f &&
           image->pixels[1] == 0xf8 && image->pixels[6] == 0x1f && image->pixels[7] == 0xf8;
}

/**
 * @brief Return a single normalized mock event or status.
 * @param[in,out] context Mock state.
 * @param[out] event Writable event.
 * @return Selected status.
 */
static cnor_dev_input_status_t
poll(void *context, cnor_dev_input_event_t *event)
{
    cnor_test_user_memory_t *m = context;
    if (m->input == CNOR_DEV_INPUT_EVENT)
    {
        event->key = CNOR_DEV_INPUT_KEY_UP;
        event->action = CNOR_DEV_INPUT_ACTION_PRESS;
    }
    return m->input;
}

/**
 * @brief Run selected security and operation tests.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_test_user_memory_t memory = {0};
    memory.second = true;
    memory.user = true;
    cnor_virtual_backend_t backend = {map, unmap, lookup, &memory};
    cnor_virtual_t space;
    lh_test_require(test, cnor_virtual_init(&space, 4096, &backend));
    cnor_process_page_t owned[] = {{0x1000, 0x5000, true}, {0x2000, 0x6000, true}};
    cnor_process_pages_t pages = {0};
    pages.space = &space;
    pages.slots = owned;
    pages.count = 2;
    pages.page_bytes = 4096;
    lh_u8_t copied[20], scratch[8];
    memory.bytes[0] = 1;
    memory.bytes[4] = 2;
    memory.bytes[8] = 2;
    memory.bytes[12] = 2;
    memory.bytes[16] = 0x1f;
    memory.bytes[17] = 0xf8;
    cnor_dev_user_display_t binding = {&pages, read, &memory, scratch, sizeof(scratch)};
    cnor_dev_display_t display = {{8, 8, CNOR_PIXEL_RGB565}, present, &memory};
    cnor_dev_input_source_t source = {poll, &memory};
    if (!strcmp(selected, "cross_page"))
    {
        lh_test_require(
            test, cnor_user_memory_read(&pages, read, &memory, 0x1ff8, copied, sizeof(copied)));
        lh_test_require(test, memory.reads == 1 && copied[16] == 0x1f);
        memory.second = false;
        lh_test_require(
            test, !cnor_user_memory_read(&pages, read, &memory, 0x1ff8, copied, sizeof(copied)));
        lh_test_require(test, memory.reads == 1);
    }
    else if (!strcmp(selected, "foreign"))
    {
        memory.foreign = true;
        lh_test_require(
            test, !cnor_user_memory_read(&pages, read, &memory, 0x1010, copied, sizeof(copied)));
        memory.foreign = false;
        memory.user = false;
        lh_test_require(
            test, !cnor_user_memory_read(&pages, read, &memory, 0x1010, copied, sizeof(copied)));
        lh_test_require(test, !memory.reads);
    }
    else if (!strcmp(selected, "bounds"))
    {
        lh_test_require(test,
                        !cnor_user_memory_read(&pages, read, &memory, UINT32_MAX - 4, copied, 20));
        lh_test_require(test, !cnor_user_memory_read(&pages, read, &memory, 0x1000, copied, 0));
        lh_test_require(test, !memory.reads);
    }
    else if (!strcmp(selected, "fill"))
    {
        lh_test_require(test,
                        cnor_dev_user_fill(&binding, &display, 0x1ff8).status == CNOR_SYSCALL_OK);
        lh_test_require(test, memory.reads == 1 && memory.presents == 1);
        memory.bytes[8] = 9;
        lh_test_require(test, cnor_dev_user_fill(&binding, &display, 0x1000).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, memory.presents == 1);
        memory.bytes[8] = 3;
        lh_test_require(test, cnor_dev_user_fill(&binding, &display, 0x1000).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, memory.presents == 1);
        memory.bytes[8] = 2;
        memory.bytes[18] = 1;
        lh_test_require(test, cnor_dev_user_fill(&binding, &display, 0x1000).status ==
                                  CNOR_SYSCALL_DENIED);
        lh_test_require(test, memory.presents == 1);
    }
    else if (!strcmp(selected, "input"))
    {
        memory.input = CNOR_DEV_INPUT_EVENT;
        lh_test_require(test, cnor_dev_user_input(NULL, &source, 1).status == CNOR_SYSCALL_DENIED);
        lh_test_require(test,
                        cnor_dev_user_input(NULL, &source, 0).value ==
                            ((CNOR_DEV_INPUT_ACTION_PRESS << CNOR_DEV_USER_INPUT_ACTION_SHIFT) |
                             CNOR_DEV_INPUT_KEY_UP));
        memory.input = CNOR_DEV_INPUT_EMPTY;
        lh_test_require(test,
                        cnor_dev_user_input(NULL, &source, 0).status == CNOR_SYSCALL_UNAVAILABLE);
        memory.input = CNOR_DEV_INPUT_LOST;
        lh_test_require(test,
                        cnor_dev_user_input(NULL, &source, 0).value == CNOR_DEV_USER_INPUT_LOST);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("dev.user", "cross_page", run_case),
    lh_test_entry_initializer("dev.user", "foreign", run_case),
    lh_test_entry_initializer("dev.user", "bounds", run_case),
    lh_test_entry_initializer("dev.user", "fill", run_case),
    lh_test_entry_initializer("dev.user", "input", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
