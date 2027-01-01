# Run the test program CNOR_ELF on ARM Versatile/PB in QEMU.
set(tools "${CMAKE_CURRENT_LIST_DIR}/../../../../../../tools")
include("${tools}/test-name.cmake")
set(qemu qemu-system-arm)
set(success 0)
set(arguments -machine versatilepb -cpu arm926 -m 256M
    -semihosting-config "enable=on,target=native,arg=test=${name}"
    -device "loader,file=${CNOR_ELF},cpu-num=0")
include("${tools}/run-qemu-test.cmake")
