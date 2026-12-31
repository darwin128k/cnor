lh_text_unicode_tests_exe = executable('lh_text_unicode_tests',
    'test.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: [lh_text_unicode_dep],
)
test('text.unicode', lh_text_unicode_tests_exe)
