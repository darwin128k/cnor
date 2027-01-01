# Run the test program CNOR_ELF on ARM Versatile/PB in QEMU.
set(qemu qemu-system-arm)
set(success 0)
set(arguments -machine versatilepb -cpu arm926 -m 256M
    -semihosting-config enable=on,target=native
    -device "loader,file=${CNOR_ELF},cpu-num=0")
include("${CMAKE_CURRENT_LIST_DIR}/../../../../../../tools/run-qemu-test.cmake")
