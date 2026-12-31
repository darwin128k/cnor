lh_bit_ops_tests_exe = executable('lh_bit_ops_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_bit_ops_dep,
)
test('bit.ops', lh_bit_ops_tests_exe)
