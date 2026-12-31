lh_types_freestanding_probe_lib = static_library('lh_types_freestanding_probe',
    'freestanding.c',
    '../numeric/fixed/limits.c',
    '../size/limits.c',
    '../addr/limits.c',
    c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
    include_directories: [lh_core_include],
    dependencies: [
        lh_core_dep,
    ],
)
lh_types_freestanding_probe_dep = declare_dependency(
    link_with: lh_types_freestanding_probe_lib,
    include_directories: [lh_core_include],
    dependencies: [
        lh_core_dep,
    ],
)

lh_types_tests_exe = executable('lh_types_tests',
    'test.c',
    dependencies: [
        lh_core_dep,
    ],
)

# The octet type and its signedness must come from the ABI adapter, never from
# a fallback that would silently change the calling contract.
lh_types_bad_octet = meson.get_compiler('c').compiles('''
#ifndef LH_COMPILER_ABI_UINT8_TYPE
#define LH_COMPILER_ABI_UINT8_TYPE unsigned short
#endif
#include "lh/numeric/fixed/types.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_types_bad_sign = meson.get_compiler('c').compiles('''
#ifndef LH_COMPILER_ABI_UINT32_TYPE
#define LH_COMPILER_ABI_UINT32_TYPE signed int
#endif
#include "lh/numeric/fixed/types.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_fixed_bad_limit = meson.get_compiler('c').compiles('''
#ifndef LH_INT8_BITS
#define LH_INT8_BITS 16u
#endif
#include "lh/numeric/fixed/limits.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_size_bad_abi = meson.get_compiler('c').compiles('''
#ifndef LH_COMPILER_ABI_SIZE_TYPE
#define LH_COMPILER_ABI_SIZE_TYPE signed int
#endif
#include "lh/size/types.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_addr_bad_abi = meson.get_compiler('c').compiles('''
#ifndef LH_COMPILER_ABI_UINTPTR_TYPE
#define LH_COMPILER_ABI_UINTPTR_TYPE signed int
#endif
#include "lh/addr/types.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_pointer_bad_width = meson.get_compiler('c').compiles('''
#ifndef LH_POINTER_BITS
#define LH_POINTER_BITS 1u
#endif
#include "lh/addr/width.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_pointer_forged_actual = meson.get_compiler('c').compiles('''
#ifndef LH_POINTER_ACTUAL_BITS
#define LH_POINTER_ACTUAL_BITS 1u
#endif
#include "lh/addr/width.h"
int main(void) { return 0; }
''', include_directories: lh_core_include, dependencies: [lh_compiler_dep, lh_base_type_dep])
lh_compiler_bad_byte = meson.get_compiler('c').compiles('''
#ifndef LH_COMPILER_BYTE_BITS
#define LH_COMPILER_BYTE_BITS 1u
#endif
#include "lh/compiler/byte.h"
int main(void) { return 0; }
''', dependencies: lh_compiler_dep)
if lh_types_bad_octet or lh_types_bad_sign or lh_fixed_bad_limit or lh_size_bad_abi or lh_addr_bad_abi or lh_pointer_bad_width or lh_pointer_forged_actual or lh_compiler_bad_byte
    error('LH accepted an incompatible primitive ABI or limit')
endif

test('types.numeric', lh_types_tests_exe, args: ['numeric'])
test('types.size', lh_types_tests_exe, args: ['size'])
test('types.addr', lh_types_tests_exe, args: ['addr'])
test('types.boolean', lh_types_tests_exe, args: ['boolean'])
test('types.null', lh_types_tests_exe, args: ['null'])
