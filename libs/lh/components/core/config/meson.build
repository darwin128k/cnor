lh_config_include = include_directories('include')
lh_config_dep = declare_dependency(
    include_directories: lh_config_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/config')
endif
