# Common end of the board runners: start QEMU, show its serial output and take
# the verdict from its exit code. The board script sets qemu, success and arguments.
if(DEFINED ENV{CNOR_QEMU})
    set(CNOR_QEMU "$ENV{CNOR_QEMU}")
else()
    find_program(CNOR_QEMU NAMES "${qemu}")
endif()
if(NOT CNOR_QEMU)
    message(FATAL_ERROR "Install ${qemu} or supply its path in the environment variable CNOR_QEMU")
endif()
# CTest would end only this script, so the limit for a guest that hangs is here.
set(ENV{QEMU_AUDIO_DRV} none)
execute_process(
    COMMAND "${CNOR_QEMU}" ${arguments}
        -display none -serial stdio -monitor none -net none
    INPUT_FILE "${CMAKE_CURRENT_LIST_FILE}"
    TIMEOUT 120
    RESULT_VARIABLE result)
if(NOT result STREQUAL "${success}")
    message(FATAL_ERROR "The tests failed or the machine stopped before its verdict: ${result}")
endif()
