enable_language(ASM)
add_executable(cnor_x86_multiboot
    start.c
    clock.c
    console.c
    runtime.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/wait.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/console.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/console/source.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/sleep.c"
    memory.c
    virtual.c
    space.c
    roots.c
    user.S
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/user.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/process/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/process/process.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/fault.c"
    exception.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/stack.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/task.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/preempt.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/interrupt/mask.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/interrupt/mask.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/task/context.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/task/context.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/interrupt/table.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/exception/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/exception/exception.c"
    paging.S
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/paging/paging.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/paging/register.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/irq/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/irq/pic.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/pit/pit.c"
    "${PROJECT_SOURCE_DIR}/adapters/boot/multiboot/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/port.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/uart/uart.c"
)
target_include_directories(cnor_x86_multiboot PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_x86_multiboot PRIVATE cnor_core lh_core cnor_multiboot cnor_irq cnor_exception
    cnor_timer cnor_scheduler cnor_quantum cnor_sleep cnor_stack_task cnor_preempt cnor_memory_physical
    cnor_memory_virtual cnor_memory_space cnor_process_preempt cnor_ipc_channel cnor_console_input)
target_compile_options(cnor_x86_multiboot PRIVATE ${CNOR_X86_C_FLAGS})
set_target_properties(cnor_x86_multiboot PROPERTIES LINK_FLAGS
    "-m32 -nostdlib -no-pie -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,--build-id=none -Wl,--no-undefined")
set_target_properties(cnor_x86_multiboot PROPERTIES SUFFIX ".elf"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

set(CNOR_QEMU_X86_EXECUTABLE "" CACHE FILEPATH "Optional x86 QEMU executable for the smoke target")
# The disk image of the shell, made by independent tools from this program.
set(CNOR_DISK_ARGUMENTS)
if(CNOR_QEMU_USE_DISK)
    set(CNOR_DISK_ARGUMENTS "-DCNOR_DISK_FAT=32" "-DCNOR_MKFS=${CNOR_MKFS_FAT}"
        "-DCNOR_MMD=${CNOR_MMD}" "-DCNOR_MCOPY=${CNOR_MCOPY}" "-DCNOR_FSCK=${CNOR_FSCK_FAT}"
        "-DCNOR_MKE2FS=${CNOR_MKE2FS}" "-DCNOR_DEBUGFS=${CNOR_DEBUGFS}"
        "-DCNOR_PROGRAM=${CMAKE_CURRENT_BINARY_DIR}/shell-hello.elf")
endif()
add_custom_target(cnor_x86_smoke
    COMMAND "${CMAKE_COMMAND}"
        "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
        "-DCNOR_SMOKE_SHELL=${CNOR_QEMU_USE_SHELL}"
        "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
        "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
        "-DCNOR_SMOKE_DYNAMIC_MODULE=${CNOR_QEMU_USE_DYNAMIC_MODULE}"
        "-DCNOR_SMOKE_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
        "-DCNOR_SMOKE_TARGET=x86" ${CNOR_DISK_ARGUMENTS}
        "-DCNOR_ELF=$<TARGET_FILE:cnor_x86_multiboot>"
        "-DCNOR_QEMU=${CNOR_QEMU_X86_EXECUTABLE}"
        -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
    DEPENDS cnor_x86_multiboot
    VERBATIM)

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_x86_multiboot x86)

if(CNOR_QEMU_USE_SHELL)
    include("${PROJECT_SOURCE_DIR}/targets/qemu/shell/build.cmake")
    cnor_qemu_shell_build(cnor_x86_multiboot x86)
    target_sources(cnor_x86_multiboot PRIVATE shell.c
        "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/rtc/rtc.c")
    if(CNOR_QEMU_USE_DISK)
        cnor_qemu_shell_disk(cnor_x86_multiboot "${PROJECT_SOURCE_DIR}/adapters/hardware/x86/ata/ata.c")
    endif()
    # Talk to the shell from this terminal; its exit command ends QEMU.
    add_custom_target(cnor_x86_shell
        COMMAND "${CMAKE_COMMAND}" -DCNOR_INTERACTIVE=ON "-DCNOR_SMOKE_TARGET=x86" ${CNOR_DISK_ARGUMENTS}
            "-DCNOR_ELF=$<TARGET_FILE:cnor_x86_multiboot>" "-DCNOR_QEMU=${CNOR_QEMU_X86_EXECUTABLE}"
            -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
        DEPENDS cnor_x86_multiboot USES_TERMINAL VERBATIM)
    if(CNOR_QEMU_USE_DISK)
        # The same kernel with a read-only ext2 disk.
        add_custom_target(cnor_x86_shell_ext2
            COMMAND "${CMAKE_COMMAND}" -DCNOR_INTERACTIVE=ON -DCNOR_DISK_EXT2=ON "-DCNOR_SMOKE_TARGET=x86" ${CNOR_DISK_ARGUMENTS}
                "-DCNOR_ELF=$<TARGET_FILE:cnor_x86_multiboot>" "-DCNOR_QEMU=${CNOR_QEMU_X86_EXECUTABLE}"
                -P "${CNOR_REPO_ROOT}/tools/check-qemu.cmake"
            DEPENDS cnor_x86_multiboot USES_TERMINAL VERBATIM)
    endif()
endif()

if(CNOR_QEMU_USE_DYNAMIC_MODULE)
    include("${PROJECT_SOURCE_DIR}/targets/qemu/module/build.cmake")
    cnor_qemu_module_build(cnor_x86_multiboot x86 ON)
endif()

if(CNOR_NATIVE_TESTS)
    add_subdirectory(test)
endif()
