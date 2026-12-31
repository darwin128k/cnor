# Native composition options. No platform is selected by default.
option(CNOR_BUILD_X86_MULTIBOOT "Build the freestanding x86 Multiboot smoke target" OFF)
if(CNOR_BUILD_X86_MULTIBOOT)
    if(NOT CMAKE_C_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(FATAL_ERROR "The first x86 smoke target requires GNU C on Linux")
    endif()
    # The freestanding compositions link no C library, so the optimizer must
    # not turn a copy or clear loop into a call to memcpy or memset.
    set(CNOR_X86_C_FLAGS -m32 -ffreestanding -fno-pie -fno-pic -fno-stack-protector
        -fno-unwind-tables -fno-asynchronous-unwind-tables
        -mno-sse -mno-sse2 -mno-mmx -msoft-float
        -fno-tree-loop-distribute-patterns)
    list(APPEND CNOR_X86_C_FLAGS ${CNOR_FREESTANDING_HEADERS})
endif()

option(CNOR_BUILD_ARM_VERSATILE "Build the freestanding ARM926 Versatile/PB smoke target" OFF)
option(CNOR_BUILD_ARM_DB2010 "Build the freestanding ARM926 DB2010 smoke target" OFF)
option(CNOR_BUILD_ARM_VERSATILE_XIP "Build the freestanding ARM926 NOR XIP smoke target" OFF)
if(CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010 OR CNOR_BUILD_ARM_VERSATILE_XIP)
    if(CNOR_BUILD_ARM_VERSATILE_XIP AND (CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010))
        message(FATAL_ERROR "Select the NOR XIP profile in a separate build tree")
    endif()
    if(CNOR_BUILD_ARM_VERSATILE AND CNOR_BUILD_ARM_DB2010)
        message(FATAL_ERROR "Select one ARM board per build tree")
    endif()
    if(CNOR_BUILD_X86_MULTIBOOT OR BUILD_TESTING)
        message(FATAL_ERROR "Use a separate ARM build with BUILD_TESTING=OFF")
    endif()
    if(NOT CMAKE_C_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "arm")
        message(FATAL_ERROR "ARM smoke targets require the ARM926 GNU cross toolchain")
    endif()
    # The freestanding compositions link no C library, so the optimizer must
    # not turn a copy or clear loop into a call to memcpy or memset.
    set(CNOR_ARM_C_FLAGS -ffreestanding -fno-pic -fno-stack-protector
        -fno-unwind-tables -fno-asynchronous-unwind-tables
        -fno-tree-loop-distribute-patterns)
    list(APPEND CNOR_ARM_C_FLAGS ${CNOR_FREESTANDING_HEADERS})
endif()

option(CNOR_QEMU_USE_SIGNED_MODULE "Sign the native module smoke with an ephemeral Ed25519 key" OFF)
if(CNOR_QEMU_USE_SIGNED_MODULE AND NOT (CNOR_QEMU_USE_DYNAMIC_MODULE OR CNOR_DB2010_USE_DYNAMIC_MODULE))
    message(FATAL_ERROR "Signed module smoke requires an enabled native dynamic module")
endif()
option(CNOR_QEMU_USE_DYNAMIC_MODULE "Execute an independently linked module file on x86 or ARM Versatile" OFF)
if(CNOR_QEMU_USE_DYNAMIC_MODULE AND NOT (CNOR_BUILD_X86_MULTIBOOT OR CNOR_BUILD_ARM_VERSATILE))
    message(FATAL_ERROR "The generic native module smoke requires x86 or ARM Versatile")
endif()
option(CNOR_QEMU_USE_VFS "Load native smoke ELF fixtures through the optional VFS" OFF)
option(CNOR_QEMU_USE_FAT16 "Use an independently formatted FAT16 image for the native ELF smoke test" OFF)
option(CNOR_QEMU_USE_FAT32 "Use an independently formatted FAT32 image for the native ELF smoke test" OFF)
if(CNOR_QEMU_USE_FAT16 AND CNOR_QEMU_USE_FAT32)
    message(FATAL_ERROR "Select one FAT smoke image per build tree")
endif()
if(CNOR_QEMU_USE_FAT16 OR CNOR_QEMU_USE_FAT32)
    if(NOT CNOR_QEMU_USE_VFS OR NOT (CNOR_BUILD_X86_MULTIBOOT OR CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010))
        message(FATAL_ERROR "The FAT smoke composition requires VFS and a native QEMU target")
    endif()
    find_program(CNOR_MKFS_FAT NAMES mkfs.fat)
    find_program(CNOR_MMD NAMES mmd)
    find_program(CNOR_MCOPY NAMES mcopy)
    if(NOT CNOR_MKFS_FAT OR NOT CNOR_MMD OR NOT CNOR_MCOPY)
        message(FATAL_ERROR "FAT smoke requires mkfs.fat, mmd and mcopy")
    endif()
endif()
