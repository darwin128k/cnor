lh_numeric_fixed_freestanding_lib = static_library('lh_numeric_fixed_freestanding',
    'freestanding.c', 'limits.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_numeric_fixed_dep,
)

lh_numeric_fixed_tests_exe = executable('lh_numeric_fixed_tests',
    'test.c',
    dependencies: lh_numeric_fixed_dep,
)
test('numeric.fixed', lh_numeric_fixed_tests_exe)

# An incompatible definition must fail, while the unmodified header compiles.
foreach probe : [
    ['LH_COMPILER_ABI_UINT8_TYPE', 'unsigned short', 'lh/numeric/fixed/types.h'],
    ['LH_COMPILER_ABI_UINT32_TYPE', 'signed int', 'lh/numeric/fixed/types.h'],
    ['LH_INT8_BITS', '16u', 'lh/numeric/fixed/limits.h'],
]
    probe_code = '#include "@0@"\nint main(void) { return 0; }'.format(probe[2])
    if not meson.get_compiler('c').compiles(probe_code, dependencies: lh_numeric_fixed_dep)
        error('The control probe does not compile: ' + probe[2])
    endif
    if meson.get_compiler('c').compiles('#define @0@ @1@\n'.format(probe[0], probe[1]) + probe_code,
        dependencies: lh_numeric_fixed_dep)
        error('LH accepted an incompatible definition: ' + probe[0])
    endif
endforeach
