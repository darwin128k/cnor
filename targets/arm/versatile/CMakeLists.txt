enable_language(ASM)
add_executable(cnor_arm_versatile
    start.c
    memory.c
    clock.c
    exit.S
    "${PROJECT_SOURCE_DIR}/adapters/boot/versatile/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl190/pl190.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl011/pl011.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/sp804/sp804.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/mmio.c"
)
target_include_directories(cnor_arm_versatile PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_versatile PRIVATE cnor_core cnor_versatile_handoff
    cnor_irq cnor_timer cnor_memory_physical cnor_deadline gcc)
target_compile_options(cnor_arm_versatile PRIVATE ${CNOR_ARM_C_FLAGS})
set_target_properties(cnor_arm_versatile PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")
