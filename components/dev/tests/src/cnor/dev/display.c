/**
 * @file
 * @brief Hosted rectangular display provider and validation tests.
 */
#include "cnor/dev/display.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Small mock display storage; tests inspect exactly what the provider writes.
 */
struct fixture
{
    /**
     * @brief A 4 by 3 RGB565 display.
     */
    lh_u8_t pixels[24];
    /**
     * @brief Number of provider calls.
     */
    unsigned calls;
    /**
     * @brief Deliberate provider failure.
     */
    lh_bool_t fail;
};
/**
 * @brief Alias for the mock display.
 */
typedef struct fixture fixture_t;

/**
 * @brief Copy only requested pixel bytes into the simulated device.
 * @param[in,out] context Mock display storage.
 * @param[in] region Validated region.
 * @param[in] image Validated source.
 * @return false if failure was requested, true otherwise.
 */
static lh_bool_t
present(void *context, const cnor_dev_display_region_t *region,
        const cnor_dev_display_image_t *image)
{
    fixture_t *fixture = context;
    ++fixture->calls;
    if (fixture->fail)
    {
        return false;
    }
    for (lh_u32_t y = 0; y < region->height; ++y)
    {
        memcpy(fixture->pixels + (region->y + y) * 8 + region->x * 2,
               image->pixels + y * image->stride, region->width * 2);
    }
    return true;
}

/**
 * @brief Execute the selected display test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    fixture_t fixture = {{0}, 0, false};
    cnor_dev_display_t display = {{4, 3, CNOR_PIXEL_RGB565}, present, &fixture};
    cnor_dev_display_region_t region = {1, 1, 2, 2};
    lh_u8_t pixels[] = {1, 2, 3, 4, 99, 99, 5, 6, 7, 8};
    cnor_dev_display_image_t image = {pixels, sizeof(pixels), 6, CNOR_PIXEL_RGB565};
    if (!strcmp(selected, "region"))
    {
        lh_test_require(test, cnor_dev_display_present(&display, &region, &image));
        lh_u8_t expected[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2,
                              3, 4, 0, 0, 0, 0, 5, 6, 7, 8, 0, 0};
        lh_test_require(test,
                        fixture.calls == 1 && !memcmp(expected, fixture.pixels, sizeof(expected)));
    }
    else if (!strcmp(selected, "absent"))
    {
        lh_test_require(test, !cnor_dev_display_present(NULL, &region, &image));
        display.present = NULL;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_dev_display_present(&display, NULL, &image));
        lh_test_require(test, !cnor_dev_display_present(&display, &region, NULL));
        image.pixels = NULL;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(selected, "bounds"))
    {
        region.x = UINT32_MAX;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        region.x = 1;
        region.width = UINT32_MAX;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        region.width = 2;
        region.height = 0;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        region.height = 3;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        display.mode.height = 0;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(selected, "extent"))
    {
        image.size = sizeof(pixels) - 1;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        image.size = sizeof(pixels);
        image.stride = 3;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        image.stride = SIZE_MAX;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        region.height = 1;
        lh_test_require(test, cnor_dev_display_present(&display, &region, &image));
        lh_test_require(test, fixture.calls == 1);
    }
    else if (!strcmp(selected, "overflow"))
    {
        region.y = 0;
        region.height = 3;
        image.size = SIZE_MAX;
        image.stride = SIZE_MAX / 2 + 1;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        region.height = 2;
        image.stride = SIZE_MAX;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(selected, "format"))
    {
        image.format = CNOR_PIXEL_RGBX8888;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        image.format = (cnor_pixel_format_t)0;
        display.mode.format = image.format;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(selected, "failure"))
    {
        fixture.fail = true;
        lh_test_require(test, !cnor_dev_display_present(&display, &region, &image));
        lh_test_require(test, fixture.calls == 1);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    if (strcmp(selected, "region") && strcmp(selected, "failure") && strcmp(selected, "extent"))
    {
        lh_test_require(test, fixture.calls == 0);
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("dev.display", "region", run_case),
    lh_test_entry_initializer("dev.display", "absent", run_case),
    lh_test_entry_initializer("dev.display", "invalid", run_case),
    lh_test_entry_initializer("dev.display", "bounds", run_case),
    lh_test_entry_initializer("dev.display", "extent", run_case),
    lh_test_entry_initializer("dev.display", "overflow", run_case),
    lh_test_entry_initializer("dev.display", "format", run_case),
    lh_test_entry_initializer("dev.display", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
