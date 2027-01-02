cmake_minimum_required(VERSION 3.13)
if(NOT EXISTS "${CNOR_DB2010_QEMU}" OR NOT EXISTS "${CNOR_DB2010_STATE}" OR NOT EXISTS "${CNOR_CARD}")
    message(FATAL_ERROR "Specify native QEMU, state and prepared card image")
endif()
file(SHA256 "${CNOR_CARD}" card_before)
execute_process(
    COMMAND "${CMAKE_COMMAND}" -DCNOR_DB2010_MSTICK=ON -P "${CMAKE_CURRENT_LIST_DIR}/db2010-qmp.cmake"
    COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none
        "${CNOR_DB2010_QEMU}" -machine "db2010,state=${CNOR_DB2010_STATE},research-guards=off"
        -display none -serial none -monitor none -net none -icount shift=3,align=off,sleep=off
        -semihosting-config enable=on,target=native -S -qmp stdio
    RESULT_VARIABLE result OUTPUT_VARIABLE observer ERROR_VARIABLE diagnostic TIMEOUT 40)
message("${diagnostic}")
if(NOT result STREQUAL "0" OR observer MATCHES "\"error\"[ \t]*:")
    message(FATAL_ERROR "Memory Stick QEMU result ${result}")
endif()
foreach(marker "Memory Stick FAT32 LFN ELF file load OK" "VFS user file ABI OK" "program launch OK" "smoke OK")
    if(NOT diagnostic MATCHES "CNOR DB2010: ${marker}")
        message(FATAL_ERROR "Missing native proof: ${marker}")
    endif()
endforeach()
if(CNOR_DB2010_SIGNED_MODULE AND (NOT diagnostic MATCHES "CNOR DB2010: signed module authentication OK" OR NOT diagnostic MATCHES "CNOR DB2010: signed driver catalog binding OK" OR NOT diagnostic MATCHES "CNOR DB2010: runtime dependency resolution OK" OR NOT diagnostic MATCHES "CNOR DB2010: simultaneous signed modules OK"))
        message(FATAL_ERROR "Missing signed native module authentication proof")
    endif()
    if(CNOR_DB2010_DYNAMIC_MODULE AND (NOT diagnostic MATCHES "CNOR DB2010: dynamic module load and unload OK" OR NOT diagnostic MATCHES "CNOR DB2010: module code write protection OK" OR NOT diagnostic MATCHES "CNOR DB2010: module resource lifecycle and reload OK"))
    message(FATAL_ERROR "Missing native dynamic module lifecycle proof")
endif()
include("${CMAKE_CURRENT_LIST_DIR}/check-db2010-mstick-observation.cmake")
