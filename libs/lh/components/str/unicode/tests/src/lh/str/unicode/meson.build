lh_str_unicode_tests_exe = executable('lh_str_unicode_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_str_unicode_dep],
)
test('str.unicode', lh_str_unicode_tests_exe)
