cmake_minimum_required(VERSION 3.13)
if(NOT DEFINED CNOR_ELF OR NOT EXISTS "${CNOR_ELF}" OR NOT DEFINED CNOR_ASSEMBLY)
    message(FATAL_ERROR "Specify existing CNOR_ELF and generated CNOR_ASSEMBLY path")
endif()
# Keep the ELF header and original program segments; do not convert to a flat image.
file(WRITE "${CNOR_ASSEMBLY}" ".section .rodata,\"a\"\n.balign 4\n.global cnor_qemu_program_elf\n.global cnor_qemu_program_elf_end\ncnor_qemu_program_elf:\n.incbin \"${CNOR_ELF}\"\ncnor_qemu_program_elf_end:\n.section .note.GNU-stack,\"\",%progbits\n")
