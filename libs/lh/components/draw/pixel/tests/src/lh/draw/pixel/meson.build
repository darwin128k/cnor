lh_draw_pixel_tests_exe = executable('lh_draw_pixel_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_draw_pixel_dep],
)
test('draw.pixel.size', lh_draw_pixel_tests_exe)
