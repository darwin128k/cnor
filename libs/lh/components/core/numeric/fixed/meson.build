lh_numeric_fixed_include = include_directories('include')
lh_numeric_fixed_dep = declare_dependency(
    include_directories: lh_numeric_fixed_include,
    dependencies: [lh_compiler_dep, lh_base_type_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/numeric/fixed')
endif
