enable_language(ASM)
add_executable(cnor_arm_db2010
    start.c memory.c clock.c paging.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/user.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/layout.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/fault.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/user.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/paging.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/register.S"
    "${PROJECT_SOURCE_DIR}/adapters/boot/db2010/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/irq/irq.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/timer/timer.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/mmio.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/mask.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/exception.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/process.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/context.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/entry.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/task.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/stack.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/preempt.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/wait.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/sleep.c")
target_include_directories(cnor_arm_db2010 PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_db2010 PRIVATE cnor_core cnor_db2010_handoff
    cnor_memory_physical cnor_irq cnor_timer cnor_exception cnor_process_preempt cnor_ipc_channel cnor_scheduler
    cnor_stack_task cnor_preempt cnor_sleep gcc)
target_compile_options(cnor_arm_db2010 PRIVATE ${CNOR_ARM_C_FLAGS})
set_target_properties(cnor_arm_db2010 PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")
set(CNOR_DB2010_QEMU_EXECUTABLE "" CACHE FILEPATH "Patched W810i DB2010 QEMU executable")
set(CNOR_DB2010_IMAGE "${CMAKE_CURRENT_BINARY_DIR}/cnor_arm_db2010.bin")
configure_file(state.json.in state.json @ONLY)
add_custom_command(OUTPUT "${CNOR_DB2010_IMAGE}"
    COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:cnor_arm_db2010>" "${CNOR_DB2010_IMAGE}"
    DEPENDS cnor_arm_db2010 VERBATIM)
add_custom_target(cnor_db2010_image DEPENDS "${CNOR_DB2010_IMAGE}")
add_custom_target(cnor_db2010_smoke
    COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
        "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
        -P "${PROJECT_SOURCE_DIR}/tools/check-db2010.cmake"
    DEPENDS cnor_db2010_image VERBATIM)

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_arm_db2010 arm)
