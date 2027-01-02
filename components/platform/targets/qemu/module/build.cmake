# Build an independent, position-independent C11 module, never linked into the kernel.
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
        target_sources(${kernel} PRIVATE "${root}/paging/arm.c")
    else()
        message(FATAL_ERROR "Unsupported native module smoke architecture")
    endif()
    set(link "${CMAKE_CURRENT_BINARY_DIR}/module-link.ld")
    set(CNOR_QEMU_MODULE_ID 2)
    set(CNOR_QEMU_MODULE_IMPORTS 1)
    set(CNOR_QEMU_MODULE_EXPORTS 2)
    configure_file("${root}/link.ld.in" "${link}" @ONLY)
    add_executable(${program} "${root}/payload.c" "${root}/manifest.S" "${root}/callback/${arch}.S")
    target_include_directories(${program} PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(${program} PRIVATE lh_core cnor_core_headers cnor_dev_headers)
    target_compile_options(${program} PRIVATE ${flags} -fPIC ${debug_option} -Wall -Wextra -Wpedantic -Werror)
    set_target_properties(${program} PROPERTIES SUFFIX ".elf"
        LINK_FLAGS "${link_flags} -nostdlib -Wl,-T,${link} -Wl,--build-id=none -Wl,--no-undefined"
        LINK_DEPENDS "${link}")
    set(image "${CMAKE_CURRENT_BINARY_DIR}/runtime.cnm")
    add_custom_command(OUTPUT "${image}"
        COMMAND "${CMAKE_OBJCOPY}" -O binary -j .cnor "$<TARGET_FILE:${program}>" "${image}"
        DEPENDS ${program} VERBATIM)
    if(CNOR_QEMU_USE_SIGNED_MODULE)
        if(NOT TARGET cnor_module_ed25519)
            message(FATAL_ERROR "Signed module smoke requires CNOR_MONOCYPHER_SOURCE_DIR")
        endif()
        find_program(CNOR_MODULE_HOST_CC NAMES cc gcc clang NO_CMAKE_FIND_ROOT_PATH)
        find_program(CNOR_MODULE_OPENSSL NAMES openssl NO_CMAKE_FIND_ROOT_PATH)
        if(NOT CNOR_MODULE_HOST_CC OR NOT CNOR_MODULE_OPENSSL)
            message(FATAL_ERROR "Signed module smoke requires a host C11 compiler and OpenSSL")
        endif()
        set(tool "${CMAKE_CURRENT_BINARY_DIR}/module-envelope")
        if(CMAKE_HOST_WIN32)
            set(tool "${tool}.exe")
        endif()
        add_custom_command(OUTPUT "${tool}"
            COMMAND "${CNOR_MODULE_HOST_CC}" -std=c11 -O2 -Wall -Wextra -Werror
                "-I${PROJECT_SOURCE_DIR}" "-I${CNOR_COMPONENTS}/runtime/include"
                "${root}/sign/envelope.c" -o "${tool}"
            DEPENDS "${root}/sign/envelope.c" "${root}/sign/fixture.h"
                "${CNOR_COMPONENTS}/runtime/include/cnor/module/image/signed/format.h" VERBATIM)
        # A distinct native executable exports the service imported by the driver.
        set(provider "${kernel}_native_provider")
        set(provider_link "${CMAKE_CURRENT_BINARY_DIR}/provider-link.ld")
        set(CNOR_QEMU_MODULE_ID 1)
        set(CNOR_QEMU_MODULE_IMPORTS 0)
        set(CNOR_QEMU_MODULE_EXPORTS 1)
        configure_file("${root}/link.ld.in" "${provider_link}" @ONLY)
        add_executable(${provider} "${root}/provider/payload.c"
            "${root}/provider/manifest.S" "${root}/provider/${arch}.S")
        target_include_directories(${provider} PRIVATE "${PROJECT_SOURCE_DIR}")
        target_link_libraries(${provider} PRIVATE lh_core cnor_core_headers)
        target_compile_options(${provider} PRIVATE ${flags} -fPIC ${debug_option} -Wall -Wextra -Wpedantic -Werror)
        set_target_properties(${provider} PROPERTIES SUFFIX ".elf"
            LINK_FLAGS "${link_flags} -nostdlib -Wl,-T,${provider_link} -Wl,--build-id=none -Wl,--no-undefined"
            LINK_DEPENDS "${provider_link}")
        set(provider_image "${CMAKE_CURRENT_BINARY_DIR}/provider.cnm")
        add_custom_command(OUTPUT "${provider_image}"
            COMMAND "${CMAKE_OBJCOPY}" -O binary -j .cnor "$<TARGET_FILE:${provider}>" "${provider_image}"
            DEPENDS ${provider} VERBATIM)
        set(provider_signed "${CMAKE_CURRENT_BINARY_DIR}/provider-signed.cnm")
        set(signed "${CMAKE_CURRENT_BINARY_DIR}/runtime-signed.cnm")
        set(public "${CMAKE_CURRENT_BINARY_DIR}/module-public.h")
        add_custom_command(OUTPUT "${signed}" "${provider_signed}" "${public}"
            COMMAND "${CMAKE_COMMAND}" "-DCNOR_ENVELOPE_TOOL=${tool}"
                "-DCNOR_OPENSSL=${CNOR_MODULE_OPENSSL}" "-DCNOR_UNSIGNED=${image}"
                "-DCNOR_SIGNED=${signed}" "-DCNOR_PUBLIC_HEADER=${public}"
                "-DCNOR_PROVIDER_UNSIGNED=${provider_image}" "-DCNOR_PROVIDER_SIGNED=${provider_signed}"
                -P "${root}/sign/sign.cmake"
            DEPENDS "${image}" "${provider_image}" "${tool}" "${root}/sign/sign.cmake" VERBATIM)
        add_custom_target(${kernel}_signed_image DEPENDS "${signed}" "${provider_signed}" "${public}")
        add_dependencies(${kernel} ${kernel}_signed_image)
        set(CNOR_QEMU_MODULE_TARGET "${kernel}_signed_image" PARENT_SCOPE)
        set(image "${signed}")
        target_sources(${kernel} PRIVATE "${root}/sign/load.c")
        target_include_directories(${kernel} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
        target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_SIGNED_MODULE=1)
        target_link_libraries(${kernel} PRIVATE cnor_sys_module_image_signed_file cnor_module_ed25519 cnor_sys_dev_catalog_file)
        # Discard unused upstream algorithms, notably their unrelated runtime support.
        set_property(TARGET ${kernel} APPEND_STRING PROPERTY LINK_FLAGS " -Wl,--gc-sections")
    endif()
    set(CNOR_QEMU_MODULE_IMAGE "${image}" PARENT_SCOPE)
    set(CNOR_QEMU_PROVIDER_IMAGE "${provider_signed}" PARENT_SCOPE)
    # The common proof reuses the native stack backend chosen by the board.
    target_sources(${kernel} PRIVATE
        "${root}/probe.c" "${root}/native.c" "${root}/${arch}.S"
        "${root}/lifecycle/lifecycle.c" "${root}/hardware/hardware.c"
        "${root}/task/task.c" "${root}/task/${arch}.c")
    # Both signed and unsigned probes share the fixture's driver descriptor.
    target_link_libraries(${kernel} PRIVATE cnor_sys_module_image_file cnor_module_arena_pool
        cnor_module_irq cnor_module_timer cnor_module_deadline cnor_module_task cnor_stack_task
        cnor_dev_headers)
    if(embed)
        if(arch STREQUAL "x86")
            target_sources(${kernel} PRIVATE "${PROJECT_SOURCE_DIR}/targets/x86/multiboot/module.c")
        else()
            target_sources(${kernel} PRIVATE "${PROJECT_SOURCE_DIR}/targets/arm/versatile/module.c")
        endif()
        set(assembly "${CMAKE_CURRENT_BINARY_DIR}/module-image.S")
        add_custom_command(OUTPUT "${assembly}"
            COMMAND "${CMAKE_COMMAND}" "-DCNOR_MODULE_IMAGE=${image}" "-DCNOR_PROVIDER_IMAGE=${provider_signed}" "-DCNOR_ASSEMBLY=${assembly}"
                -P "${root}/embed.cmake"
            DEPENDS "${image}" ${provider_signed} "${root}/embed.cmake" VERBATIM)
        set_source_files_properties("${assembly}" PROPERTIES OBJECT_DEPENDS "${image}")
        target_sources(${kernel} PRIVATE "${assembly}" "${root}/ram.c")
        target_link_libraries(${kernel} PRIVATE cnor_fs_ramdisk cnor_fs_extent)
        target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_DYNAMIC_MODULE=1)
    endif()
endfunction()
