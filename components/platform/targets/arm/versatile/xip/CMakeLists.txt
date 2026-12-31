enable_language(ASM)
add_executable(cnor_arm_versatile_xip entry.c entry.S
    "${PROJECT_SOURCE_DIR}/targets/qemu/arm/semihost.S")
target_include_directories(cnor_arm_versatile_xip PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_arm_versatile_xip PRIVATE cnor_core lh_bool lh_null lh_config lh_size lh_numeric_fixed lh_addr cnor_flash_nor_mapped cnor_dev_xip)
target_compile_options(cnor_arm_versatile_xip PRIVATE ${CNOR_ARM_C_FLAGS}
    $<$<COMPILE_LANGUAGE:C>:-nostdinc>)
set_target_properties(cnor_arm_versatile_xip PROPERTIES SUFFIX ".elf"
    LINK_FLAGS "-nostdlib -Wl,-T,${CMAKE_CURRENT_SOURCE_DIR}/link.ld -Wl,-z,noexecstack -Wl,--build-id=none -Wl,--no-undefined"
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

set(CNOR_QEMU_ARM_EXECUTABLE "" CACHE FILEPATH "Optional ARM QEMU executable for the smoke target")
set(nor_image "${CMAKE_CURRENT_BINARY_DIR}/nor.img")
set(bad_image "${CMAKE_CURRENT_BINARY_DIR}/nor-bad.img")
set(bad_elf "${CMAKE_CURRENT_BINARY_DIR}/nor-bad.elf")
set(bad_probe "${CMAKE_CURRENT_BINARY_DIR}/bad-probe.bin")
file(WRITE "${bad_probe}" "FAIL")
add_custom_command(OUTPUT "${nor_image}" "${bad_image}"
    COMMAND "${CMAKE_OBJCOPY}" -O binary --gap-fill 0xff --pad-to 0x38000000
        "$<TARGET_FILE:cnor_arm_versatile_xip>" "${nor_image}"
    COMMAND "${CMAKE_OBJCOPY}" --update-section ".xip_probe=${bad_probe}"
        "$<TARGET_FILE:cnor_arm_versatile_xip>" "${bad_elf}"
    COMMAND "${CMAKE_OBJCOPY}" -O binary --gap-fill 0xff --pad-to 0x38000000
        "${bad_elf}" "${bad_image}"
    DEPENDS cnor_arm_versatile_xip "${bad_probe}" VERBATIM)
add_custom_target(cnor_arm_versatile_xip_image DEPENDS "${nor_image}" "${bad_image}")
add_custom_target(cnor_arm_versatile_xip_smoke
    COMMAND "${CMAKE_COMMAND}"
        "-DCNOR_QEMU=${CNOR_QEMU_ARM_EXECUTABLE}"
        "-DCNOR_ELF=$<TARGET_FILE:cnor_arm_versatile_xip>"
        "-DCNOR_NM=${CMAKE_NM}"
        "-DCNOR_NOR_IMAGE=${nor_image}"
        "-DCNOR_NOR_BAD_IMAGE=${bad_image}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check.cmake"
    DEPENDS cnor_arm_versatile_xip_image VERBATIM)
