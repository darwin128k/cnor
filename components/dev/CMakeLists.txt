cmake_minimum_required(VERSION 3.13)
project(cnor_dev LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
cnor_require(core cnor_core)
# Consumers of descriptor types do not need the device implementation.
add_library(cnor_dev_headers INTERFACE)
target_include_directories(cnor_dev_headers INTERFACE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(cnor_dev_headers INTERFACE cnor_core_headers lh_core)

add_subdirectory(src/cnor/dev/flash/nor ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/xip ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/resource ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/binding ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/display ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/input ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/input/wait ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/user ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/dev/user/input/wait ${CNOR_PART_EXCLUDE})

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_dev_flash_nor_tests
        SOURCES tests/src/cnor/dev/flash/nor.c
        LIBRARIES cnor_dev_flash_nor)
    cnor_add_tests(cnor_dev_xip_tests
        SOURCES tests/src/cnor/dev/xip.c
        LIBRARIES cnor_dev_xip)
    cnor_add_tests(cnor_dev_tests
        SOURCES tests/src/cnor/dev.c
        LIBRARIES cnor_dev_binding)
    cnor_add_tests(cnor_dev_display_tests
        SOURCES tests/src/cnor/dev/display.c
        LIBRARIES cnor_dev_display)
    cnor_add_tests(cnor_dev_input_wait_tests
        SOURCES tests/src/cnor/dev/input/wait.c
        LIBRARIES cnor_dev_user_input_wait cnor_dev_input)
    cnor_add_tests(cnor_dev_user_tests
        SOURCES tests/src/cnor/dev/user.c
        LIBRARIES cnor_dev_user_input cnor_dev_user_display)
    cnor_add_tests(cnor_dev_input_tests
        SOURCES tests/src/cnor/dev/input.c
        LIBRARIES cnor_dev_input)
endif()
