static_library('lh_compiler_freestanding_probe',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_compiler_dep,
)
lh_compiler_tests_exe = executable('lh_compiler_tests',
    'test.c',
    dependencies: lh_compiler_dep,
)
test('compiler.native', lh_compiler_tests_exe)
