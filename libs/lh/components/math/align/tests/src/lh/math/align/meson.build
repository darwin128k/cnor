lh_math_align_tests_exe = executable('lh_math_align_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_math_align_dep, lh_null_dep],
)
test('math.align', lh_math_align_tests_exe)
