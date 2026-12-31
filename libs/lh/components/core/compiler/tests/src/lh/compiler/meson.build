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

# An incompatible definition must fail, while the unmodified header compiles.
foreach probe : [
    ['LH_COMPILER_BYTE_BITS', '1u', 'lh/compiler/byte.h'],
]
    probe_code = '#include "@0@"\nint main(void) { return 0; }'.format(probe[2])
    if not meson.get_compiler('c').compiles(probe_code, dependencies: lh_compiler_dep)
        error('The control probe does not compile: ' + probe[2])
    endif
    if meson.get_compiler('c').compiles('#define @0@ @1@\n'.format(probe[0], probe[1]) + probe_code,
        dependencies: lh_compiler_dep)
        error('LH accepted an incompatible definition: ' + probe[0])
    endif
endforeach
