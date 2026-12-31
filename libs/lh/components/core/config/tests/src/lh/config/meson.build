lh_config_freestanding_lib = static_library('lh_config_freestanding',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_config_dep,
)

lh_config_tests_exe = executable('lh_config_tests',
    'test.c',
    dependencies: lh_config_dep,
)
test('config.standard', lh_config_tests_exe)

lh_config_override_tests_exe = executable('lh_config_override_tests',
    'override.c',
    c_args: ['-DLH_CONFIG_C_STANDARD=999999L'],
    dependencies: lh_config_dep,
)
test('config.override', lh_config_override_tests_exe)

probe_code = '#include "lh/config.h"\nint main(void) { return 0; }\n'
if not meson.get_compiler('c').compiles(probe_code, dependencies: lh_config_dep)
    error('The control probe does not compile: lh/config.h')
endif
if meson.get_compiler('c').compiles('#define LH_CONFIG_C_STANDARD 199409L\n' + probe_code,
    dependencies: lh_config_dep)
    error('LH accepted an incompatible definition: LH_CONFIG_C_STANDARD')
endif
