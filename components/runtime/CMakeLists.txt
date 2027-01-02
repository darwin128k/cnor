cmake_minimum_required(VERSION 3.13)
project(cnor_runtime LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
cnor_require(dev cnor_dev)

add_subdirectory(src/cnor/device/catalog ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/runtime ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/irq ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/timer ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/deadline ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/task ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/image ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/arena ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/arena/pool ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/image/signed ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/module/resolver ${CNOR_PART_EXCLUDE})
set(CNOR_MONOCYPHER_SOURCE_DIR "" CACHE PATH "Optional pinned Monocypher 4.0.3 source checkout")
if(CNOR_MONOCYPHER_SOURCE_DIR)
    add_subdirectory(adapters/crypto/ed25519 ${CNOR_PART_EXCLUDE})
endif()

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_module_image_tests
        SOURCES tests/src/cnor/module/image.c
        LIBRARIES cnor_module_image)
    cnor_add_tests(cnor_module_irq_tests
        SOURCES tests/src/cnor/module/irq.c
        LIBRARIES cnor_module_irq)
    cnor_add_tests(cnor_module_timer_tests
        SOURCES tests/src/cnor/module/timer.c
        LIBRARIES cnor_module_timer)
    cnor_add_tests(cnor_module_deadline_tests
        SOURCES tests/src/cnor/module/deadline.c
        LIBRARIES cnor_module_deadline)
    cnor_add_tests(cnor_module_task_tests
        SOURCES tests/src/cnor/module/task.c
        LIBRARIES cnor_module_task)
    cnor_add_tests(cnor_module_arena_tests
        SOURCES tests/src/cnor/module/arena.c
        LIBRARIES cnor_module_arena)
    cnor_add_tests(cnor_module_pool_tests
        SOURCES tests/src/cnor/module/pool.c
        LIBRARIES cnor_module_arena_pool)
    option(CNOR_TEST_HOST_WX "Test real RW/NX and RX modes on Linux x86-64" OFF)
    if(CNOR_TEST_HOST_WX)
        if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
            message(FATAL_ERROR "The hosted W^X proof requires Linux x86-64")
        endif()
        cnor_add_tests(cnor_module_wx_tests
            SOURCES tests/src/cnor/module/wx.c
            LIBRARIES cnor_module_arena)
    endif()
    cnor_add_tests(cnor_module_resolver_tests
        SOURCES tests/src/cnor/module/resolver.c
        LIBRARIES cnor_module_resolver cnor_load_source_memory cnor_module_irq cnor_module_timer cnor_module_deadline cnor_module_task)
    if(CNOR_MONOCYPHER_SOURCE_DIR)
        cnor_add_tests(cnor_ed25519_tests
            SOURCES tests/src/adapters/crypto/ed25519/test.c
            LIBRARIES cnor_module_ed25519)
    endif()
endif()
