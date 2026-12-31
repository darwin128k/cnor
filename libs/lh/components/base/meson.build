lh_base_include = include_directories('include')

lh_pointer_bits = get_option('lh_pointer_bits')
lh_pointer_args = []
lh_pointer_probe = '#include "lh/addr/width.h"'
if lh_pointer_bits != 0
    lh_pointer_args += '-DLH_POINTER_BITS=@0@'.format(lh_pointer_bits)
    lh_pointer_probe += '\n#if LH_POINTER_BITS != @0@\n#error "LH pointer option was overridden"\n#endif'.format(lh_pointer_bits)
endif
if not meson.get_compiler('c').compiles(
    lh_pointer_probe,
    include_directories: lh_base_include,
    dependencies: [lh_compiler_dep, lh_base_type_dep],
    args: lh_pointer_args,
    name: 'LH expected object-pointer width',
)
    error('lh_pointer_bits=@0@ disagrees with the compiler ABI'.format(lh_pointer_bits))
endif

lh_base_dep = declare_dependency(
    include_directories: lh_base_include,
    dependencies: [lh_compiler_dep, lh_base_type_dep],
    compile_args: lh_pointer_args,
)

if get_option('lh_tests')
    subdir('tests/src/lh/types')
endif
