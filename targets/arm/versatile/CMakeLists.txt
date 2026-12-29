enable_language(ASM)
add_executable(cnor_arm_versatile
    start.c
    memory.c
    paging.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/user.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/layout.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/user.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/process.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/fault.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/paging.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/register.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/exception.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/entry.S"
    clock.c
    clock/descriptor.c
    service.c
    runtime.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/wait.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/sleep.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/preempt.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/mask.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/task.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/stack.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/context.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/entry.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost.S"
    "${PROJECT_SOURCE_DIR}/adapters/boot/versatile/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl190/pl190.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl011/pl011.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/sp804/sp804.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/mmio.c"
)
target_include_directories(cnor_arm_versatile PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_versatile PRIVATE cnor_core cnor_versatile_handoff
    cnor_device_binding cnor_service cnor_irq cnor_exception cnor_timer cnor_memory_physical cnor_memory_virtual cnor_memory_space cnor_process_preempt cnor_ipc_channel cnor_deadline cnor_scheduler cnor_stack_task cnor_preempt cnor_sleep gcc)
target_compile_options(cnor_arm_versatile PRIVATE ${CNOR_ARM_C_FLAGS})
set_target_properties(cnor_arm_versatile PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

set(CNOR_QEMU_ARM_EXECUTABLE "" CACHE FILEPATH "Optional ARM QEMU executable for the smoke target")
add_custom_target(cnor_arm_smoke
    COMMAND "${CMAKE_COMMAND}"
        "-DCNOR_SMOKE_TARGET=arm"
        "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_versatile>"
        "-DCNOR_QEMU=${CNOR_QEMU_ARM_EXECUTABLE}"
        -P "${PROJECT_SOURCE_DIR}/tools/check-qemu.cmake"
    DEPENDS cnor_arm_versatile
    VERBATIM)

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_arm_versatile arm)
