# ARM Versatile/PB in QEMU as a machine for tests.
add_library(cnor_test_machine STATIC
    start.c
    "${PROJECT_SOURCE_DIR}/targets/arm/test/vectors.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost/command.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost/finish.c"
    "${PROJECT_SOURCE_DIR}/adapters/boot/versatile/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl011/pl011.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/mmio.c")
target_include_directories(cnor_test_machine PRIVATE "${PROJECT_SOURCE_DIR}")
target_compile_options(cnor_test_machine PRIVATE ${CNOR_ARM_C_FLAGS}
    $<$<COMPILE_LANGUAGE:ASM>:-Wa,--defsym,svc_stack_bytes=262144>)
set(script "${CMAKE_CURRENT_SOURCE_DIR}/../link.ld")
target_link_libraries(cnor_test_machine PUBLIC cnor_test_machine_run cnor_test_machine_name cnor_test_machine_fault cnor_console_input
    "-nostdlib -Wl,-T,${script} -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined" gcc)
set_target_properties(cnor_test_machine PROPERTIES
    CNOR_TEST_RUNNER "${CMAKE_CURRENT_SOURCE_DIR}/run.cmake")
