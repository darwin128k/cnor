cmake_minimum_required(VERSION 3.13)
if(NOT CNOR_DB2010_QEMU OR NOT EXISTS "${CNOR_DB2010_QEMU}")
    message(FATAL_ERROR "Specify the W810i patched QEMU executable (CNOR_DB2010_QEMU_EXECUTABLE)")
endif()
if(NOT EXISTS "${CNOR_DB2010_STATE}")
    message(FATAL_ERROR "DB2010 prepared-state JSON is missing")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none
    "${CNOR_DB2010_QEMU}" -machine "db2010,state=${CNOR_DB2010_STATE},research-guards=off"
    -display none -serial none -monitor none -net none -icount shift=3,align=off,sleep=off
    -semihosting-config enable=on,target=native
    RESULT_VARIABLE result OUTPUT_VARIABLE serial ERROR_VARIABLE diagnostic TIMEOUT 30)
message("${serial}")
message("${diagnostic}")
if(NOT result STREQUAL "0")
    message(FATAL_ERROR "CNOR DB2010 smoke failed: QEMU result ${result}")
endif()
set(markers "kernel entry OK" "physical memory OK" "timer IRQ OK"
    "virtual memory and exceptions OK" "independent spaces OK"
    "user mode, syscalls and IPC OK" "user continuation and blocking IPC OK" "user preemption OK"
    "ELF32 process lifecycle OK" "process cancellation OK"
    "tasks OK" "preemption OK"
    "wait/wake OK" "timed sleep OK" "smoke OK")
if(CNOR_SMOKE_VFS)
    list(FIND markers "tasks OK" index)
    list(INSERT markers ${index} "VFS ELF file load OK" "VFS user file ABI OK" "program launch OK")
    if(CNOR_SMOKE_FAT32)
        list(INSERT markers ${index} "FAT32 LFN ELF file load OK")
    elseif(CNOR_SMOKE_FAT16)
        list(INSERT markers ${index} "FAT16 ELF file load OK")
    endif()
endif()
set(output "${serial}\n${diagnostic}")
set(previous -1)
foreach(marker IN LISTS markers)
    string(FIND "${output}" "CNOR DB2010: ${marker}" position)
    if(position LESS 0 OR position LESS previous)
        message(FATAL_ERROR "Missing or out-of-order marker: ${marker}")
    endif()
    set(previous "${position}")
endforeach()
message(STATUS "CNOR DB2010 smoke test passed")
