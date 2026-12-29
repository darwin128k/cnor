enable_language(ASM)
add_executable(cnor_arm_db2010
    start.c memory.c clock.c paging.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/user.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/layout.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/fault.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/memory/user.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/paging.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/paging/register.S"
    "${PROJECT_SOURCE_DIR}/adapters/boot/db2010/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/irq/irq.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/timer/timer.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/mmio.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/interrupt/mask.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/exception/exception.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/entry.S"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/process/process.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/context.c"
    "${PROJECT_SOURCE_DIR}/adapters/hardware/arm/task/entry.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/task.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/stack.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/preempt.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/wait.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/sleep.c")
target_include_directories(cnor_arm_db2010 PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_db2010 PRIVATE cnor_core cnor_db2010_handoff
    cnor_memory_physical cnor_irq cnor_timer cnor_exception cnor_process_preempt cnor_ipc_channel cnor_scheduler
    cnor_stack_task cnor_preempt cnor_sleep gcc)
target_compile_options(cnor_arm_db2010 PRIVATE ${CNOR_ARM_C_FLAGS})
set_target_properties(cnor_arm_db2010 PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")
set(CNOR_DB2010_QEMU_EXECUTABLE "" CACHE FILEPATH "Patched W810i DB2010 QEMU executable")
set(CNOR_DB2010_IMAGE "${CMAKE_CURRENT_BINARY_DIR}/cnor_arm_db2010.bin")
option(CNOR_DB2010_USE_LCD "Enable the optional firmware-free W810i PIO LCD display probe" OFF)
set(CNOR_DB2010_LCD_PROFILE "")
if(CNOR_DB2010_USE_LCD)
    set(CNOR_DB2010_LCD_PROFILE "  \"pdi\": {\"profile\": \"w810-r61500-native-pio\"},\n")
    target_sources(cnor_arm_db2010 PRIVATE lcd/probe.c
        "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/pdi/pdi.c"
        "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/lcd/lcd.c")
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_db2010_pdi_packet cnor_device_binding
        cnor_service cnor_display)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_LCD=1)
endif()
option(CNOR_DB2010_USE_KEYPAD "Enable the optional W810i keypad input service probe" OFF)
set(CNOR_DB2010_KEYPAD_PROFILE "")
set(CNOR_DB2010_KEYPAD_IRQ_REGISTERS "")
if(CNOR_DB2010_USE_KEYPAD)
    set(CNOR_DB2010_KEYPAD_PROFILE "  \"keypad\": {\"profile\": \"w810-control-ideal-contacts\"},\n")
    set(CNOR_DB2010_KEYPAD_IRQ_REGISTERS
        "    {\"address\": 4211213060, \"width\": 4, \"initial_value\": null, \"read_or_mask\": 0, \"name\": \"tertiary-mask\"},\n    {\"address\": 4211213080, \"width\": 4, \"initial_value\": null, \"read_or_mask\": 0, \"name\": \"tertiary-ack\"},\n")
    target_sources(cnor_arm_db2010 PRIVATE keypad/probe.c
        "${PROJECT_SOURCE_DIR}/adapters/hardware/db2010/keypad/keypad.c")
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_db2010_keypad_matrix cnor_device_binding cnor_service)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_KEYPAD=1)
endif()
option(CNOR_DB2010_USE_USER_SERVICES "Enable the unprivileged user device service proof" OFF)
if(CNOR_DB2010_USE_USER_SERVICES)
    if(NOT CNOR_DB2010_USE_LCD OR NOT CNOR_DB2010_USE_KEYPAD)
        message(FATAL_ERROR "The user device proof requires both optional providers")
    endif()
    target_sources(cnor_arm_db2010 PRIVATE user/probe.c)
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_user_service cnor_user_device_input
        cnor_user_device_display cnor_user_device_input_wait)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_USER_SERVICES=1)
endif()
configure_file(state.json.in state.json @ONLY)
add_custom_command(OUTPUT "${CNOR_DB2010_IMAGE}"
    COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:cnor_arm_db2010>" "${CNOR_DB2010_IMAGE}"
    DEPENDS cnor_arm_db2010 VERBATIM)
add_custom_target(cnor_db2010_image DEPENDS "${CNOR_DB2010_IMAGE}")
if(CNOR_DB2010_USE_USER_SERVICES)
    add_custom_target(cnor_db2010_user_service_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            -DCNOR_DB2010_KEYPAD=ON -DCNOR_DB2010_USER_SERVICES=ON
            "-DCNOR_LCD_CAPTURE=${CMAKE_CURRENT_BINARY_DIR}/panel.hex"
            -P "${PROJECT_SOURCE_DIR}/tools/check-db2010-lcd.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
elseif(CNOR_DB2010_USE_LCD)
    add_custom_target(cnor_db2010_lcd_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            "-DCNOR_DB2010_KEYPAD=${CNOR_DB2010_USE_KEYPAD}"
            "-DCNOR_LCD_CAPTURE=${CMAKE_CURRENT_BINARY_DIR}/panel.hex"
            -P "${PROJECT_SOURCE_DIR}/tools/check-db2010-lcd.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
elseif(CNOR_DB2010_USE_KEYPAD)
    add_custom_target(cnor_db2010_keypad_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            -P "${PROJECT_SOURCE_DIR}/tools/check-db2010-keypad.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
else()
    add_custom_target(cnor_db2010_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            -P "${PROJECT_SOURCE_DIR}/tools/check-db2010.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
endif()

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_arm_db2010 arm)
