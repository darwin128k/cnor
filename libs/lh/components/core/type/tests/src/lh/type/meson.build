static_library('lh_type_freestanding_probe',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_type_dep,
)
lh_type_tests_exe = executable('lh_type_tests',
    'test.c',
    dependencies: lh_type_dep,
)
test('type.properties', lh_type_tests_exe)
