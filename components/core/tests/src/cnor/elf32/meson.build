# Hosted ELF fixture, used only by tests in this library or its consumers.
cnor_elf32_fixture_lib = static_library('cnor_elf32_fixture',
    'fixture.c',
    dependencies: [cnor_core_headers_dep],
    build_by_default: false,
)
cnor_elf32_fixture_dep = declare_dependency(
    link_with: cnor_elf32_fixture_lib,
    include_directories: include_directories('.'),
    dependencies: [cnor_core_headers_dep],
)

cnor_elf32_tests_exe = executable('cnor_elf32_tests',
    'test.c',
    dependencies: [cnor_elf32_dep, cnor_elf32_fixture_dep],
)

test('elf32.valid', cnor_elf32_tests_exe, args: ['valid'])
test('elf32.truncated', cnor_elf32_tests_exe, args: ['truncated'])
test('elf32.machine', cnor_elf32_tests_exe, args: ['machine'])
test('elf32.magic', cnor_elf32_tests_exe, args: ['magic'])
test('elf32.encoding', cnor_elf32_tests_exe, args: ['encoding'])
test('elf32.class', cnor_elf32_tests_exe, args: ['class'])
test('elf32.table', cnor_elf32_tests_exe, args: ['table'])
test('elf32.count', cnor_elf32_tests_exe, args: ['count'])
test('elf32.sizes', cnor_elf32_tests_exe, args: ['sizes'])
test('elf32.overflow', cnor_elf32_tests_exe, args: ['overflow'])
test('elf32.writable_exec', cnor_elf32_tests_exe, args: ['writable_exec'])
test('elf32.alignment', cnor_elf32_tests_exe, args: ['alignment'])
test('elf32.congruence', cnor_elf32_tests_exe, args: ['congruence'])
test('elf32.entry', cnor_elf32_tests_exe, args: ['entry'])
test('elf32.overlap', cnor_elf32_tests_exe, args: ['overlap'])
test('elf32.unsupported', cnor_elf32_tests_exe, args: ['unsupported'])
