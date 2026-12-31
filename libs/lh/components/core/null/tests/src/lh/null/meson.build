lh_null_freestanding_lib = static_library('lh_null_freestanding',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_null_dep,
)

lh_null_tests_exe = executable('lh_null_tests',
    'test.c',
    dependencies: lh_null_dep,
)
test('null.pointers', lh_null_tests_exe)
