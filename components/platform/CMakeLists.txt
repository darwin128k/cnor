cmake_minimum_required(VERSION 3.13)
project(cnor_platform LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
include("${CNOR_REPO_ROOT}/cmake/native.cmake")
cnor_require(core cnor_core)
cnor_require(dev cnor_dev)
cnor_require(fs cnor_fs_vfs)
cnor_require(fs cnor_fs_sd_card)

add_subdirectory(adapters/hardware/flash/nor/mapped ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/description/fdt ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/hardware/db2010/pdi ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/hardware/db2010/keypad ${CNOR_PART_EXCLUDE})
add_subdirectory(adapters/hardware/db2010/mstick ${CNOR_PART_EXCLUDE})
if(CNOR_QEMU_USE_VFS OR CNOR_QEMU_USE_DYNAMIC_MODULE OR CNOR_DB2010_USE_DYNAMIC_MODULE)
    cnor_require(sys cnor_sys_process_load_file)
endif()
add_subdirectory(adapters/boot/multiboot ${CNOR_PART_EXCLUDE})
if(CNOR_BUILD_X86_MULTIBOOT)
    add_subdirectory(targets/x86/multiboot "${CMAKE_BINARY_DIR}/targets/x86/multiboot")
endif()
add_subdirectory(adapters/boot/versatile ${CNOR_PART_EXCLUDE})
if(CNOR_BUILD_ARM_VERSATILE)
    add_subdirectory(targets/arm/versatile "${CMAKE_BINARY_DIR}/targets/arm/versatile")
endif()
if(CNOR_BUILD_ARM_VERSATILE_XIP)
    add_subdirectory(targets/arm/versatile/xip "${CMAKE_BINARY_DIR}/targets/arm/versatile/xip")
endif()
add_subdirectory(adapters/boot/db2010 ${CNOR_PART_EXCLUDE})
if(CNOR_BUILD_ARM_DB2010)
    add_subdirectory(targets/arm/db2010 "${CMAKE_BINARY_DIR}/targets/arm/db2010")
endif()

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_flash_nor_mapped_tests
        SOURCES tests/src/adapters/hardware/flash/nor.c
        LIBRARIES cnor_flash_nor_mapped)
    cnor_add_tests(cnor_pdi_tests
        SOURCES tests/src/adapters/hardware/db2010/pdi.c
        LIBRARIES cnor_db2010_pdi_packet)
    cnor_add_tests(cnor_fdt_tests
        SOURCES tests/src/adapters/description/fdt/test.c tests/src/adapters/description/fdt/fixture.c targets/arm/versatile/clock/normalize.c
        LIBRARIES cnor_fdt cnor_dev)
    cnor_add_tests(cnor_keypad_tests
        SOURCES tests/src/adapters/hardware/db2010/keypad.c
        LIBRARIES cnor_db2010_keypad_matrix)
    # Parts of the test machines themselves.
    cnor_add_tests(cnor_test_name_tests
        SOURCES "${CNOR_REPO_ROOT}/tests/native/tests/name.c" "${CNOR_REPO_ROOT}/tests/src/cnor/test/machine/name.c"
        LIBRARIES lh_core)
    cnor_add_tests(cnor_test_fault_tests
        SOURCES "${CNOR_REPO_ROOT}/tests/native/tests/fault.c" "${CNOR_REPO_ROOT}/tests/src/cnor/test/machine/fault.c"
        LIBRARIES cnor_core_headers lh_core)
    if(CNOR_NATIVE_TESTS)
        # The tests themselves need these functions on a board.
        cnor_add_tests(cnor_test_string_tests
            SOURCES "${CNOR_REPO_ROOT}/tests/native/tests/string.c"
            LIBRARIES lh_core)
    else()
        # The native drivers run on the host against simulated ports and registers.
        # These replace the access functions that a board itself needs.
        cnor_add_tests(cnor_ata_tests
            SOURCES tests/src/adapters/hardware/x86/ata.c adapters/hardware/x86/ata/ata.c
            LIBRARIES cnor_fs_block lh_core)
        target_include_directories(cnor_ata_tests PRIVATE "${PROJECT_SOURCE_DIR}")
        cnor_add_tests(cnor_pl181_tests
            SOURCES tests/src/adapters/hardware/arm/pl181.c adapters/hardware/arm/pl181/pl181.c
            LIBRARIES cnor_fs_sd_card lh_core)
        target_include_directories(cnor_pl181_tests PRIVATE "${PROJECT_SOURCE_DIR}")
        cnor_add_tests(cnor_semihost_console_tests
            SOURCES tests/src/targets/qemu/arm/semihost/console.c targets/qemu/arm/semihost/console.c
            LIBRARIES lh_core)
        target_include_directories(cnor_semihost_console_tests PRIVATE "${PROJECT_SOURCE_DIR}")
        cnor_add_tests(cnor_rtc_tests
            SOURCES tests/src/adapters/hardware/x86/rtc.c adapters/hardware/x86/rtc/rtc.c
            LIBRARIES lh_core)
        target_include_directories(cnor_rtc_tests PRIVATE "${PROJECT_SOURCE_DIR}")
        cnor_add_tests(cnor_pl031_tests
            SOURCES tests/src/adapters/hardware/arm/pl031.c adapters/hardware/arm/pl031/pl031.c
            LIBRARIES cnor_fs_clock_seconds lh_core)
        target_include_directories(cnor_pl031_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    endif()
    cnor_add_tests(cnor_multiboot_tests
        SOURCES tests/src/adapters/boot/multiboot.c
        LIBRARIES cnor_multiboot)
    cnor_add_tests(cnor_db2010_tests
        SOURCES tests/src/adapters/boot/db2010.c
        LIBRARIES cnor_db2010_handoff)
    cnor_add_tests(cnor_versatile_tests
        SOURCES tests/src/adapters/boot/versatile.c
        LIBRARIES cnor_versatile_handoff)
endif()
