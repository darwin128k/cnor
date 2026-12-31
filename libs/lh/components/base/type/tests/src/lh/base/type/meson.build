static_library('lh_base_type_freestanding_probe',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_base_type_dep,
)
lh_base_type_tests_exe = executable('lh_base_type_tests',
    'test.c',
    dependencies: lh_base_type_dep,
)
test('base.type', lh_base_type_tests_exe)
