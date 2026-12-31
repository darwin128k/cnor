# Hosted ELF fixture, used only by tests in this library or its consumers.
lh_elf32_fixture_lib = static_library('lh_elf32_fixture',
    'fixture.c',
    dependencies: [lh_types_dep, lh_elf32_layout_dep],
    build_by_default: false,
)
lh_elf32_fixture_dep = declare_dependency(
    link_with: lh_elf32_fixture_lib,
    include_directories: include_directories('.'),
    dependencies: [lh_types_dep, lh_elf32_layout_dep],
)

if get_option('lh_tests')
    lh_elf32_tests_exe = executable('lh_elf32_tests',
        'test.c',
        dependencies: [
            lh_elf32_dep, lh_elf32_fixture_dep,
        ],
    )

    test('elf32.valid', lh_elf32_tests_exe, args: ['valid'])
    test('elf32.truncated', lh_elf32_tests_exe, args: ['truncated'])
    test('elf32.machine', lh_elf32_tests_exe, args: ['machine'])
    test('elf32.magic', lh_elf32_tests_exe, args: ['magic'])
    test('elf32.encoding', lh_elf32_tests_exe, args: ['encoding'])
    test('elf32.class', lh_elf32_tests_exe, args: ['class'])
    test('elf32.table', lh_elf32_tests_exe, args: ['table'])
    test('elf32.count', lh_elf32_tests_exe, args: ['count'])
    test('elf32.sizes', lh_elf32_tests_exe, args: ['sizes'])
    test('elf32.overflow', lh_elf32_tests_exe, args: ['overflow'])
    test('elf32.writable_exec', lh_elf32_tests_exe, args: ['writable_exec'])
    test('elf32.alignment', lh_elf32_tests_exe, args: ['alignment'])
    test('elf32.congruence', lh_elf32_tests_exe, args: ['congruence'])
    test('elf32.entry', lh_elf32_tests_exe, args: ['entry'])
    test('elf32.overlap', lh_elf32_tests_exe, args: ['overlap'])
    test('elf32.unsupported', lh_elf32_tests_exe, args: ['unsupported'])
endif
