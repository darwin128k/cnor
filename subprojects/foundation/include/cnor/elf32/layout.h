/**
 * @file
 * @brief Little-endian ELF32 static executable record layout.
 */
#ifndef CNOR_ELF32_LAYOUT_H
#define CNOR_ELF32_LAYOUT_H

#include "cnor/types/numeric.h"
/**
 * @brief ELF32 file header length in bytes.
 */
#ifndef CNOR_ELF32_HEADER_BYTES
#    define CNOR_ELF32_HEADER_BYTES 52u

#endif /* CNOR_ELF32_HEADER_BYTES */

/**
 * @brief ELF32 program header length in bytes.
 */
#ifndef CNOR_ELF32_PROGRAM_BYTES
#    define CNOR_ELF32_PROGRAM_BYTES 32u

#endif /* CNOR_ELF32_PROGRAM_BYTES */

/**
 * @brief Bound on inspected program header count.
 */
#ifndef CNOR_ELF32_MAX_PROGRAMS
#    define CNOR_ELF32_MAX_PROGRAMS 128u

#endif /* CNOR_ELF32_MAX_PROGRAMS */

/**
 * @brief Little-endian encoding of ELF magic bytes.
 */
#ifndef CNOR_ELF32_MAGIC
#    define CNOR_ELF32_MAGIC 0x464c457fu

#endif /* CNOR_ELF32_MAGIC */

/**
 * @brief Class byte offset.
 */
#ifndef CNOR_ELF32_CLASS_OFFSET
#    define CNOR_ELF32_CLASS_OFFSET 4u

#endif /* CNOR_ELF32_CLASS_OFFSET */

/**
 * @brief Encoding byte offset.
 */
#ifndef CNOR_ELF32_DATA_OFFSET
#    define CNOR_ELF32_DATA_OFFSET 5u

#endif /* CNOR_ELF32_DATA_OFFSET */

/**
 * @brief Identification version byte offset.
 */
#ifndef CNOR_ELF32_IDENT_VERSION_OFFSET
#    define CNOR_ELF32_IDENT_VERSION_OFFSET 6u

#endif /* CNOR_ELF32_IDENT_VERSION_OFFSET */

/**
 * @brief ELFCLASS32.
 */
#ifndef CNOR_ELF32_CLASS
#    define CNOR_ELF32_CLASS 1u

#endif /* CNOR_ELF32_CLASS */

/**
 * @brief ELFDATA2LSB.
 */
#ifndef CNOR_ELF32_LITTLE_ENDIAN
#    define CNOR_ELF32_LITTLE_ENDIAN 1u

#endif /* CNOR_ELF32_LITTLE_ENDIAN */

/**
 * @brief Supported ELF version.
 */
#ifndef CNOR_ELF32_VERSION
#    define CNOR_ELF32_VERSION 1u

#endif /* CNOR_ELF32_VERSION */

/**
 * @brief File type halfword offset.
 */
#ifndef CNOR_ELF32_TYPE_OFFSET
#    define CNOR_ELF32_TYPE_OFFSET 16u

#endif /* CNOR_ELF32_TYPE_OFFSET */

/**
 * @brief Target machine halfword offset.
 */
#ifndef CNOR_ELF32_MACHINE_OFFSET
#    define CNOR_ELF32_MACHINE_OFFSET 18u

#endif /* CNOR_ELF32_MACHINE_OFFSET */

/**
 * @brief File version word offset.
 */
#ifndef CNOR_ELF32_VERSION_OFFSET
#    define CNOR_ELF32_VERSION_OFFSET 20u

#endif /* CNOR_ELF32_VERSION_OFFSET */

/**
 * @brief Entry virtual address offset.
 */
#ifndef CNOR_ELF32_ENTRY_OFFSET
#    define CNOR_ELF32_ENTRY_OFFSET 24u

#endif /* CNOR_ELF32_ENTRY_OFFSET */

/**
 * @brief Program header table file offset field.
 */
#ifndef CNOR_ELF32_PROGRAM_OFFSET
#    define CNOR_ELF32_PROGRAM_OFFSET 28u

#endif /* CNOR_ELF32_PROGRAM_OFFSET */

/**
 * @brief ELF header size halfword offset.
 */
#ifndef CNOR_ELF32_HEADER_SIZE_OFFSET
#    define CNOR_ELF32_HEADER_SIZE_OFFSET 40u

#endif /* CNOR_ELF32_HEADER_SIZE_OFFSET */

/**
 * @brief Program entry size halfword offset.
 */
#ifndef CNOR_ELF32_PROGRAM_SIZE_OFFSET
#    define CNOR_ELF32_PROGRAM_SIZE_OFFSET 42u

#endif /* CNOR_ELF32_PROGRAM_SIZE_OFFSET */

/**
 * @brief Program entry count halfword offset.
 */
#ifndef CNOR_ELF32_PROGRAM_COUNT_OFFSET
#    define CNOR_ELF32_PROGRAM_COUNT_OFFSET 44u

#endif /* CNOR_ELF32_PROGRAM_COUNT_OFFSET */

/**
 * @brief ET_EXEC static executable type.
 */
#ifndef CNOR_ELF32_EXECUTABLE
#    define CNOR_ELF32_EXECUTABLE 2u

#endif /* CNOR_ELF32_EXECUTABLE */

/**
 * @brief PT_LOAD loadable program segment.
 */
#ifndef CNOR_ELF32_LOAD
#    define CNOR_ELF32_LOAD 1u

#endif /* CNOR_ELF32_LOAD */

/**
 * @brief PT_NULL unused header.
 */
#ifndef CNOR_ELF32_NULL
#    define CNOR_ELF32_NULL 0u

#endif /* CNOR_ELF32_NULL */

/**
 * @brief Program header type field offset.
 */
#ifndef CNOR_ELF32_P_TYPE
#    define CNOR_ELF32_P_TYPE 0u

#endif /* CNOR_ELF32_P_TYPE */

/**
 * @brief Program header file offset field.
 */
#ifndef CNOR_ELF32_P_OFFSET
#    define CNOR_ELF32_P_OFFSET 4u

#endif /* CNOR_ELF32_P_OFFSET */

/**
 * @brief Program header virtual address field.
 */
#ifndef CNOR_ELF32_P_VADDR
#    define CNOR_ELF32_P_VADDR 8u

#endif /* CNOR_ELF32_P_VADDR */

/**
 * @brief Program header file size field.
 */
#ifndef CNOR_ELF32_P_FILESZ
#    define CNOR_ELF32_P_FILESZ 16u

#endif /* CNOR_ELF32_P_FILESZ */

/**
 * @brief Program header memory size field.
 */
#ifndef CNOR_ELF32_P_MEMSZ
#    define CNOR_ELF32_P_MEMSZ 20u

#endif /* CNOR_ELF32_P_MEMSZ */

/**
 * @brief Program header permissions field.
 */
#ifndef CNOR_ELF32_P_FLAGS
#    define CNOR_ELF32_P_FLAGS 24u

#endif /* CNOR_ELF32_P_FLAGS */

/**
 * @brief Program header alignment field.
 */
#ifndef CNOR_ELF32_P_ALIGN
#    define CNOR_ELF32_P_ALIGN 28u

#endif /* CNOR_ELF32_P_ALIGN */

/**
 * @brief PF_X executable permission.
 */
#ifndef CNOR_ELF32_FLAG_EXECUTE
#    define CNOR_ELF32_FLAG_EXECUTE 1u

#endif /* CNOR_ELF32_FLAG_EXECUTE */

/**
 * @brief PF_W writable permission.
 */
#ifndef CNOR_ELF32_FLAG_WRITE
#    define CNOR_ELF32_FLAG_WRITE 2u

#endif /* CNOR_ELF32_FLAG_WRITE */

/**
 * @brief PF_R readable permission.
 */
#ifndef CNOR_ELF32_FLAG_READ
#    define CNOR_ELF32_FLAG_READ 4u

#endif /* CNOR_ELF32_FLAG_READ */

/**
 * @brief Exclusive upper bound of a 32-bit virtual byte range.
 */
#ifndef CNOR_ELF32_ADDRESS_LIMIT
#    define CNOR_ELF32_ADDRESS_LIMIT CNOR_UINT64_C(0x100000000)

#endif /* CNOR_ELF32_ADDRESS_LIMIT */

/**
 * @brief ELF32 Intel 80386 machine identifier.
 */
#ifndef CNOR_ELF32_MACHINE_X86
#    define CNOR_ELF32_MACHINE_X86 3u

#endif /* CNOR_ELF32_MACHINE_X86 */

/**
 * @brief ELF32 ARM machine identifier.
 */
#ifndef CNOR_ELF32_MACHINE_ARM
#    define CNOR_ELF32_MACHINE_ARM 40u

#endif /* CNOR_ELF32_MACHINE_ARM */

#endif /* CNOR_ELF32_LAYOUT_H */
