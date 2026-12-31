lh_bool_freestanding_lib = static_library('lh_bool_freestanding',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_bool_dep,
)

lh_bool_tests_exe = executable('lh_bool_tests',
    'test.c',
    dependencies: lh_bool_dep,
)
test('bool.values', lh_bool_tests_exe)
