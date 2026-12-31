lh_pixel_format_tests_exe = executable('lh_pixel_format_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_pixel_format_dep],
)
test('pixel.format', lh_pixel_format_tests_exe)
