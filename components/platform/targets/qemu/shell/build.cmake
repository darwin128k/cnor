# Build the shell and its programs as separate ELF files and place them, together
# with two texts, into one read-only volume inside the kernel.
function(cnor_qemu_shell_build kernel arch)
    set(root "${PROJECT_SOURCE_DIR}/targets/qemu/shell")
    set(common "${root}/program/print.c" "${root}/program/exit.c")
    cnor_user_elf(${kernel}_shell_elf ${arch} "${root}/program/shell.c" "${root}/program/line.c" ${common})
    cnor_user_elf(${kernel}_hello_elf ${arch} "${root}/program/hello.c" ${common})
    cnor_user_elf(${kernel}_crash_elf ${arch} "${root}/program/crash.c" ${common})
    set(definitions "CNOR_QEMU_README=\"${root}/files/readme.txt\""
        "CNOR_QEMU_SECRET=\"${root}/files/secret.txt\"")
    set(files "${root}/files/readme.txt" "${root}/files/secret.txt")
    foreach(name SHELL HELLO CRASH)
        string(TOLOWER "${name}" lower)
        set(program ${kernel}_${lower}_elf)
        target_include_directories(${program} PRIVATE "${CNOR_COMPONENTS}/fs/include"
            "${CNOR_COMPONENTS}/sys/include")
        # Keep only the functions of LH that are used, and do not pad the files to
        # the 64 KiB segments that the ARM linker assumes.
        target_link_libraries(${program} PRIVATE "-Wl,--gc-sections" "-Wl,-z,max-page-size=4096")
        # A copy at a known path: the assembler cannot expand a generator expression.
        set(file "${CMAKE_CURRENT_BINARY_DIR}/shell-${lower}.elf")
        add_custom_command(OUTPUT "${file}"
            COMMAND "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE:${program}>" "${file}"
            DEPENDS ${program} VERBATIM)
        list(APPEND files "${file}")
        list(APPEND definitions "CNOR_QEMU_${name}_ELF=\"${file}\"")
    endforeach()
    set_source_files_properties("${root}/volume.S" PROPERTIES
        COMPILE_DEFINITIONS "${definitions}" OBJECT_DEPENDS "${files}")
    target_sources(${kernel} PRIVATE "${root}/volume.S" "${root}/host.c" ${files})
    target_link_libraries(${kernel} PRIVATE cnor_user_console cnor_sys_user_directory cnor_sys_user_clock)
    # Discard unused calendar functions of LH, which divide 64-bit numbers.
    set_property(TARGET ${kernel} APPEND_STRING PROPERTY LINK_FLAGS " -Wl,--gc-sections")
    target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_SHELL=1)
endfunction()

# Add the driver of the native disk and the volumes on it: growing FAT or read-only ext2.
function(cnor_qemu_shell_disk kernel)
    target_sources(${kernel} PRIVATE "${PROJECT_SOURCE_DIR}/targets/qemu/disk.c" ${ARGN})
    target_link_libraries(${kernel} PRIVATE cnor_fs_fat_resize cnor_fs_fat_create
        cnor_fs_fat_remove cnor_fs_fat_mkdir cnor_fs_fat_rename cnor_fs_fat_stamp cnor_fs_fat_write
        cnor_fs_ext2)
    target_compile_definitions(${kernel} PRIVATE CNOR_QEMU_USE_DISK=1)
endfunction()
