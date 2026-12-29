# Build an independent, position-independent C99 module, never linked into the kernel.
function(cnor_qemu_module_build kernel arch embed)
    set(root "${PROJECT_SOURCE_DIR}/targets/qemu/module")
    set(program "${kernel}_native_module")
    set(debug_option "")
    if(arch STREQUAL "x86")
        set(CNOR_QEMU_MODULE_FORMAT elf32-i386)
        set(CNOR_QEMU_MODULE_MACHINE 3)
        set(flags ${CNOR_X86_C_FLAGS})
        set(link_flags "-m32 -no-pie")
        # GCC at -O0 emits an unused GOT setup even for this import-free C fixture.
        # Preserve debug information, but eliminate that forbidden relocation.
        set(debug_option "$<$<CONFIG:Debug>:-Og>")
    elseif(arch STREQUAL "arm")
        set(CNOR_QEMU_MODULE_FORMAT elf32-littlearm)
        set(CNOR_QEMU_MODULE_MACHINE 40)
        set(flags ${CNOR_ARM_C_FLAGS})
        set(link_flags "")
        target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_MODULE_ARM=1)
    else()
        message(FATAL_ERROR "Unsupported native module smoke architecture")
    endif()
    set(link "${CMAKE_CURRENT_BINARY_DIR}/module-link.ld")
    configure_file("${root}/link.ld.in" "${link}" @ONLY)
    add_executable(${program} "${root}/payload.c" "${root}/manifest.S")
    target_include_directories(${program} PRIVATE "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/include")
    target_compile_options(${program} PRIVATE ${flags} -fPIC ${debug_option} -Wall -Wextra -Wpedantic -Werror)
    set_target_properties(${program} PROPERTIES SUFFIX ".elf"
        LINK_FLAGS "${link_flags} -nostdlib -Wl,-T,${link} -Wl,--build-id=none -Wl,--no-undefined"
        LINK_DEPENDS "${link}")
    set(image "${CMAKE_CURRENT_BINARY_DIR}/runtime.cnm")
    add_custom_command(OUTPUT "${image}"
        COMMAND "${CMAKE_OBJCOPY}" -O binary -j .cnor "$<TARGET_FILE:${program}>" "${image}"
        DEPENDS ${program} VERBATIM)
    set(CNOR_QEMU_MODULE_IMAGE "${image}" PARENT_SCOPE)
    target_sources(${kernel} PRIVATE "${root}/probe.c" "${root}/native.c" "${root}/${arch}.S")
    target_link_libraries(${kernel} PRIVATE cnor_module_image_file)
    if(embed)
        set(assembly "${CMAKE_CURRENT_BINARY_DIR}/module-image.S")
        add_custom_command(OUTPUT "${assembly}"
            COMMAND "${CMAKE_COMMAND}" "-DCNOR_MODULE_IMAGE=${image}" "-DCNOR_ASSEMBLY=${assembly}"
                -P "${root}/embed.cmake"
            DEPENDS "${image}" "${root}/embed.cmake" VERBATIM)
        set_source_files_properties("${assembly}" PROPERTIES OBJECT_DEPENDS "${image}")
        target_sources(${kernel} PRIVATE "${assembly}" "${root}/ram.c")
        target_link_libraries(${kernel} PRIVATE cnor_ramdisk cnor_extent)
        target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_DYNAMIC_MODULE=1)
    endif()
endfunction()
