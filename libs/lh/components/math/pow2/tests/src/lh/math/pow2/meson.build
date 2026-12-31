lh_math_pow2_tests_exe = executable('lh_math_pow2_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_math_pow2_dep, lh_null_dep],
)
test('math.pow2', lh_math_pow2_tests_exe)
