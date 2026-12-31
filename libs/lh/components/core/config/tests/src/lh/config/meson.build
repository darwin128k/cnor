lh_config_freestanding_lib = static_library('lh_config_freestanding',
    'freestanding.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_config_dep,
)
