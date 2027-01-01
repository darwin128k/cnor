/**
 * @file
 * @brief Verify the byte width of every pixel encoding and rejection of unknown ones.
 */
#include "cnor/pixel.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>

/**
 * @brief Check known encodings and both neighbors of the declared range.
 * @param[in,out] test Running test.
 */
static void
test_size(lh_test_t *test)
{
    lh_test_check_eq(test, cnor_pixel_size(CNOR_PIXEL_RGBX8888), 4);
    lh_test_check_eq(test, cnor_pixel_size(CNOR_PIXEL_BGRX8888), 4);
    lh_test_check_eq(test, cnor_pixel_size(CNOR_PIXEL_RGB565), 2);
    lh_test_check_eq(test, cnor_pixel_size((cnor_pixel_format_t)0), 0);
    lh_test_check_eq(test, cnor_pixel_size((cnor_pixel_format_t)(CNOR_PIXEL_RGB565 + 1)), 0);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("pixel", "size", test_size),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
