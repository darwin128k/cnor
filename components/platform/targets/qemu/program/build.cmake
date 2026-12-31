# Link a freestanding user program at the common user address.
function(cnor_user_elf program arch)
    set(root "${PROJECT_SOURCE_DIR}/targets/qemu/program")
    add_executable(${program} ${ARGN} "${root}/${arch}.S")
    target_include_directories(${program} PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(${program} PRIVATE lh_core cnor_core_headers cnor_dev_headers)
    target_compile_options(${program} PRIVATE "$<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic;-Werror>")
    if(arch STREQUAL "x86")
        target_compile_options(${program} PRIVATE ${CNOR_X86_C_FLAGS})
        set(native_flags "-m32 -no-pie")
    else()
        target_compile_options(${program} PRIVATE ${CNOR_ARM_C_FLAGS})
        set(native_flags "")
    endif()
    set_target_properties(${program} PROPERTIES SUFFIX ".elf"
        LINK_FLAGS "${native_flags} -nostdlib -Wl,-T,${root}/link.ld -Wl,--build-id=none -Wl,--no-undefined"
        LINK_DEPENDS "${root}/link.ld")
endfunction()

# Build a separate native user executable and embed the unmodified ELF as test input.
function(cnor_user_program kernel arch)
    set(program "${kernel}_user_elf")
    set(root "${PROJECT_SOURCE_DIR}/targets/qemu/program")
    cnor_user_elf(${program} ${arch} "${root}/main.c" "${root}/services/app.c")
    set(embedded "${CMAKE_CURRENT_BINARY_DIR}/user-elf.S")
    add_custom_command(OUTPUT "${embedded}"
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_ELF=$<TARGET_FILE:${program}>"
            "-DCNOR_ASSEMBLY=${embedded}" -P "${CNOR_REPO_ROOT}/tools/embed-elf.cmake"
        DEPENDS ${program} "${CNOR_REPO_ROOT}/tools/embed-elf.cmake" VERBATIM)
    target_sources(${kernel} PRIVATE "${embedded}" "${root}/probe.c" "${root}/image.c" "${root}/cancel.c")
    target_link_libraries(${kernel} PRIVATE cnor_process_load cnor_process_instance)
    if(CNOR_QEMU_USE_VFS)
        target_include_directories(${program} PRIVATE "${CNOR_COMPONENTS}/fs/include"
            "${CNOR_COMPONENTS}/sys/include")
        target_sources(${kernel} PRIVATE "${root}/file/probe.c" "${root}/launch/probe.c" "${root}/slot.c")
        target_sources(${program} PRIVATE "${root}/file/app.c" "${root}/launch/app.c")
        target_compile_definitions(${program} PRIVATE CNOR_QEMU_USE_VFS=1)
        target_link_libraries(${kernel} PRIVATE cnor_sys_process_load_file cnor_fs_ramdisk cnor_fs_extent
            cnor_sys_user_file cnor_sys_user_process)
        target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_VFS=1)
        if(CNOR_DB2010_USE_MSTICK AND kernel STREQUAL "cnor_arm_db2010")
            target_sources(${kernel} PRIVATE "${PROJECT_SOURCE_DIR}/targets/arm/db2010/storage/load.c")
        elseif(CNOR_QEMU_USE_FAT16 OR CNOR_QEMU_USE_FAT32)
            if(CNOR_QEMU_USE_FAT32)
                set(fat_variant 32)
                target_link_libraries(${kernel} PRIVATE cnor_fs_fat32)
                target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_FAT32=1)
            else()
                set(fat_variant 16)
                target_link_libraries(${kernel} PRIVATE cnor_fs_fat16)
                target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_FAT16=1)
            endif()
            set(fat_assembly "${CMAKE_CURRENT_BINARY_DIR}/user-fat${fat_variant}.S")
            set(fat_image "${CMAKE_CURRENT_BINARY_DIR}/user-fat${fat_variant}.img")
            add_custom_command(OUTPUT "${fat_assembly}" "${fat_image}"
                COMMAND "${CMAKE_COMMAND}" "-DCNOR_ELF=$<TARGET_FILE:${program}>"
                    "-DCNOR_IMAGE=${fat_image}" "-DCNOR_ASSEMBLY=${fat_assembly}"
                    "-DCNOR_FAT_VARIANT=${fat_variant}"
                    "-DCNOR_MKFS_FAT=${CNOR_MKFS_FAT}" "-DCNOR_MMD=${CNOR_MMD}"
                    "-DCNOR_MCOPY=${CNOR_MCOPY}" -P "${root}/storage/fatimage.cmake"
                DEPENDS ${program} "${root}/storage/fatimage.cmake" VERBATIM)
            set_source_files_properties("${fat_assembly}" PROPERTIES OBJECT_DEPENDS "${fat_image}")
            target_sources(${kernel} PRIVATE "${fat_assembly}" "${root}/storage/fatload.c" "${root}/storage/fatdisk.c")
        else()
            target_sources(${kernel} PRIVATE "${root}/storage/load.c")
        endif()
    endif()
endfunction()
