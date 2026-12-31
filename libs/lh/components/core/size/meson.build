lh_size_include = include_directories('include')
lh_size_dep = declare_dependency(
    include_directories: lh_size_include,
    dependencies: [lh_compiler_dep, lh_base_type_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/size')
endif
