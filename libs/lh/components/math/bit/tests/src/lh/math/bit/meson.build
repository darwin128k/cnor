lh_math_bit_tests_exe = executable('lh_math_bit_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_math_bit_dep,
)
test('math.bit', lh_math_bit_tests_exe)
