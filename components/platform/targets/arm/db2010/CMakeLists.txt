enable_language(ASM)
add_executable(cnor_arm_db2010
    start.c memory.c clock.c paging.c
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/user.S"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/layout.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/virtual.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/space.c"
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/memory/roots.c"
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
target_link_libraries(cnor_arm_db2010 PRIVATE cnor_core lh_core cnor_db2010_handoff cnor_memory_physical cnor_irq
    cnor_timer cnor_exception cnor_process_preempt cnor_ipc_channel cnor_scheduler cnor_stack_task
    cnor_preempt cnor_sleep)
# After every archive: in Debug the assert messages of LH divide 64-bit numbers.
set(CMAKE_C_STANDARD_LIBRARIES "-lgcc")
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
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_db2010_pdi_packet cnor_dev_binding
        cnor_service cnor_dev_display)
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
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_db2010_keypad_matrix cnor_dev_binding cnor_service)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_KEYPAD=1)
endif()
option(CNOR_DB2010_USE_USER_SERVICES "Enable the unprivileged user device service proof" OFF)
if(CNOR_DB2010_USE_USER_SERVICES)
    if(NOT CNOR_DB2010_USE_LCD OR NOT CNOR_DB2010_USE_KEYPAD)
        message(FATAL_ERROR "The user device proof requires both optional providers")
    endif()
    target_sources(cnor_arm_db2010 PRIVATE user/probe.c)
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_user_service cnor_dev_user_input
        cnor_dev_user_display cnor_dev_user_input_wait)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_USER_SERVICES=1)
endif()
option(CNOR_DB2010_USE_MSTICK "Load native user ELF from a partitioned Memory Stick PRO card" OFF)
set(CNOR_DB2010_MSTICK_PROFILE "")
set(CNOR_DB2010_MSTICK_REGISTERS "")
set(CNOR_DB2010_CARD_IMAGE "")
set(CNOR_DB2010_RECORD_DIAGNOSTICS true)
if(CNOR_DB2010_USE_MSTICK)
    # Keep counters and the panel image; omit the large per-packet display diagnostic log.
    set(CNOR_DB2010_RECORD_DIAGNOSTICS false)
    if(NOT CNOR_QEMU_USE_VFS OR CNOR_QEMU_USE_FAT16 OR CNOR_QEMU_USE_FAT32)
        message(FATAL_ERROR "Memory Stick smoke requires VFS without an embedded FAT image")
    endif()
    find_program(CNOR_MKFS_FAT NAMES mkfs.fat)
    find_program(CNOR_MMD NAMES mmd)
    find_program(CNOR_MCOPY NAMES mcopy)
    find_program(CNOR_SFDISK NAMES sfdisk)
    find_program(CNOR_TRUNCATE NAMES truncate)
    find_program(CNOR_DD NAMES dd)
    if(NOT CNOR_MKFS_FAT OR NOT CNOR_MMD OR NOT CNOR_MCOPY OR NOT CNOR_SFDISK OR NOT CNOR_TRUNCATE OR NOT CNOR_DD)
        message(FATAL_ERROR "Memory Stick smoke requires mkfs.fat, mmd, mcopy, sfdisk, truncate and dd on the host")
    endif()
    set(CNOR_DB2010_CARD_IMAGE "${CMAKE_CURRENT_BINARY_DIR}/card.img")
    math(EXPR card_power "0xf900001e")
    math(EXPR card_detect "0xf9000028")
    math(EXPR card_direction "0xf900002a")
    set(CNOR_DB2010_MSTICK_REGISTERS
        "    {\"address\": ${card_power}, \"width\": 2, \"initial_value\": 0, \"read_or_mask\": 0, \"name\": \"card-power\"},\n    {\"address\": ${card_detect}, \"width\": 2, \"initial_value\": 0, \"read_or_mask\": 0, \"name\": \"card-detect\"},\n    {\"address\": ${card_direction}, \"width\": 2, \"initial_value\": 0, \"read_or_mask\": 0, \"name\": \"card-detect-direction\"},\n")
    target_sources(cnor_arm_db2010 PRIVATE storage/mount.c)
    target_link_libraries(cnor_arm_db2010 PRIVATE cnor_db2010_mstick cnor_dev_binding cnor_service
        cnor_fs_mbr cnor_fs_fat32)
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_MSTICK=1)
endif()
option(CNOR_DB2010_USE_DYNAMIC_MODULE "Load a trusted native module from the Memory Stick card" OFF)
set(CNOR_DB2010_MODULE_IMAGE "")
set(CNOR_DB2010_MODULE_DEPENDS "")
if(CNOR_DB2010_USE_DYNAMIC_MODULE)
    if(NOT CNOR_DB2010_USE_MSTICK)
        message(FATAL_ERROR "The native dynamic module smoke requires Memory Stick")
    endif()
    include("${PROJECT_SOURCE_DIR}/targets/qemu/module/build.cmake")
    cnor_qemu_module_build(cnor_arm_db2010 arm OFF)
    set(CNOR_DB2010_MODULE_IMAGE "${CNOR_QEMU_MODULE_IMAGE}")
    set(CNOR_DB2010_MODULE_DEPENDS "${CNOR_DB2010_MODULE_IMAGE}" ${CNOR_QEMU_PROVIDER_IMAGE})
    target_sources(cnor_arm_db2010 PRIVATE module/probe.c)
    set(CNOR_DB2010_CARD_IMAGE "${CMAKE_CURRENT_BINARY_DIR}/card-module.img")
    target_compile_definitions(cnor_arm_db2010 PRIVATE CNOR_DB2010_USE_DYNAMIC_MODULE=1)
endif()
if(CNOR_DB2010_USE_MSTICK)
    set(CNOR_DB2010_MSTICK_PROFILE "  \"memorystick_slot\": {\"profile\": \"pro-card\", \"image\": \"${CNOR_DB2010_CARD_IMAGE}\", \"size_mb\": 65},\n")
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
            "-DCNOR_DB2010_MSTICK=${CNOR_DB2010_USE_MSTICK}"
            "-DCNOR_DB2010_DYNAMIC_MODULE=${CNOR_DB2010_USE_DYNAMIC_MODULE}"
            "-DCNOR_DB2010_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}"
            -DCNOR_DB2010_KEYPAD=ON -DCNOR_DB2010_USER_SERVICES=ON
            "-DCNOR_LCD_CAPTURE=${CMAKE_CURRENT_BINARY_DIR}/panel.hex"
            -P "${CNOR_REPO_ROOT}/tools/check-db2010-lcd.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
elseif(CNOR_DB2010_USE_LCD)
    add_custom_target(cnor_db2010_lcd_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            "-DCNOR_DB2010_MSTICK=${CNOR_DB2010_USE_MSTICK}"
            "-DCNOR_DB2010_DYNAMIC_MODULE=${CNOR_DB2010_USE_DYNAMIC_MODULE}"
            "-DCNOR_DB2010_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}"
            "-DCNOR_DB2010_KEYPAD=${CNOR_DB2010_USE_KEYPAD}"
            "-DCNOR_LCD_CAPTURE=${CMAKE_CURRENT_BINARY_DIR}/panel.hex"
            -P "${CNOR_REPO_ROOT}/tools/check-db2010-lcd.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
elseif(CNOR_DB2010_USE_KEYPAD)
    add_custom_target(cnor_db2010_keypad_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            "-DCNOR_DB2010_MSTICK=${CNOR_DB2010_USE_MSTICK}"
            "-DCNOR_DB2010_DYNAMIC_MODULE=${CNOR_DB2010_USE_DYNAMIC_MODULE}"
            "-DCNOR_DB2010_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}"
            -P "${CNOR_REPO_ROOT}/tools/check-db2010-keypad.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
elseif(CNOR_DB2010_USE_MSTICK)
    add_custom_target(cnor_db2010_mstick_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}"
            "-DCNOR_DB2010_DYNAMIC_MODULE=${CNOR_DB2010_USE_DYNAMIC_MODULE}"
            "-DCNOR_DB2010_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
            -DCNOR_DB2010_MSTICK=ON -P "${CNOR_REPO_ROOT}/tools/check-db2010-mstick.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
else()
    add_custom_target(cnor_db2010_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_SMOKE_VFS=${CNOR_QEMU_USE_VFS}"
            "-DCNOR_SMOKE_FAT16=${CNOR_QEMU_USE_FAT16}"
            "-DCNOR_SMOKE_FAT32=${CNOR_QEMU_USE_FAT32}"
            "-DCNOR_DB2010_MSTICK=${CNOR_DB2010_USE_MSTICK}"
            "-DCNOR_DB2010_DYNAMIC_MODULE=${CNOR_DB2010_USE_DYNAMIC_MODULE}"
            "-DCNOR_DB2010_SIGNED_MODULE=${CNOR_QEMU_USE_SIGNED_MODULE}"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}"
            -P "${CNOR_REPO_ROOT}/tools/check-db2010.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
endif()

include("${PROJECT_SOURCE_DIR}/targets/qemu/program/build.cmake")
cnor_user_program(cnor_arm_db2010 arm)

if(CNOR_DB2010_USE_MSTICK)
    add_custom_command(OUTPUT "${CNOR_DB2010_CARD_IMAGE}"
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_db2010_user_elf>"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}" "-DCNOR_MKFS_FAT=${CNOR_MKFS_FAT}"
            "-DCNOR_MODULE_IMAGE=${CNOR_DB2010_MODULE_IMAGE}"
            "-DCNOR_PROVIDER_IMAGE=${CNOR_QEMU_PROVIDER_IMAGE}"
            "-DCNOR_MMD=${CNOR_MMD}" "-DCNOR_MCOPY=${CNOR_MCOPY}"
            "-DCNOR_SFDISK=${CNOR_SFDISK}" "-DCNOR_TRUNCATE=${CNOR_TRUNCATE}" "-DCNOR_DD=${CNOR_DD}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/storage/card.cmake"
        DEPENDS cnor_arm_db2010_user_elf ${CNOR_DB2010_MODULE_DEPENDS} "${CMAKE_CURRENT_SOURCE_DIR}/storage/card.cmake" VERBATIM)
    add_custom_target(cnor_db2010_card_image DEPENDS "${CNOR_DB2010_CARD_IMAGE}")
    if(CNOR_QEMU_MODULE_TARGET)
        # One owner generates the ephemeral signing key and both signed outputs.
        # The file dependency above still causes regeneration when bytes change.
        add_dependencies(cnor_db2010_card_image ${CNOR_QEMU_MODULE_TARGET})
    endif()
    add_dependencies(cnor_db2010_image cnor_db2010_card_image)
    add_custom_target(cnor_db2010_mstick_negative
        COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_QEMU=${CNOR_DB2010_QEMU_EXECUTABLE}"
            "-DCNOR_DB2010_STATE=${CMAKE_CURRENT_BINARY_DIR}/state.json"
            "-DCNOR_CARD=${CNOR_DB2010_CARD_IMAGE}" "-DCNOR_DD=${CNOR_DD}"
            -P "${CNOR_REPO_ROOT}/tools/check-db2010-mstick-negative.cmake"
        DEPENDS cnor_db2010_image VERBATIM)
endif()

if(CNOR_NATIVE_TESTS)
    add_subdirectory(test)
endif()
