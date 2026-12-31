/**
 * @file
 * @brief Hosted rectangular display provider and validation tests.
 */
#include "cnor/dev/display.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Assertion expression.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Small mock display storage; tests inspect exactly what the provider writes.
 */
struct fixture
{
    /**
     * @brief A 4 by 3 RGB565 display.
     */
    uint8_t pixels[24];
    /**
     * @brief Number of provider calls.
     */
    unsigned calls;
    /**
     * @brief Deliberate provider failure.
     */
    bool fail;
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
static bool
present(void *context, const cnor_dev_display_region_t *region,
        const cnor_dev_display_image_t *image)
{
    fixture_t *fixture = context;
    ++fixture->calls;
    if (fixture->fail)
    {
        return false;
    }
    for (uint32_t y = 0; y < region->height; ++y)
    {
        memcpy(fixture->pixels + (region->y + y) * 8 + region->x * 2,
               image->pixels + y * image->stride, region->width * 2);
    }
    return true;
}

/**
 * @brief Execute the selected display test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    fixture_t fixture = {{0}, 0, false};
    cnor_dev_display_t display = {{4, 3, LH_DRAW_PIXEL_RGB565}, present, &fixture};
    cnor_dev_display_region_t region = {1, 1, 2, 2};
    uint8_t pixels[] = {1, 2, 3, 4, 99, 99, 5, 6, 7, 8};
    cnor_dev_display_image_t image = {pixels, sizeof(pixels), 6, LH_DRAW_PIXEL_RGB565};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "region"))
    {
        CHECK(cnor_dev_display_present(&display, &region, &image));
        uint8_t expected[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2,
                              3, 4, 0, 0, 0, 0, 5, 6, 7, 8, 0, 0};
        CHECK(fixture.calls == 1 && !memcmp(expected, fixture.pixels, sizeof(expected)));
    }
    else if (!strcmp(argv[1], "absent"))
    {
        CHECK(!cnor_dev_display_present(NULL, &region, &image));
        display.present = NULL;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_dev_display_present(&display, NULL, &image));
        CHECK(!cnor_dev_display_present(&display, &region, NULL));
        image.pixels = NULL;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        region.x = UINT32_MAX;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        region.x = 1;
        region.width = UINT32_MAX;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        region.width = 2;
        region.height = 0;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        region.height = 3;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        display.mode.height = 0;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(argv[1], "extent"))
    {
        image.size = sizeof(pixels) - 1;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        image.size = sizeof(pixels);
        image.stride = 3;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        image.stride = SIZE_MAX;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        region.height = 1;
        CHECK(cnor_dev_display_present(&display, &region, &image));
        CHECK(fixture.calls == 1);
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        region.y = 0;
        region.height = 3;
        image.size = SIZE_MAX;
        image.stride = SIZE_MAX / 2 + 1;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        region.height = 2;
        image.stride = SIZE_MAX;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(argv[1], "format"))
    {
        image.format = LH_DRAW_PIXEL_RGBX8888;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        image.format = (lh_draw_pixel_format_t)0;
        display.mode.format = image.format;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
    }
    else if (!strcmp(argv[1], "failure"))
    {
        fixture.fail = true;
        CHECK(!cnor_dev_display_present(&display, &region, &image));
        CHECK(fixture.calls == 1);
    }
    else
    {
        return 2;
    }
    if (strcmp(argv[1], "region") && strcmp(argv[1], "failure") && strcmp(argv[1], "extent"))
    {
        CHECK(fixture.calls == 0);
    }
    return 0;
}
