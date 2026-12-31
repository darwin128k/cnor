/* Files of the shell volume, one after another. Each symbol is also the end of the previous file. */
.section .rodata.shell,"a"
.global cnor_qemu_shell_volume
cnor_qemu_shell_volume:
.incbin CNOR_QEMU_SHELL_ELF
.global cnor_qemu_shell_volume_hello
cnor_qemu_shell_volume_hello:
.incbin CNOR_QEMU_HELLO_ELF
.global cnor_qemu_shell_volume_crash
cnor_qemu_shell_volume_crash:
.incbin CNOR_QEMU_CRASH_ELF
.global cnor_qemu_shell_volume_readme
cnor_qemu_shell_volume_readme:
.incbin CNOR_QEMU_README
.global cnor_qemu_shell_volume_secret
cnor_qemu_shell_volume_secret:
.incbin CNOR_QEMU_SECRET
.global cnor_qemu_shell_volume_end
cnor_qemu_shell_volume_end:
.section .note.GNU-stack,"",%progbits
