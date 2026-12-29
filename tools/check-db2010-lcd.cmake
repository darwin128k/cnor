cmake_minimum_required(VERSION 3.10)
if(NOT CNOR_DB2010_QEMU OR NOT EXISTS "${CNOR_DB2010_QEMU}" OR
   NOT EXISTS "${CNOR_DB2010_STATE}" OR NOT CNOR_LCD_CAPTURE)
    message(FATAL_ERROR "Specify the native PIO patched QEMU, prepared state and panel capture path")
endif()
# Do not accept a pre-existing capture as evidence of this run.
file(REMOVE "${CNOR_LCD_CAPTURE}")
execute_process(
    COMMAND "${CMAKE_COMMAND}" "-DCNOR_DB2010_KEYPAD=${CNOR_DB2010_KEYPAD}"
        "-DCNOR_DB2010_USER_SERVICES=${CNOR_DB2010_USER_SERVICES}" -DCNOR_LCD_OBSERVE=ON
        -P "${CMAKE_CURRENT_LIST_DIR}/db2010-qmp.cmake"
    COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none
        "${CNOR_DB2010_QEMU}" -machine "db2010,state=${CNOR_DB2010_STATE},research-guards=off"
        -display none -serial none -monitor none -net none -icount shift=3,align=off,sleep=off
        -semihosting-config enable=on,target=native -S -qmp stdio
    RESULT_VARIABLE result OUTPUT_VARIABLE observer ERROR_VARIABLE diagnostic TIMEOUT 40)
message("${diagnostic}")
if(NOT result STREQUAL "0" OR observer MATCHES "\"error\"[ \t]*:")
    message(FATAL_ERROR "DB2010 LCD QEMU result ${result}")
endif()
if(CNOR_SMOKE_VFS AND (NOT diagnostic MATCHES "CNOR DB2010: VFS ELF file load OK" OR
   NOT diagnostic MATCHES "CNOR DB2010: VFS user file ABI OK"))
    message(FATAL_ERROR "Missing VFS ELF proof")
endif()
string(FIND "${diagnostic}" "CNOR DB2010: LCD service OK" service)
string(FIND "${diagnostic}" "CNOR DB2010: smoke OK" finished)
if(service LESS 0 OR finished LESS service)
    message(FATAL_ERROR "The guest did not report completed LCD service and smoke markers")
endif()

if(CNOR_DB2010_USER_SERVICES)
    string(FIND "${diagnostic}" "CNOR DB2010: cancelled input waiter OK" cancelled)
    string(FIND "${diagnostic}" "CNOR DB2010: user device ready" ready)
    string(FIND "${diagnostic}" "CNOR DB2010: user input wait/wake OK" wait)
    string(FIND "${diagnostic}" "CNOR DB2010: user device service OK" user)
    string(REGEX MATCHALL "CNOR DB2010: user input blocked" blocked "${diagnostic}")
    list(LENGTH blocked block_count)
    if(cancelled LESS service OR ready LESS cancelled OR wait LESS ready OR user LESS wait OR finished LESS user OR
       NOT block_count EQUAL 2)
        message(FATAL_ERROR "The protected ELF user service proof did not complete")
    endif()
    include("${CMAKE_CURRENT_LIST_DIR}/check-db2010-keypad-observation.cmake")
    set(overlay "f81f")
elseif(CNOR_DB2010_KEYPAD)
    string(FIND "${diagnostic}" "CNOR DB2010: keypad IRQ and timer coexist OK" irq)
    string(FIND "${diagnostic}" "CNOR DB2010: keypad service OK" keypad)
    if(irq LESS service OR keypad LESS irq OR finished LESS keypad OR observer MATCHES "\"error\"[ \t]*:")
        message(FATAL_ERROR "Combined LCD and keypad verification failed")
    endif()
    include("${CMAKE_CURRENT_LIST_DIR}/check-db2010-keypad-observation.cmake")
    message(STATUS "CNOR DB2010 keypad: 8/8 hardware IRQs, 10/10 ordered physical contact transitions")
endif()

# Independent expected GRAM picture, in model big-endian RGB565 pixel order.
# Four quadrants, with a yellow 32x24 rectangle at (72,98).
if(NOT DEFINED overlay)
    set(overlay "ffe0")
endif()
set(expected "")
foreach(y RANGE 0 219)
    if(y LESS 110)
        set(left "f800")
        set(right "07e0")
    else()
        set(left "001f")
        set(right "ffff")
    endif()
    set(row "")
    foreach(x RANGE 0 175)
        if(x GREATER_EQUAL 72 AND x LESS 104 AND y GREATER_EQUAL 98 AND y LESS 122)
            string(APPEND row "${overlay}")
        elseif(x LESS 88)
            string(APPEND row "${left}")
        else()
            string(APPEND row "${right}")
        endif()
    endforeach()
    string(APPEND expected "${row}")
endforeach()
string(FIND "${observer}" "${expected}" pixel_start)
if(pixel_start LESS 0)
    message(FATAL_ERROR "QMP did not return the exact 176x220 retained panel picture")
endif()
# The model exposes full pixel data only after every pixel is known.
string(LENGTH "${expected}" length)
string(SUBSTRING "${observer}" ${pixel_start} ${length} actual)
file(WRITE "${CNOR_LCD_CAPTURE}" "${actual}\n")
message(STATUS "CNOR DB2010 LCD: 38720/38720 exact observed panel pixels")
