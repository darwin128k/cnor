# 0125: Test with lh_test

Every test program of CNOR now uses `lh_test`, the test library of LH. LH itself has
dropped GoogleTest for the same library. Before this, each of the 62 programs had its own
`CHECK` macro and its own `main`, which chose a case by its argument, and the names of
the cases stood three times: in C, in CMake and in Meson.

## A test program

```c
static void
test_size(lh_test_t *test)
{
    lh_test_check_eq(test, cnor_pixel_size(CNOR_PIXEL_RGB565), 2);
}

const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("pixel", "size", test_size),
};
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
```

```cmake
cnor_add_tests(cnor_pixel_tests
    SOURCES tests/src/cnor/pixel.c
    LIBRARIES cnor_pixel)
```

A failed check reports the place, the case, the expression and, for a comparison, both
values. The old macro only ended the process.

- `tests/src/cnor/test/main.c` is the only `main`. It gives `lh_test` the standard output.
- `cmake/tests.cmake` runs each built program with `--list` and registers every case under
  the name it had before. A program that was not built is a failed test. Two cases of
  one program with the same name stop the build.
- Each CTest case still runs in a process of its own. Meson has one test per program,
  which runs all its cases.

Most programs share one prepared state between their cases and choose the case by its
name, as before. They were converted without changing what they check.

## State between cases

Running all cases in one process showed six programs that relied on untouched static
variables. They now set them at the start of a case.

## Images of other tools

The two programs that read an image made by other tools take it from the environment,
because a test program has no arguments of its own any more:

- `CNOR_TEST_IMAGE=<path> cnor_fs_ext2_image_tests` replaces `cnor_fs_ext2_tests image <path>`
  of decisions 0065 and 0123. Without the variable the case is skipped.
- `cnor_fs_fat_image_tests` is still run by `fs.fat16.external_image` and
  `fs.fat32.external_image`.

## Limits

- The converted checks are mostly `lh_test_require` with a condition. Comparisons that
  show both values are for new tests and for tests that are changed anyway.
- The C checks of `lh_test` do not compare real numbers. CNOR has none.

## Verification

- Every name that existed before still exists. The number of checks in each program is
  the same as before.
- A deliberately wrong expectation fails its CTest case and shows both values.
- Windows and Linux: 551 CTest tests pass: those from before and the ext2 image case, which is
  skipped. Meson on Windows: 56 programs pass.
- The fs, sys and platform tests pass with the address and undefined behaviour sanitizers.
- The FAT image tests, the W^X test and the Ed25519 test pass on Linux.
- QEMU: the x86 and ARM disk profiles and the signed x86 profile pass with the new LH commit.
- Doxygen passes and now also covers `tests/`.
