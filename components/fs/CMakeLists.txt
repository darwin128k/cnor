cmake_minimum_required(VERSION 3.13)
project(cnor_fs LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
cnor_require_lh()

# Contracts without an implementation, such as the clock.
add_library(cnor_fs_headers INTERFACE)
target_include_directories(cnor_fs_headers INTERFACE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(cnor_fs_headers INTERFACE lh_core)

add_subdirectory(src/cnor/fs/block ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs/block/bytes ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs/clock ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs/utf16 ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs/vfs ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/fs/vfs/read ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/ramdisk ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/extent ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/ext2 ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/write ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/allocation ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/stamp ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/resize ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/alias ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/lfn/encode ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/entry ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/create ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/remove ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/mkdir ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat/rename ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat16 ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/fat32 ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/gpt ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/mstick ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/mbr ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/sd ${CNOR_PART_EXCLUDE})

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_fs_utf16_tests
        SOURCES tests/src/cnor/fs/utf16.c
        LIBRARIES cnor_fs_utf16)
    cnor_add_tests(cnor_fs_clock_tests
        SOURCES tests/src/cnor/fs/clock.c
        LIBRARIES cnor_fs_clock_seconds)
    cnor_add_tests(cnor_fs_block_tests
        SOURCES tests/src/cnor/fs/block.c
        LIBRARIES cnor_fs_block_bytes cnor_fs_ramdisk)
    cnor_add_tests(cnor_fs_mbr_tests
        SOURCES tests/src/adapters/mbr/test.c
        LIBRARIES cnor_fs_mbr cnor_fs_ramdisk)
    cnor_add_tests(cnor_fs_gpt_tests
        SOURCES tests/src/adapters/gpt/test.c
        LIBRARIES cnor_fs_gpt cnor_fs_ramdisk)
    cnor_add_tests(cnor_fs_ext2_tests
        SOURCES tests/src/adapters/ext2/test.c
        LIBRARIES cnor_fs_ext2 cnor_fs_vfs cnor_fs_ramdisk)
    if(NOT CNOR_NATIVE_TESTS)
        cnor_add_tests(cnor_fs_ext2_image_tests
            SOURCES tests/src/adapters/ext2/image.c
            LIBRARIES cnor_fs_ext2 cnor_fs_vfs cnor_fs_ramdisk)
    endif()
    cnor_add_tests(cnor_fs_mstick_tests
        SOURCES tests/src/adapters/mstick/test.c
        LIBRARIES cnor_fs_mstick_pro)
    cnor_add_tests(cnor_fs_sd_tests
        SOURCES tests/src/adapters/sd/card.c
        LIBRARIES cnor_fs_sd_card)
    cnor_add_tests(cnor_fs_fat16_tests
        SOURCES tests/src/adapters/fat16/test.c
        LIBRARIES cnor_fs_fat16 cnor_fs_vfs cnor_fs_ramdisk)
    cnor_add_tests(cnor_fs_fat32_tests
        SOURCES tests/src/adapters/fat32/test.c
        LIBRARIES cnor_fs_fat32 cnor_fs_fat16 cnor_fs_vfs cnor_fs_ramdisk
        MEMORY 40)
    cnor_add_tests(cnor_fs_fat_alias_tests
        SOURCES tests/src/adapters/fat/alias.c
        LIBRARIES cnor_fs_fat_alias cnor_fs_fat_lfn_encode)
    # The same mutation cases run with a small FAT16 medium or a large FAT32 medium.
    # Each reserves two complete copies, plus the test machine's stack and code.
    foreach(variant fat16 fat32)
        if(variant STREQUAL "fat16")
            set(wide 0)
            set(memory 8)
        else()
            set(wide 1)
            set(memory 72)
        endif()
        set(write_target cnor_fs_${variant}_write_tests)
        set(grow_target cnor_fs_${variant}_grow_tests)
        cnor_add_tests(${write_target}
            SOURCES tests/src/adapters/fat/write/test.c
            LIBRARIES cnor_fs_fat_write cnor_fs_vfs cnor_fs_ramdisk
            MEMORY ${memory})
        cnor_add_tests(${grow_target}
            SOURCES tests/src/adapters/fat/grow.c
            LIBRARIES cnor_fs_fat_rename cnor_fs_fat_remove cnor_fs_fat_mkdir cnor_fs_fat_resize cnor_fs_fat_create cnor_fs_fat_stamp cnor_fs_fat_write cnor_fs_vfs cnor_fs_ramdisk
            MEMORY ${memory})
        # A board unable to hold an image registers a disabled test, not a target.
        foreach(target ${write_target} ${grow_target})
            if(TARGET ${target})
                target_compile_definitions(${target} PRIVATE CNOR_TEST_FAT_WIDE=${wide})
            endif()
        endforeach()
    endforeach()
    option(CNOR_TEST_FAT16_IMAGE "Test an independently formatted FAT16 image" OFF)
    option(CNOR_TEST_FAT32_IMAGE "Test an independently formatted FAT32 image" OFF)
    if(CNOR_TEST_FAT16_IMAGE OR CNOR_TEST_FAT32_IMAGE)
        find_program(CNOR_MKFS_FAT NAMES mkfs.fat)
        find_program(CNOR_MMD NAMES mmd)
        find_program(CNOR_MCOPY NAMES mcopy)
        find_program(CNOR_FSCK_FAT NAMES fsck.fat)
        if(NOT CNOR_MKFS_FAT OR NOT CNOR_MMD OR NOT CNOR_MCOPY OR NOT CNOR_FSCK_FAT)
            message(FATAL_ERROR "FAT image test requires mkfs.fat, fsck.fat, mmd and mcopy")
        endif()
        # Its only case needs an image, which the scripts below prepare.
        cnor_require_test()
        add_executable(cnor_fs_fat_image_tests tests/src/adapters/fat/image.c)
        target_link_libraries(cnor_fs_fat_image_tests PRIVATE cnor_test cnor_fs_fat_rename cnor_fs_fat_remove cnor_fs_fat_mkdir cnor_fs_fat_create cnor_fs_fat_resize cnor_fs_fat_write cnor_fs_fat16 cnor_fs_fat32 cnor_fs_vfs cnor_fs_ramdisk)
        if(CNOR_TEST_FAT16_IMAGE)
            add_test(NAME fs.fat16.external_image COMMAND "${CMAKE_COMMAND}"
                "-DMKFS=${CNOR_MKFS_FAT}" "-DMMD=${CNOR_MMD}" "-DMCOPY=${CNOR_MCOPY}"
                "-DFSCK=${CNOR_FSCK_FAT}"
                "-DPROBE=$<TARGET_FILE:cnor_fs_fat_image_tests>"
                "-DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/fat16-image"
                -P "${PROJECT_SOURCE_DIR}/tests/src/adapters/fat/image.cmake")
        endif()
        if(CNOR_TEST_FAT32_IMAGE)
            add_test(NAME fs.fat32.external_image COMMAND "${CMAKE_COMMAND}"
                "-DMKFS=${CNOR_MKFS_FAT}" "-DMMD=${CNOR_MMD}" "-DMCOPY=${CNOR_MCOPY}"
                "-DFSCK=${CNOR_FSCK_FAT}"
                "-DPROBE=$<TARGET_FILE:cnor_fs_fat_image_tests>" "-DFAT_VARIANT=32"
                "-DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/fat32-image"
                -P "${PROJECT_SOURCE_DIR}/tests/src/adapters/fat/image.cmake")
        endif()
    endif()
    cnor_add_tests(cnor_fs_vfs_tests
        SOURCES tests/src/cnor/fs/vfs.c
        LIBRARIES cnor_fs_vfs_read cnor_fs_extent cnor_fs_ramdisk)
endif()
