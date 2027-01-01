# Run the test program CNOR_ELF on the QEMU PC.
set(tools "${CMAKE_CURRENT_LIST_DIR}/../../../../../../tools")
include("${tools}/test-name.cmake")
set(qemu qemu-system-i386)
set(success 33)
set(arguments -machine pc -m 256M -vga none -no-reboot
    -device isa-debug-exit,iobase=0xf4,iosize=0x04 -kernel "${CNOR_ELF}")
if(NOT name STREQUAL "")
    list(APPEND arguments -append "test=${name}")
endif()
include("${tools}/run-qemu-test.cmake")
