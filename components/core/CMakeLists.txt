cmake_minimum_required(VERSION 3.13)
project(cnor_core LANGUAGES C)
include("../../cmake/parts.cmake")
cnor_project_tests()
cnor_require_lh()
add_library(cnor_core_headers INTERFACE)
target_include_directories(cnor_core_headers INTERFACE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(cnor_core_headers INTERFACE lh_core)

add_subdirectory(src/cnor/pixel ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/load/source ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/load/source/memory ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/service ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/memory/map ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/memory/physical ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/memory/virtual ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/memory/space ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/syscall ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/elf32 ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process/pages ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process/load ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process/task ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process/preempt ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/process/instance ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/user/service ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/user/memory ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/user/memory/string ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/user/console ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/ipc ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/ipc/channel ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/console/input ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/boot)
add_subdirectory(src/cnor/module)
add_subdirectory(src/cnor/kernel)
add_subdirectory(src/cnor/irq ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/exception ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/timer ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/event ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/time/deadline ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/scheduler ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/scheduler/quantum ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/task/sleep ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/task/stack ${CNOR_PART_EXCLUDE})
add_subdirectory(src/cnor/task/preempt ${CNOR_PART_EXCLUDE})
add_library(cnor_core INTERFACE)
target_link_libraries(cnor_core INTERFACE cnor_kernel)

add_subdirectory(tests/src/cnor/elf32)

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_load_source_memory_tests
        SOURCES tests/src/cnor/load/source/memory.c
        LIBRARIES cnor_load_source_memory)
    cnor_add_tests(cnor_load_source_tests
        SOURCES tests/src/cnor/load/source.c
        LIBRARIES cnor_load_source)
    cnor_add_tests(cnor_pixel_tests
        SOURCES tests/src/cnor/pixel.c
        LIBRARIES cnor_pixel)
    cnor_add_tests(cnor_service_tests
        SOURCES tests/src/cnor/service.c
        LIBRARIES cnor_service)
    cnor_add_tests(cnor_user_service_tests
        SOURCES tests/src/cnor/user/service.c
        LIBRARIES cnor_user_service)
    cnor_add_tests(cnor_user_console_tests
        SOURCES tests/src/cnor/user/console.c
        LIBRARIES cnor_user_console cnor_console_input)
    cnor_add_tests(cnor_contract_tests
        SOURCES tests/src/cnor/contracts.c
        LIBRARIES cnor_core)
    cnor_add_tests(cnor_irq_tests
        SOURCES tests/src/cnor/irq.c
        LIBRARIES cnor_irq)
    cnor_add_tests(cnor_physical_tests
        SOURCES tests/src/cnor/physical.c
        LIBRARIES cnor_memory_physical)
    cnor_add_tests(cnor_virtual_tests
        SOURCES tests/src/cnor/virtual.c
        LIBRARIES cnor_memory_virtual)
    cnor_add_tests(cnor_space_tests
        SOURCES tests/src/cnor/space.c
        LIBRARIES cnor_memory_space)
    cnor_add_tests(cnor_syscall_tests
        SOURCES tests/src/cnor/syscall.c
        LIBRARIES cnor_syscall)
    cnor_add_tests(cnor_process_tests
        SOURCES tests/src/cnor/process.c
        LIBRARIES cnor_process_preempt)
    cnor_add_tests(cnor_ipc_tests
        SOURCES tests/src/cnor/ipc.c
        LIBRARIES cnor_ipc)
    cnor_add_tests(cnor_console_tests
        SOURCES tests/src/cnor/console.c
        LIBRARIES cnor_console_input)
    cnor_add_tests(cnor_channel_tests
        SOURCES tests/src/cnor/channel.c
        LIBRARIES cnor_ipc_channel)
    cnor_add_tests(cnor_exception_tests
        SOURCES tests/src/cnor/exception.c
        LIBRARIES cnor_exception)
    cnor_add_tests(cnor_scheduler_tests
        SOURCES tests/src/cnor/scheduler.c
        LIBRARIES cnor_scheduler)
    cnor_add_tests(cnor_wait_tests
        SOURCES tests/src/cnor/wait.c
        LIBRARIES cnor_scheduler)
    cnor_add_tests(cnor_deadline_tests
        SOURCES tests/src/cnor/deadline.c
        LIBRARIES cnor_deadline)
    cnor_add_tests(cnor_sleep_tests
        SOURCES tests/src/cnor/sleep.c
        LIBRARIES cnor_sleep)
    cnor_add_tests(cnor_stack_tests
        SOURCES tests/src/cnor/stack.c
        LIBRARIES cnor_stack_task)
    cnor_add_tests(cnor_preempt_tests
        SOURCES tests/src/cnor/preempt.c
        LIBRARIES cnor_preempt)
    cnor_add_tests(cnor_quantum_tests
        SOURCES tests/src/cnor/quantum.c
        LIBRARIES cnor_quantum)
    cnor_add_tests(cnor_timer_tests
        SOURCES tests/src/cnor/timer.c
        LIBRARIES cnor_timer)
endif()
