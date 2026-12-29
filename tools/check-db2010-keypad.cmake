cmake_minimum_required(VERSION 3.10)
if(NOT CNOR_DB2010_QEMU OR NOT EXISTS "${CNOR_DB2010_QEMU}" OR NOT EXISTS "${CNOR_DB2010_STATE}")
    message(FATAL_ERROR "Specify the DB2010 QEMU executable and prepared state")
endif()
execute_process(
    COMMAND "${CMAKE_COMMAND}" -DCNOR_DB2010_KEYPAD=ON -DCNOR_LCD_OBSERVE=OFF
        -P "${CMAKE_CURRENT_LIST_DIR}/db2010-qmp.cmake"
    COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none
        "${CNOR_DB2010_QEMU}" -machine "db2010,state=${CNOR_DB2010_STATE},research-guards=off"
        -display none -serial none -monitor none -net none -icount shift=3,align=off,sleep=off
        -semihosting-config enable=on,target=native -S -qmp stdio
    RESULT_VARIABLE result OUTPUT_VARIABLE observer ERROR_VARIABLE diagnostic TIMEOUT 40)
message("${diagnostic}")
if(NOT result STREQUAL "0" OR observer MATCHES "\"error\"[ \t]*:")
    message(FATAL_ERROR "DB2010 keypad QMP failed: ${result}\n${observer}")
endif()
if(CNOR_SMOKE_FAT32 AND NOT diagnostic MATCHES "CNOR DB2010: FAT32 LFN ELF file load OK")
    message(FATAL_ERROR "DB2010 did not load the ELF through the FAT32 long filename")
endif()
if(CNOR_SMOKE_FAT16 AND NOT diagnostic MATCHES "CNOR DB2010: FAT16 ELF file load OK")
    message(FATAL_ERROR "DB2010 did not load the ELF through the FAT16 image")
endif()
if(CNOR_SMOKE_VFS AND (NOT diagnostic MATCHES "CNOR DB2010: VFS ELF file load OK" OR
   NOT diagnostic MATCHES "CNOR DB2010: VFS user file ABI OK"))
    message(FATAL_ERROR "Missing VFS ELF proof")
endif()
string(FIND "${diagnostic}" "CNOR DB2010: timed sleep OK" prior)
string(FIND "${diagnostic}" "CNOR DB2010: keypad ready" ready)
string(FIND "${diagnostic}" "CNOR DB2010: keypad IRQ and timer coexist OK" irq)
string(FIND "${diagnostic}" "CNOR DB2010: keypad service OK" service)
string(FIND "${diagnostic}" "CNOR DB2010: smoke OK" finished)
if(prior LESS 0 OR ready LESS prior OR irq LESS ready OR service LESS irq OR finished LESS service)
    message(FATAL_ERROR "Missing or out-of-order keypad and kernel smoke markers")
endif()
include("${CMAKE_CURRENT_LIST_DIR}/check-db2010-keypad-observation.cmake")
message(STATUS "CNOR DB2010 keypad: 8/8 hardware IRQs, 10/10 ordered physical contact transitions")
