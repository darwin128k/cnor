# The QEMU PC as a machine for tests. An unexpected exception resets the PC,
# which ends QEMU without the success code.
add_library(cnor_test_machine STATIC
    start.c
    "${PROJECT_SOURCE_DIR}/adapters/boot/multiboot/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/port.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/uart/uart.c")
target_include_directories(cnor_test_machine PRIVATE "${PROJECT_SOURCE_DIR}")
target_compile_options(cnor_test_machine PRIVATE ${CNOR_X86_C_FLAGS}
    $<$<COMPILE_LANGUAGE:ASM>:-Wa,--defsym,cnor_stack_size=262144>)
set(script "${CMAKE_CURRENT_SOURCE_DIR}/../link.ld")
target_link_libraries(cnor_test_machine PUBLIC cnor_test_machine_run cnor_test_machine_name cnor_multiboot cnor_console_input
    "-m32 -nostdlib -no-pie -Wl,-T,${script} -Wl,--build-id=none -Wl,--no-undefined" gcc)
set_target_properties(cnor_test_machine PROPERTIES
    CNOR_TEST_RUNNER "${CMAKE_CURRENT_SOURCE_DIR}/run.cmake")
