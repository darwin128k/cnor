cmake_minimum_required(VERSION 3.13)
project(cnor_sys LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
cnor_require(fs cnor_fs_vfs)
cnor_require(runtime cnor_module_resolver)

add_subdirectory(src/cnor/sys/dev/catalog/file ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/process/load/file ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/process/launch ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/path ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/file ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/datetime ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/clock ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/directory ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/user/process ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/module/image/file ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/sys/module/image/signed/file ${CNOR_PART_EXCLUDE})

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_sys_dev_catalog_tests
        SOURCES tests/src/cnor/sys/dev/catalog.c
        LIBRARIES cnor_sys_dev_catalog_file cnor_fs_ramdisk cnor_fs_extent)
    cnor_add_tests(cnor_sys_module_runtime_tests
        SOURCES tests/src/cnor/sys/module/runtime.c
        LIBRARIES cnor_sys_module_image_file cnor_sys_module_image_signed_file cnor_fs_ramdisk cnor_fs_extent)
    cnor_add_tests(cnor_sys_user_file_tests
        SOURCES tests/src/cnor/sys/user/file.c
        LIBRARIES cnor_sys_user_file cnor_fs_ramdisk cnor_fs_extent)
    cnor_add_tests(cnor_sys_user_directory_tests
        SOURCES tests/src/cnor/sys/user/directory.c
        LIBRARIES cnor_sys_user_directory cnor_fs_ramdisk cnor_fs_extent)
    cnor_add_tests(cnor_sys_user_clock_tests
        SOURCES tests/src/cnor/sys/user/clock.c
        LIBRARIES cnor_sys_user_clock)
    cnor_add_tests(cnor_sys_user_process_tests
        SOURCES tests/src/cnor/sys/user/process.c
        LIBRARIES cnor_sys_user_process)
    cnor_add_tests(cnor_sys_process_load_tests
        SOURCES tests/src/cnor/sys/process/load.c
        LIBRARIES cnor_process_load cnor_process_instance cnor_sys_process_load_file cnor_fs_ramdisk cnor_fs_extent cnor_elf32_fixture)
endif()
