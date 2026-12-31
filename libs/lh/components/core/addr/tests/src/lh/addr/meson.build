lh_addr_freestanding_lib = static_library('lh_addr_freestanding',
    'freestanding.c', 'limits.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    dependencies: lh_addr_dep,
)

lh_addr_tests_exe = executable('lh_addr_tests',
    'test.c',
    dependencies: lh_addr_dep,
)
test('addr.native', lh_addr_tests_exe)

# An incompatible definition must fail, while the unmodified header compiles.
foreach probe : [
    ['LH_COMPILER_ABI_UINTPTR_TYPE', 'signed int', 'lh/addr/types.h'],
    ['LH_POINTER_BITS', '1u', 'lh/addr/width.h'],
    ['LH_POINTER_ACTUAL_BITS', '1u', 'lh/addr/width.h'],
]
    probe_code = '#include "@0@"\nint main(void) { return 0; }'.format(probe[2])
    if not meson.get_compiler('c').compiles(probe_code, dependencies: lh_addr_dep)
        error('The control probe does not compile: ' + probe[2])
    endif
    if meson.get_compiler('c').compiles('#define @0@ @1@\n'.format(probe[0], probe[1]) + probe_code,
        dependencies: lh_addr_dep)
        error('LH accepted an incompatible definition: ' + probe[0])
    endif
endforeach
