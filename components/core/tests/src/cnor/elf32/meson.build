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
    dependencies: [cnor_test_dep, cnor_elf32_dep, cnor_elf32_fixture_dep],
)
test('cnor_elf32_tests', cnor_elf32_tests_exe)
