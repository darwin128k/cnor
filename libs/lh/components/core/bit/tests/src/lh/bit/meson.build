lh_bit_tests_exe = executable('lh_bit_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_bit_dep,
)
test('bit.words', lh_bit_tests_exe)
