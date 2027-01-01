enable_language(ASM)
add_executable(cnor_arm_versatile
    start.c
    memory.c
    paging.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/user.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/layout.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/roots.c"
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
    console.c
    service.c
    runtime.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/wait.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/console.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/console/source.c"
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
# Choose the static board description or an independently compiled Device Tree.
option(CNOR_VERSATILE_USE_DTB "Use compiled DTB to describe the Versatile timer" OFF)
if(CNOR_VERSATILE_USE_DTB)
    find_program(CNOR_DTC_EXECUTABLE NAMES dtc)
    if(NOT CNOR_DTC_EXECUTABLE)
        message(FATAL_ERROR "Install device-tree-compiler or set CNOR_DTC_EXECUTABLE")
    endif()
    set(CNOR_VERSATILE_DTB "${CMAKE_CURRENT_BINARY_DIR}/board.dtb")
    set(embedded "${CMAKE_CURRENT_BINARY_DIR}/board-dtb.S")
    add_custom_command(OUTPUT "${CNOR_VERSATILE_DTB}"
        COMMAND "${CNOR_DTC_EXECUTABLE}" -I dts -O dtb
            -o "${CNOR_VERSATILE_DTB}" "${CMAKE_CURRENT_SOURCE_DIR}/clock/board.dts"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/clock/board.dts" VERBATIM)
    configure_file(clock/embed.S.in "${embedded}" @ONLY)
    set_source_files_properties("${embedded}" PROPERTIES OBJECT_DEPENDS "${CNOR_VERSATILE_DTB}")
    add_custom_target(cnor_versatile_dtb_image DEPENDS "${CNOR_VERSATILE_DTB}")
    add_dependencies(cnor_arm_versatile cnor_versatile_dtb_image)
    target_sources(cnor_arm_versatile PRIVATE clock/dtb.c clock/normalize.c "${embedded}")
    target_link_libraries(cnor_arm_versatile PRIVATE cnor_fdt)
    target_compile_definitions(cnor_arm_versatile PRIVATE CNOR_VERSATILE_USE_DTB=1)
else()
    target_sources(cnor_arm_versatile PRIVATE clock/descriptor.c)
endif()
target_include_directories(cnor_arm_versatile PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_versatile PRIVATE cnor_core lh_core cnor_versatile_handoff cnor_dev_binding
    cnor_service cnor_irq cnor_exception cnor_timer cnor_memory_physical cnor_memory_virtual
    cnor_memory_space cnor_process_preempt cnor_ipc_channel cnor_deadline cnor_scheduler cnor_stack_task
    cnor_preempt cnor_sleep cnor_console_input gcc)
target_compile_options(cnor_arm_versatile PRIVATE ${CNOR_ARM_C_FLAGS})
set_target_properties(cnor_arm_versatile PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

set(CNOR_QEMU_ARM_EXECUTABLE "" CACHE FILEPATH "Optional ARM QEMU executable for the smoke target")
# The disk image of the shell, made by independent tools from this program.
set(CNOR_DISK_ARGUMENTS)
if(CNOR_QEMU_USE_DISK)
    set(CNOR_DISK_ARGUMENTS "-DCNOR_DISK_FAT=16" "-DCNOR_MKFS=${CNOR_MKFS_FAT}"
        "-DCNOR_MMD=${CNOR_MMD}" "-DCNOR_MCOPY=${CNOR_MCOPY}" "-DCNOR_FSCK=${CNOR_FSCK_FAT}"
        "-DCNOR_MKE2FS=${CNOR_MKE2FS}" "-DCNOR_DEBUGFS=${CNOR_DEBUGFS}"
        "-DCNOR_PROGRAM=${CMAKE_CURRENT_BINARY_DIR}/shell-hello.elf")
endif()
add_custom_target(cnor_arm_smoke
    COMMAND "${CMAKE_COMMAND}"
        "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
        "-DCNOR_SMOKE_SHELL=${CNOR_QEMU_USE_SHELL}"
        "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
        "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
        "-DCNOR_SMOKE_DYNAMIC_MODULE=${CNOR_QEMU_USE_DYNAMIC_MODULE}"
        "-DCNOR_SMOKE_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
        "-DCNOR_SMOKE_TARGET=arm" ${CNOR_DISK_ARGUMENTS}
        "-DCNOR_SMOKE_DTB=${CNOR_VERSATILE_USE_DTB}"
        "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_versatile>"
        "-DCNOR_QEMU=${CNOR_QEMU_ARM_EXECUTABLE}"
        -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
    DEPENDS cnor_arm_versatile
    VERBATIM)

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_arm_versatile arm)

if(CNOR_QEMU_USE_SHELL)
    include("${PROJECT_SOURCE_DIR}/targets/qemu/shell/build.cmake")
    cnor_qemu_shell_build(cnor_arm_versatile arm)
    target_sources(cnor_arm_versatile PRIVATE shell.c
        "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl031/pl031.c")
    target_link_libraries(cnor_arm_versatile PRIVATE cnor_fs_clock_seconds)
    if(CNOR_QEMU_USE_DISK)
        cnor_qemu_shell_disk(cnor_arm_versatile "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/pl181/pl181.c")
        target_link_libraries(cnor_arm_versatile PRIVATE cnor_fs_sd_card)
    endif()
    # Talk to the shell from this terminal; its exit command ends QEMU.
    add_custom_target(cnor_arm_shell
        COMMAND "${CMAKE_COMMAND}" -DCNOR_INTERACTIVE=ON "-DCNOR_SMOKE_TARGET=arm" ${CNOR_DISK_ARGUMENTS}
            "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_versatile>" "-DCNOR_QEMU=${CNOR_QEMU_ARM_EXECUTABLE}"
            -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
        DEPENDS cnor_arm_versatile USES_TERMINAL VERBATIM)
    if(CNOR_QEMU_USE_DISK)
        # The same kernel with a read-only ext2 disk.
        add_custom_target(cnor_arm_shell_ext2
            COMMAND "${CMAKE_COMMAND}" -DCNOR_INTERACTIVE=ON -DCNOR_DISK_EXT2=ON "-DCNOR_SMOKE_TARGET=arm" ${CNOR_DISK_ARGUMENTS}
                "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_versatile>" "-DCNOR_QEMU=${CNOR_QEMU_ARM_EXECUTABLE}"
                -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
            DEPENDS cnor_arm_versatile USES_TERMINAL VERBATIM)
    endif()
endif()

if(CNOR_QEMU_USE_DYNAMIC_MODULE)
    include("${PROJECT_SOURCE_DIR}/targets/qemu/module/build.cmake")
    cnor_qemu_module_build(cnor_arm_versatile arm ON)
endif()

if(CNOR_NATIVE_TESTS)
    add_subdirectory(test)
endif()
